#pragma once
#include <cstddef>
#include <cstdint>

/**
 * Config structs come in three flavours, chosen by the build:
 *
 *  - std (neither macro):  std::string / std::vector / std::optional. Linux, filled from JSON.
 *  - USE_ETL:              etl::string / etl::vector / etl::optional. Fixed capacity, no heap;
 *                          can be filled at runtime (e.g. from JSON) on embedded targets.
 *  - CONFIG_IS_CONSTEXPR:  ConstString / etl::span<const T> / std::optional. Every config
 *                          type is a literal type, so a whole config can be a constexpr
 *                          object in flash: no RAM, no runtime construction. Spans point at
 *                          other constexpr arrays. Requires USE_ETL; can't be filled from JSON.
 *
 * Config headers use Config::String, Config::Vector and Config::Optional rather than naming
 * the containers, so that they compile in all three. Readers should stick to the common
 * subset: iteration, size(), empty(), operator[], and for strings c_str() and ==.
 *
 * etl::optional isn't used for CONFIG_IS_CONSTEXPR because, without the STL, it is only
 * constexpr for fundamental types. std::optional is header-only and never allocates.
 */

#if defined(CONFIG_IS_CONSTEXPR) && !defined(USE_ETL)
#error "CONFIG_IS_CONSTEXPR requires USE_ETL"
#endif

#ifdef USE_ETL
#include <etl/string.h>
#include <etl/vector.h>
#include <etl/span.h>
#include "etl/variant.h"
#include "etl/optional.h"

using etl::optional;
#else
#include <string>
#include <vector>
#include <variant>
#include <optional>

using std::optional;
#endif

#ifdef CONFIG_IS_CONSTEXPR
#include <optional>
#include "ConstString.h"
#endif

#include <ResultCode.h>

#define TYPE_LENGTH_INCL_0 24

namespace Config
{
#if defined(CONFIG_IS_CONSTEXPR)
  template <size_t maxLengthInclNul>
  using String = ConstString;
  template <typename T, size_t maxSize>
  using Vector = etl::span<const T>;
  template <typename T>
  using Optional = std::optional<T>;
#elif defined(USE_ETL)
  template <size_t maxLengthInclNul>
  using String = etl::string<maxLengthInclNul>;
  template <typename T, size_t maxSize>
  using Vector = etl::vector<T, maxSize>;
  template <typename T>
  using Optional = etl::optional<T>;
#else
  template <size_t maxLengthInclNul>
  using String = std::string;
  template <typename T, size_t maxSize>
  using Vector = std::vector<T>;
  template <typename T>
  using Optional = std::optional<T>;
#endif

  using TypeString = String<TYPE_LENGTH_INCL_0>;
  using FieldPathString = String<MAX_DOTTED_STRING_LENGTH>;
  using FieldPathTags = Vector<uint32_t, MAX_FIELD_PATH_LENGTH>;

  struct Alternative
  {
    TypeString type;
  };
}
