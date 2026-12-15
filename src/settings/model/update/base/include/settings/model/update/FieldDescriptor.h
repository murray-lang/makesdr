#pragma once

#include <ResultCode.h>
#include "FieldPath.h"
#include <config/struct/FieldDescriptorConfig.h>

/**
 * A literal type: constexpr constructible so that pre-resolved descriptors
 * can be constant initialised (flash-resident, no static-init code, and
 * discardable by the linker when unused).
 */
class FieldDescriptor
{
public:
  constexpr FieldDescriptor() = default;

  constexpr FieldDescriptor(FieldPath path)
    : m_path(path)
  {
  }

  constexpr FieldDescriptor(FieldPath path, bool needsAutoComplete)
    : m_path(path)
    , m_needsAutoComplete(needsAutoComplete)
  {
  }

  constexpr FieldDescriptor(FieldPath path, bool needsAutoComplete, bool isIndirect)
    : m_path(path)
    , m_needsAutoComplete(needsAutoComplete)
    , m_isIndirect(isIndirect)
  {
  }

  /**
   * Build from wire-format tags (e.g. FieldUpdatePb.path). If any tag is out
   * of range or there are too many, the path is left empty, which matches no
   * field.
   */
  constexpr FieldDescriptor(const uint32_t* path, uint16_t pathCount, bool needsAutoComplete, bool isIndirect)
    : m_needsAutoComplete(needsAutoComplete)
    , m_isIndirect(isIndirect)
  {
    (void)m_path.assign(path, path + pathCount);
  }

  ResultCode configure(const Config::FieldDescriptor::Fields& fields);

  [[nodiscard]] constexpr FieldPath& getPath() { return m_path; }
  [[nodiscard]] constexpr const FieldPath& getPath() const { return m_path; }

  [[nodiscard]] constexpr bool needsAutoComplete() const { return m_needsAutoComplete; }
  constexpr void setNeedsAutoComplete(bool needsAutoComplete)
  {
    m_needsAutoComplete = needsAutoComplete;
  }

  [[nodiscard]] constexpr bool isIndirect() const { return m_isIndirect; }
  constexpr void setIsIndirect(bool isIndirect) { m_isIndirect = isIndirect; }

  [[nodiscard]] constexpr bool isRequest() const
  {
    return !m_path.empty() && m_path.at(0) == 0;
  }

private:
  FieldPath m_path;
  bool m_needsAutoComplete{false};
  bool m_isIndirect{false};
};
