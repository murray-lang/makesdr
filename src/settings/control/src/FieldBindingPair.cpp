#include "settings/control/binding/FieldBindingPair.h"

ResultCode
FieldBindingPair::configure(const Config::FieldBindings::Pair& config, ResolveDottedStringFunc resolver)
{
  m_primary = FieldDescriptor();
  m_alt = FieldDescriptor();
#ifdef USE_DOTTED_STRING_PATHS
  // An empty path means "no target"
  if (!config.path.empty()) {
    ResultCode rc = resolver(config.path.c_str(), m_primary);
    if (rc != ResultCode::OK) return rc;
  }
  if (!config.altPath.empty()) {
    ResultCode rc = resolver(config.altPath.c_str(), m_alt);
    if (rc != ResultCode::OK) return rc;
  }
#else
  (void)resolver;
  if (!config.descriptor.tags.empty()) {
    ResultCode rc = m_primary.configure(config.descriptor);
    if (rc != ResultCode::OK) return rc;
  }
  if (!config.altDescriptor.tags.empty()) {
    ResultCode rc = m_alt.configure(config.altDescriptor);
    if (rc != ResultCode::OK) return rc;
  }
#endif
  return ResultCode::OK;
}
