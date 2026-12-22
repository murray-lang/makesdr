#pragma once

#include <storage/FileStore.h>
#include <storage/FatFsStorage.h>

/** FileStore (see storage/FileStore.h) over the FatFs store. Storage_Init() must have been called. */
struct FatFsFileStore
{
  static FileStoreResult read(const char* name, uint8_t* buffer, size_t bufferSize, size_t& length)
  {
    uint32_t bytesRead = 0;
    StorageResult result = Storage_ReadFile(name, buffer, static_cast<uint32_t>(bufferSize), &bytesRead);
    length = bytesRead;
    return toFileStoreResult(result);
  }

  static FileStoreResult write(const char* name, const uint8_t* data, size_t length)
  {
    return toFileStoreResult(Storage_WriteFile(name, data, static_cast<uint32_t>(length)));
  }

private:
  static FileStoreResult toFileStoreResult(StorageResult result)
  {
    switch (result) {
      case STORAGE_OK:                  return FileStoreResult::OK;
      case STORAGE_ERR_NOT_FOUND:       return FileStoreResult::NOT_FOUND;
      case STORAGE_ERR_TOO_BIG:         return FileStoreResult::TOO_BIG;
      case STORAGE_ERR_NOT_INITIALISED:
      case STORAGE_ERR_SUSPENDED:
      case STORAGE_ERR_NO_FILESYSTEM:   return FileStoreResult::UNAVAILABLE;
      default:                          return FileStoreResult::IO_ERROR;
    }
  }
};
