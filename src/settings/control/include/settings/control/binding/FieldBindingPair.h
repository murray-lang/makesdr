#pragma once

#include <ResultCode.h>
#include <config/struct/FieldBindingsConfig.h>
#include <settings/model/update/FieldDescriptor.h>
#include <settings/model/update/ResolveDottedStringFunc.h>

/**
 * What one control input (slot) drives in one context: a primary target and an optional
 * alternative. The input decides which to use (e.g. an encoder uses the alternative while its
 * press switch is held). Immutable once configured, so inputs can safely hold pointers to it.
 */
class FieldBindingPair
{
public:
  FieldBindingPair() = default;

  ResultCode configure(const Config::FieldBindings::Pair& config, ResolveDottedStringFunc resolver);

  [[nodiscard]] bool hasPrimary() const { return !m_primary.getPath().empty(); }
  [[nodiscard]] bool hasAlt() const { return !m_alt.getPath().empty(); }
  [[nodiscard]] bool isEmpty() const { return !hasPrimary() && !hasAlt(); }

  [[nodiscard]] const FieldDescriptor* primary() const { return hasPrimary() ? &m_primary : nullptr; }
  [[nodiscard]] const FieldDescriptor* alt() const { return hasAlt() ? &m_alt : nullptr; }

  /** The alternative if requested and bound, otherwise the primary (nullptr if neither is bound). */
  [[nodiscard]] const FieldDescriptor* select(bool useAlt) const
  {
    if (useAlt && hasAlt()) return &m_alt;
    return primary();
  }

private:
  FieldDescriptor m_primary;
  FieldDescriptor m_alt;
};
