#include "storage/record/FramedRecord.h"

namespace FramedRecord
{
  namespace
  {
    constexpr uint8_t MAGIC[4] = {'M', 'S', 'D', 'R'};

    void put16(uint8_t* p, uint16_t value)
    {
      p[0] = static_cast<uint8_t>(value);
      p[1] = static_cast<uint8_t>(value >> 8);
    }

    void put32(uint8_t* p, uint32_t value)
    {
      put16(p, static_cast<uint16_t>(value));
      put16(p + 2, static_cast<uint16_t>(value >> 16));
    }

    uint16_t get16(const uint8_t* p)
    {
      return static_cast<uint16_t>(p[0] | (p[1] << 8));
    }

    uint32_t get32(const uint8_t* p)
    {
      return get16(p) | (static_cast<uint32_t>(get16(p + 2)) << 16);
    }
  }

  uint32_t crc32(const uint8_t* data, size_t length, uint32_t crc)
  {
    // Half-byte table: small, and fast enough for records of a few KB.
    static constexpr uint32_t TABLE[16] = {
      0x00000000, 0x1DB71064, 0x3B6E20C8, 0x26D930AC, 0x76DC4190, 0x6B6B51F4, 0x4DB26158, 0x5005713C,
      0xEDB88320, 0xF00F9344, 0xD6D6A3E8, 0xCB61B38C, 0x9B64C2B0, 0x86D3D2D4, 0xA00AE278, 0xBDBDF21C
    };
    crc = ~crc;
    for (size_t i = 0; i < length; ++i) {
      crc ^= data[i];
      crc = (crc >> 4) ^ TABLE[crc & 0x0F];
      crc = (crc >> 4) ^ TABLE[crc & 0x0F];
    }
    return ~crc;
  }

  size_t seal(uint8_t* buffer, size_t payloadLength, uint16_t recordType)
  {
    const uint8_t* payload = buffer + HEADER_SIZE;
    for (size_t i = 0; i < sizeof(MAGIC); ++i) {
      buffer[i] = MAGIC[i];
    }
    put16(buffer + 4, FORMAT_VERSION);
    put16(buffer + 6, recordType);
    put32(buffer + 8, static_cast<uint32_t>(payloadLength));
    put32(buffer + 12, crc32(payload, payloadLength));
    return HEADER_SIZE + payloadLength;
  }

  Result open(
    const uint8_t* buffer,
    size_t length,
    uint16_t recordType,
    const uint8_t*& payload,
    size_t& payloadLength)
  {
    if (length < HEADER_SIZE) {
      return Result::TOO_SHORT;
    }
    for (size_t i = 0; i < sizeof(MAGIC); ++i) {
      if (buffer[i] != MAGIC[i]) {
        return Result::BAD_MAGIC;
      }
    }
    if (get16(buffer + 4) != FORMAT_VERSION) {
      return Result::BAD_FORMAT;
    }
    if (get16(buffer + 6) != recordType) {
      return Result::WRONG_TYPE;
    }
    const uint32_t storedLength = get32(buffer + 8);
    if (storedLength != length - HEADER_SIZE) {
      return Result::BAD_LENGTH;
    }
    if (get32(buffer + 12) != crc32(buffer + HEADER_SIZE, storedLength)) {
      return Result::BAD_CRC;
    }
    payload = buffer + HEADER_SIZE;
    payloadLength = storedLength;
    return Result::OK;
  }
}
