#pragma once

#include <cstddef>

namespace Config
{
  /**
   * The string type of config structs when CONFIG_IS_CONSTEXPR is defined: a
   * view of a string literal (or any NUL-terminated string that outlives it),
   * so that a whole config can be a constexpr object in flash.
   *
   * Provides the subset of etl::string / std::string that config readers use:
   * c_str(), data(), size(), empty(), begin()/end() and ==.
   */
  class ConstString
  {
  public:
    constexpr ConstString() = default;

    // Implicit, so that config aggregates can be initialised with "literals".
    constexpr ConstString(const char* str)
      : m_str(str != nullptr ? str : "")
      , m_size(length(m_str))
    {
    }

    [[nodiscard]] constexpr const char* c_str() const { return m_str; }
    [[nodiscard]] constexpr const char* data() const { return m_str; }
    [[nodiscard]] constexpr size_t size() const { return m_size; }
    [[nodiscard]] constexpr size_t length() const { return m_size; }
    [[nodiscard]] constexpr bool empty() const { return m_size == 0; }
    [[nodiscard]] constexpr const char* begin() const { return m_str; }
    [[nodiscard]] constexpr const char* end() const { return m_str + m_size; }

    friend constexpr bool operator==(const ConstString& a, const ConstString& b)
    {
      if (a.m_size != b.m_size) {
        return false;
      }
      for (size_t i = 0; i < a.m_size; ++i) {
        if (a.m_str[i] != b.m_str[i]) {
          return false;
        }
      }
      return true;
    }

    friend constexpr bool operator==(const ConstString& a, const char* b)
    {
      return a == ConstString(b);
    }

  private:
    static constexpr size_t length(const char* str)
    {
      size_t n = 0;
      while (str[n] != '\0') {
        ++n;
      }
      return n;
    }

    const char* m_str = "";
    size_t m_size = 0;
  };
}
