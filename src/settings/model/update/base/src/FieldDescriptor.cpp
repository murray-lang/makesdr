#include "settings/model/update/FieldDescriptor.h"

ResultCode
FieldDescriptor::configure(const Config::FieldDescriptor::Fields& fields)
{
  // Config tags are wider than FieldPath tags, so convert with validation.
  ResultCode rc = m_path.assign(fields.tags.begin(), fields.tags.end());
  if (rc != ResultCode::OK) {
    return rc;
  }
  m_isIndirect = fields.isIndirect;
  m_needsAutoComplete = fields.needsAutoComplete;
  return ResultCode::OK;
}
