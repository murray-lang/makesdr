/**
 * File storage on a FAT volume, for settings and configuration.
 *
 * Platform-neutral: the platform supplies the disk driver through
 * Storage_PlatformLink() (see FatFsPlatform.h), e.g. the eMMC on the
 * STM32H745I-DISCO.
 *
 * FatFs only: this module knows nothing about USB. Whatever needs exclusive
 * use of the raw disk (e.g. a future USB MSC mode) calls Storage_Suspend()
 * first and Storage_Resume() afterwards.
 *
 * Only one FatFs instance may use a volume. On a multi-core part, other cores
 * must not run FatFs on the same volume: each FATFS object caches FAT and
 * directory sectors, so two writers would corrupt it.
 *
 * Calls are serialised by a platform Mutex, so any task may use them. They
 * block for the duration of the disk access, so don't call them from
 * time-critical tasks.
 */
#pragma once

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
  STORAGE_OK = 0,
  STORAGE_ERR_PARAM,            /* Null pointer or over-long file name */
  STORAGE_ERR_NOT_INITIALISED,  /* Storage_Init() not called, or failed to link the driver */
  STORAGE_ERR_SUSPENDED,        /* Between Storage_Suspend() and Storage_Resume() */
  STORAGE_ERR_NO_FILESYSTEM,    /* The eMMC has no FAT volume (needs formatting) */
  STORAGE_ERR_NOT_FOUND,        /* No such file */
  STORAGE_ERR_TOO_BIG,          /* File is larger than the caller's buffer */
  STORAGE_ERR_IO                /* Any other FatFs or disk error */
} StorageResult;

/**
 * Link the eMMC driver and mount the volume. Brings up the eMMC hardware on
 * first use. Call from a task. Safe to call again after a failure.
 */
StorageResult Storage_Init(void);

/**
 * Read a whole file into buffer.
 * @param bytesRead set to the file size on success, 0 otherwise.
 * @return STORAGE_ERR_TOO_BIG (and reads nothing) if the file exceeds bufferSize.
 */
StorageResult Storage_ReadFile(const char* name, void* buffer, uint32_t bufferSize, uint32_t* bytesRead);

/**
 * Replace a file's contents. Writes "<name>.tmp", then renames it over the
 * original, so a power cut leaves either the old or the new contents.
 */
StorageResult Storage_WriteFile(const char* name, const void* data, uint32_t size);

/** Unmount and refuse further access until Storage_Resume(). Waits for any access in progress. */
void Storage_Suspend(void);

/** Remount after Storage_Suspend(). */
StorageResult Storage_Resume(void);

#ifdef __cplusplus
}
#endif
