#pragma once

#include <cstdint>

#define MAX_FIELD_NAME_LENGTH 32

// Field name to tag mappings (organized by message type)
struct FieldEntry {
  const char* name{};
  uint16_t tag{};  // protobuf field tag; matches FieldPath::value_type
  const FieldEntry* submsg{};  // Pointer to submessage field table, or nullptr
  bool isIndirect = false;
  bool needsAutoComplete = false;
};