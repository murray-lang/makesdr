#pragma once

#include <ResultCode.h>

#include <cstddef>
#include <cstdint>
#include <initializer_list>

namespace FieldPathDetail
{
  // Deliberately not constexpr: reaching this during constant evaluation
  // (e.g. a constexpr FieldPath with too many tags) is a compile error.
  inline void capacityExceeded() {}
}

/**
 * Fixed-capacity sequence of protobuf field tags addressing a field within
 * the settings message tree.
 *
 * A literal type, so FieldPath (and FieldDescriptor) objects can be constant
 * initialised: they then live in flash, need no static-init code, and can be
 * discarded by --gc-sections when unreferenced.
 *
 * Tags are 16 bits, matching nanopb's default pb_size_t. The wire format
 * (FieldUpdatePb.path, repeated uint32) is wider; use assign() to convert and
 * validate when reading tags from outside.
 *
 * A leading 0 tag denotes a request rather than a field (see
 * FieldDescriptor::isRequest()).
 */
class FieldPath
{
public:
  using value_type = uint16_t;
  static constexpr size_t CAPACITY = MAX_FIELD_PATH_LENGTH;
  static constexpr uint32_t MAX_TAG = UINT16_MAX;

  constexpr FieldPath() = default;

  constexpr FieldPath(std::initializer_list<value_type> tags)
  {
    for (value_type tag : tags) {
      if (!push_back(tag)) {
        FieldPathDetail::capacityExceeded();
        break;
      }
    }
  }

  /**
   * Replace the contents with tags from [first, last), validating each.
   * On failure the path is left empty.
   */
  template <typename It>
  constexpr ResultCode assign(It first, It last)
  {
    clear();
    for (; first != last; ++first) {
      const auto tag = *first;
      if (tag > MAX_TAG) {
        clear();
        return ResultCode::ERR_SETTING_UNKNOWN_TAG;
      }
      if (!push_back(static_cast<value_type>(tag))) {
        clear();
        return ResultCode::ERR_SETTING_PATH_TOO_LONG;
      }
    }
    return ResultCode::OK;
  }

  [[nodiscard]] constexpr size_t size() const { return m_size; }
  [[nodiscard]] constexpr bool empty() const { return m_size == 0; }
  [[nodiscard]] constexpr bool full() const { return m_size == CAPACITY; }
  [[nodiscard]] static constexpr size_t capacity() { return CAPACITY; }

  // Unchecked, like std::vector::operator[].
  [[nodiscard]] constexpr value_type operator[](size_t i) const { return m_tags[i]; }

  // Out of range returns 0, which is never a valid protobuf field tag.
  [[nodiscard]] constexpr value_type at(size_t i) const { return i < m_size ? m_tags[i] : 0; }
  [[nodiscard]] constexpr value_type back() const { return m_size ? m_tags[m_size - 1] : 0; }

  [[nodiscard]] constexpr const value_type* begin() const { return m_tags; }
  [[nodiscard]] constexpr const value_type* end() const { return m_tags + m_size; }

  // Returns false (and leaves the path unchanged) if already full.
  constexpr bool push_back(value_type tag)
  {
    if (full()) return false;
    m_tags[m_size++] = tag;
    return true;
  }

  constexpr void clear() { m_size = 0; }

  friend constexpr bool operator==(const FieldPath& lhs, const FieldPath& rhs)
  {
    if (lhs.m_size != rhs.m_size) return false;
    for (size_t i = 0; i < lhs.m_size; ++i) {
      if (lhs.m_tags[i] != rhs.m_tags[i]) return false;
    }
    return true;
  }

private:
  value_type m_tags[CAPACITY]{};
  uint8_t m_size{};
};

static_assert(FieldPath::CAPACITY <= UINT8_MAX);
