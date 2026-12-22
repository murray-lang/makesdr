#include "config/json/FieldBindingsConfig.json.h"
#include "config/json/FieldDescriptorConfig.json.h"
#include "config/json/JsonReader.h"

namespace Config::FieldBindings
{
  static ResultCode pairFromJson(const JsonVariantConst& json, Pair& pair)
  {
#ifdef USE_DOTTED_STRING_PATHS
    Json::Reader in(json);
    in.optional("path", pair.path);
    in.optional("altPath", pair.altPath);
#else
    if (Json::present(json["path"]) || Json::present(json["altPath"])) {
      return ResultCode::ERR_CONFIG_DOTTED_STRINGS_NOT_SUPPORTED;
    }
    Json::Reader in(json);
    in.optional("descriptor", pair.descriptor);
    in.optional("altDescriptor", pair.altDescriptor);
#endif
    return in.result();
  }

  ResultCode fromJson(const JsonVariantConst& json, Contexts& contexts)
  {
    contexts.clear();
    for (JsonVariantConst contextJson : json.as<JsonArrayConst>()) {
      if (Json::detail::isFull(contexts)) return ResultCode::ERR_SETTING_CONTROL_TOO_MANY_BINDINGS;
      Context& context = contexts.emplace_back();
      for (JsonVariantConst pairJson : contextJson.as<JsonArrayConst>()) {
        if (Json::detail::isFull(context)) return ResultCode::ERR_SETTING_CONTROL_TOO_MANY_BINDINGS;
        ResultCode rc = pairFromJson(pairJson, context.emplace_back());
        if (rc != ResultCode::OK) return rc;
      }
    }
    return ResultCode::OK;
  }
}
