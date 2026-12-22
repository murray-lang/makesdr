#pragma once

#include <cstddef>
#include <cstdint>

/**
 * A small header around a block of bytes, so that a truncated or corrupt file
 * is detected instead of being decoded as if it were valid.
 *
 * Layout (little-endian):
 *   0  magic         "MSDR"
 *   4  format        FramedRecord::FORMAT_VERSION
 *   6  record type   Caller-defined, checked on open()
 *   8  length        Payload length in bytes
 *  12  crc           CRC-32 (IEEE 802.3) of the payload
 *  16  payload
 *
 * The caller builds the payload at buffer + HEADER_SIZE, then seal() writes the
 * header in front of it, so the record goes to storage in a single write.
 */
namespace FramedRecord
{
  constexpr size_t HEADER_SIZE = 16;
  constexpr uint16_t FORMAT_VERSION = 1;

  enum class Result
  {
    OK,
    TOO_SHORT,    // Smaller than a header
    BAD_MAGIC,
    BAD_FORMAT,   // Unknown format version
    WRONG_TYPE,   // Record type isn't the one expected
    BAD_LENGTH,   // Length field doesn't match the data
    BAD_CRC
  };

  /**
   * Write the header for the payload already at buffer + HEADER_SIZE.
   * @return the total record length (HEADER_SIZE + payloadLength).
   */
  size_t seal(uint8_t* buffer, size_t payloadLength, uint16_t recordType);

  /**
   * Check a record and locate its payload.
   * @param payload set to the start of the payload on success.
   * @param payloadLength set to the payload length on success.
   */
  Result open(
    const uint8_t* buffer,
    size_t length,
    uint16_t recordType,
    const uint8_t*& payload,
    size_t& payloadLength);

  /** CRC-32 (IEEE 802.3, as zlib). Pass a previous result as crc to continue it. */
  uint32_t crc32(const uint8_t* data, size_t length, uint32_t crc = 0);
}
