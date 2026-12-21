#pragma once

#include <CrossPlatformTypes.h>
#include <ResultCode.h>
#include <config/struct/FieldBindingsConfig.h>
#include <settings/model/update/ResolveDottedStringFunc.h>
#include "FieldBindingPair.h"

#ifdef USE_ETL
#include <etl/vector.h>
#else
#include <vector>
#endif

/**
 * The binding table of a control source: one FieldBindingPair per slot, per context.
 * Immutable once configured. On a context switch the owning source hands each of its inputs a
 * pointer to that input's pair, so the per-event path does no lookup at all.
 *
 * Note: etl::vector storage moves with the object, so pointers obtained from get() are invalidated
 * when the owner is moved; owners must re-bind after a move.
 */
class FieldBindingContexts
{
public:
#ifdef USE_ETL
  using Context  = etl::vector<FieldBindingPair, MAX_FIELD_BINDING_SLOTS>;
  using Contexts = etl::vector<Context, MAX_FIELD_BINDING_CONTEXTS>;
#else
  using Context  = std::vector<FieldBindingPair>;
  using Contexts = std::vector<Context>;
#endif

  FieldBindingContexts() = default;

  ResultCode configure(const Config::FieldBindings::Contexts& config, ResolveDottedStringFunc resolver);

  [[nodiscard]] size_t contextCount() const { return m_contexts.size(); }
  [[nodiscard]] size_t slotCount(size_t context) const
  {
    return context < m_contexts.size() ? m_contexts[context].size() : 0;
  }

  /** The pair for a slot in a context, or nullptr if out of range or empty (slot inert in that context). */
  [[nodiscard]] const FieldBindingPair* get(size_t context, size_t slot) const
  {
    if (context >= m_contexts.size()) return nullptr;
    const Context& c = m_contexts[context];
    if (slot >= c.size() || c[slot].isEmpty()) return nullptr;
    return &c[slot];
  }

private:
  Contexts m_contexts;
};
