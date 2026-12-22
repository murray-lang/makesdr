#pragma once
#include <ArduinoJson.h>
#include <type_traits>
#include "ResultCode.h"
#include "config/struct/ConfigBase.h"

/**
 * Helpers for the config fromJson() functions, so that each member is named once and looked up once.
 *
 *   ResultCode fromJson(const JsonVariantConst& json, Fields& fields)
 *   {
 *     Json::Reader in(json);
 *     in.required("sampleRate", fields.sampleRate, ResultCode::ERR_CONFIG_ADC_MISSING_SAMPLE_RATE);
 *     in.optional("reverse", fields.reverse, false);
 *     return in.result();
 *   }
 *
 * Values are converted by read(), chosen by the type of the destination:
 *   - arithmetic (incl. bool):  json.as<T>()
 *   - Optional<T>:              emplaced, then read into
 *   - Config::String:           copied from the JSON string
 *   - Vector<T>:                cleared, then one read() per array element
 *   - anything else:            its own fromJson(json, out), found by argument-dependent lookup,
 *                               so nested config structs need no glue.
 */
namespace Config::Json
{
  namespace detail
  {
    template <typename T>
    struct IsOptional : std::false_type {};
    template <typename T>
    struct IsOptional<Optional<T>> : std::true_type {};

    template <typename T>
    struct IsVector : std::false_type {};
#ifdef USE_ETL
    template <typename T, size_t N>
    struct IsVector<etl::vector<T, N>> : std::true_type {};
#else
    template <typename T, typename A>
    struct IsVector<std::vector<T, A>> : std::true_type {};
#endif

    template <typename V>
    bool isFull(const V& v)
    {
#ifdef USE_ETL
      return v.full();
#else
      (void)v;
      return false;
#endif
    }
  }

  // True if the member exists (even if its value is null), as JsonVariantConst::is<JsonVariantConst>().
  inline bool present(JsonVariantConst json)
  {
    return json.is<JsonVariantConst>();
  }

  template <typename T>
  ResultCode read(JsonVariantConst json, T& out)
  {
    if constexpr (std::is_arithmetic_v<T>) {
      out = json.as<T>();
      return ResultCode::OK;
    } else if constexpr (detail::IsOptional<T>::value) {
      out.emplace();
      ResultCode rc = read(json, *out);
      if (rc != ResultCode::OK) out.reset();
      return rc;
    } else if constexpr (std::is_assignable_v<T&, const char*>) {
      const char* str = json.as<const char*>();
      if (str == nullptr) return ResultCode::ERR_CONFIG_EXPECTED_STRING;
      out = str;
      return ResultCode::OK;
    } else if constexpr (detail::IsVector<T>::value) {
      out.clear();
      for (JsonVariantConst item : json.as<JsonArrayConst>()) {
        if (detail::isFull(out)) return ResultCode::ERR_CONFIG_TOO_MANY_ITEMS;
        ResultCode rc = read(item, out.emplace_back());
        if (rc != ResultCode::OK) return rc;
      }
      return ResultCode::OK;
    } else {
      return fromJson(json, out); // Argument-dependent lookup: the fromJson in T's namespace
    }
  }

  /**
   * Reads members of a JSON object. The first failure is latched: later calls do nothing, and
   * result() returns it. This gives the same early-out as returning on each failure, without
   * the repeated checks.
   */
  class Reader
  {
  public:
    explicit Reader(JsonVariantConst json) : m_json(json) {}

    // Reads a member that must be present. If it isn't, the result becomes ifMissing.
    template <typename T>
    Reader& required(const char* key, T& out, ResultCode ifMissing)
    {
      if (ok()) {
        JsonVariantConst value = m_json[key];
        m_result = present(value) ? read(value, out) : ifMissing;
      }
      return *this;
    }

    // Reads a member that may be absent, in which case out is set to fallback.
    template <typename T, typename D>
    Reader& optional(const char* key, T& out, const D& fallback)
    {
      if (ok()) {
        JsonVariantConst value = m_json[key];
        if (present(value)) {
          m_result = read(value, out);
        } else {
          out = fallback;
        }
      }
      return *this;
    }

    // Reads a member that may be absent, in which case out is left as it is.
    template <typename T>
    Reader& optional(const char* key, T& out)
    {
      if (ok()) {
        JsonVariantConst value = m_json[key];
        if (present(value)) m_result = read(value, out);
      }
      return *this;
    }

    [[nodiscard]] bool ok() const { return m_result == ResultCode::OK; }
    [[nodiscard]] ResultCode result() const { return m_result; }

  private:
    JsonVariantConst m_json;
    ResultCode m_result = ResultCode::OK;
  };
}
