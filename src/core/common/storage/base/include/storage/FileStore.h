#pragma once

#include <cstddef>
#include <cstdint>

/**
 * Result of a whole-file read or write through a FileStore.
 *
 * A FileStore is any type with these static members (no base class: code that
 * uses one takes it as a template parameter):
 *
 *   static FileStoreResult read(const char* name, uint8_t* buffer, size_t bufferSize, size_t& length);
 *   static FileStoreResult write(const char* name, const uint8_t* data, size_t length);
 *
 * read() fills buffer with the whole file and sets length. write() replaces the
 * whole file, and should leave either the old or the new contents if power is
 * lost part way through.
 */
enum class FileStoreResult
{
  OK,
  NOT_FOUND,    // No such file
  TOO_BIG,      // The file is larger than the caller's buffer
  UNAVAILABLE,  // Not initialised, suspended, or no filesystem
  IO_ERROR      // Any other failure
};
