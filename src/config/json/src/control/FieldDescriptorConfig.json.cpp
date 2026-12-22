#include "config/json/FieldDescriptorConfig.json.h"
#include "config/json/JsonReader.h"

#include <ResultCode.h>

namespace Config::FieldDescriptor
{
  ResultCode fromJson(const JsonVariantConst& json, Fields& fields)
  {
    FieldPathTags tags;
    for (JsonVariantConst v : json["tags"].as<JsonArrayConst>()) {
      if (v.is<uint32_t>()) {
        tags.push_back(v.as<uint32_t>());
      } else {
        return ResultCode::ERR_CONFIG_INVALID_SETTING_PATH_TAG;
      }
    }
    fields.tags = tags;

    Json::Reader in(json);
    in.optional("isIndirect", fields.isIndirect, false);
    in.optional("needsAutoComplete", fields.needsAutoComplete, false);
    return in.result();
  }
}
