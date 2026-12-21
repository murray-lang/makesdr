#include "settings/control/binding/FieldBindingContexts.h"

ResultCode
FieldBindingContexts::configure(const Config::FieldBindings::Contexts& config, ResolveDottedStringFunc resolver)
{
  m_contexts.clear();
  for (const auto& contextConfig : config) {
#ifdef USE_ETL
    if (m_contexts.full()) return ResultCode::ERR_SETTING_CONTROL_TOO_MANY_BINDINGS;
#endif
    Context& context = m_contexts.emplace_back();
    for (const auto& pairConfig : contextConfig) {
#ifdef USE_ETL
      if (context.full()) return ResultCode::ERR_SETTING_CONTROL_TOO_MANY_BINDINGS;
#endif
      ResultCode rc = context.emplace_back().configure(pairConfig, resolver);
      if (rc != ResultCode::OK) return rc;
    }
  }
  return ResultCode::OK;
}
