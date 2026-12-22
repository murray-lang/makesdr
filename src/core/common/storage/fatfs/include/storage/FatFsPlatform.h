/**
 * Implemented by each platform that provides a FAT volume to FatFsStorage
 * (library alias core-platform-storage).
 */
#pragma once

#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/** Size of the buffer passed to Storage_PlatformLink(), e.g. "0:/" plus terminator. */
#define STORAGE_DRIVE_PATH_SIZE 4

/**
 * Register the platform's disk driver with FatFs and bring up the hardware
 * if necessary. Called once, from a task, with the storage mutex held.
 * @param path receives the FatFs logical drive path to mount (e.g. "0:/").
 * @return true on success.
 */
bool Storage_PlatformLink(char path[STORAGE_DRIVE_PATH_SIZE]);

#ifdef __cplusplus
}
#endif
