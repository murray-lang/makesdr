/**
 * File storage on a FAT volume, for settings and configuration. See FatFsStorage.h.
 */
#include "storage/FatFsStorage.h"
#include "storage/FatFsPlatform.h"

#include <thread/Mutex.h>

extern "C" {
#include "ff.h"
}

#include <cstring>

#define TEMP_SUFFIX ".tmp"
#define MAX_FILE_NAME_SIZE 64 /* Including the temp suffix and terminator */

static char s_path[STORAGE_DRIVE_PATH_SIZE]; /* Logical drive path, filled in by Storage_PlatformLink() */
static FATFS s_fs;
static FIL s_file;     /* Static rather than on callers' stacks: it holds a 512-byte sector buffer */

static Mutex s_mutex;

static bool s_linked = false;
static bool s_mounted = false;
static bool s_suspended = false;

static void lock(void)
{
  s_mutex.lock();
}

static void unlock(void)
{
  s_mutex.unlock();
}

static StorageResult fromFresult(FRESULT fr)
{
  switch (fr) {
    case FR_OK:            return STORAGE_OK;
    case FR_NO_FILE:
    case FR_NO_PATH:       return STORAGE_ERR_NOT_FOUND;
    case FR_NO_FILESYSTEM: return STORAGE_ERR_NO_FILESYSTEM;
    case FR_INVALID_NAME:  return STORAGE_ERR_PARAM;
    default:               return STORAGE_ERR_IO;
  }
}

/* Call with the mutex held. */
static StorageResult mountLocked(void)
{
  if (s_mounted) {
    return STORAGE_OK;
  }
  /* opt = 1: mount now, so that errors show up here rather than on first access. */
  FRESULT fr = f_mount(&s_fs, static_cast<const TCHAR*>(s_path), 1);
  if (fr != FR_OK) {
    f_mount(nullptr, static_cast<const TCHAR*>(s_path), 0);
    return fromFresult(fr);
  }
  s_mounted = true;
  return STORAGE_OK;
}

/* Call with the mutex held. */
static StorageResult checkReadyLocked(void)
{
  if (!s_linked) {
    return STORAGE_ERR_NOT_INITIALISED;
  }
  if (s_suspended) {
    return STORAGE_ERR_SUSPENDED;
  }
  return mountLocked(); /* Retries a mount that failed in Storage_Init() */
}

static bool makeTempName(const char* name, char* tempName)
{
  size_t length = strlen(name);
  if (length == 0 || length + sizeof(TEMP_SUFFIX) > MAX_FILE_NAME_SIZE) {
    return false;
  }
  memcpy(tempName, name, length);
  memcpy(tempName + length, TEMP_SUFFIX, sizeof(TEMP_SUFFIX));
  return true;
}

/* Call with the mutex held. */
static StorageResult readLocked(const char* name, void* buffer, uint32_t bufferSize, uint32_t* bytesRead)
{
  FRESULT fr = f_open(&s_file, name, FA_READ);
  if (fr != FR_OK) {
    return fromFresult(fr);
  }
  StorageResult result;
  FSIZE_t size = f_size(&s_file);
  if (size > bufferSize) {
    result = STORAGE_ERR_TOO_BIG;
  } else {
    UINT count = 0;
    fr = f_read(&s_file, buffer, (UINT)size, &count);
    if (fr == FR_OK && count == size) {
      *bytesRead = count;
      result = STORAGE_OK;
    } else {
      result = STORAGE_ERR_IO;
    }
  }
  f_close(&s_file);
  return result;
}

StorageResult Storage_Init(void)
{
  lock();
  StorageResult result = STORAGE_OK;
  if (!s_linked) {
    if (Storage_PlatformLink(s_path)) {
      s_linked = true;
    } else {
      result = STORAGE_ERR_NOT_INITIALISED;
    }
  }
  if (result == STORAGE_OK && !s_suspended) {
    result = mountLocked();
  }
  unlock();
  return result;
}

StorageResult Storage_ReadFile(const char* name, void* buffer, uint32_t bufferSize, uint32_t* bytesRead)
{
  if (name == nullptr || buffer == nullptr || bytesRead == nullptr) {
    return STORAGE_ERR_PARAM;
  }
  *bytesRead = 0;
  char tempName[MAX_FILE_NAME_SIZE];
  if (!makeTempName(name, tempName)) {
    return STORAGE_ERR_PARAM;
  }

  lock();
  StorageResult result = checkReadyLocked();
  if (result == STORAGE_OK) {
    result = readLocked(name, buffer, bufferSize, bytesRead);
    if (result == STORAGE_ERR_NOT_FOUND) {
      /* Power was lost between deleting the old file and renaming the new
         one over it in Storage_WriteFile(). The temp file is complete in
         that case. (It could be partial only if the very first write of
         this file was interrupted, so callers should validate contents.) */
      result = readLocked(tempName, buffer, bufferSize, bytesRead);
    }
  }
  unlock();
  return result;
}

StorageResult Storage_WriteFile(const char* name, const void* data, uint32_t size)
{
  if (name == nullptr || (data == nullptr && size != 0)) {
    return STORAGE_ERR_PARAM;
  }
  char tempName[MAX_FILE_NAME_SIZE];
  if (!makeTempName(name, tempName)) {
    return STORAGE_ERR_PARAM;
  }

  lock();
  StorageResult result = checkReadyLocked();
  if (result == STORAGE_OK) {
    FRESULT fr = f_open(&s_file, tempName, FA_CREATE_ALWAYS | FA_WRITE);
    if (fr == FR_OK) {
      UINT written = 0;
      fr = f_write(&s_file, data, (UINT)size, &written);
      if (fr == FR_OK && written != size) {
        fr = FR_DENIED; /* Volume full */
      }
      FRESULT closeFr = f_close(&s_file); /* Flushes data and directory entry */
      if (fr == FR_OK) {
        fr = closeFr;
      }
      if (fr == FR_OK) {
        /* f_rename() won't replace an existing file. */
        fr = f_unlink(name);
        if (fr == FR_NO_FILE) {
          fr = FR_OK;
        }
        if (fr == FR_OK) {
          fr = f_rename(tempName, name);
        }
      } else {
        f_unlink(tempName); /* Don't leave a partial file behind */
      }
    }
    result = fromFresult(fr);
  }
  unlock();
  return result;
}

void Storage_Suspend(void)
{
  lock();
  if (s_mounted) {
    f_mount(nullptr, static_cast<const TCHAR*>(s_path), 0);
    s_mounted = false;
  }
  s_suspended = true;
  unlock();
}

StorageResult Storage_Resume(void)
{
  lock();
  s_suspended = false;
  StorageResult result = s_linked ? mountLocked() : STORAGE_ERR_NOT_INITIALISED;
  unlock();
  return result;
}
