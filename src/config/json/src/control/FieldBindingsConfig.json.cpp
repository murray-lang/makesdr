#include "config/json/FieldBindingsConfig.json.h"
#include "config/json/FieldDescriptorConfig.json.h"

namespace Config::FieldBindings
{
  template <typename V>
  static bool isFull(const V& v)
  {
#ifdef USE_ETL
    return v.full();
#else
    (void)v;
    return false;
#endif
  }

  static ResultCode pairFromJson(const JsonVariantConst& json, Pair& pair)
  {
#ifdef USE_DOTTED_STRING_PATHS
    if (json["path"].is<const char*>()) {
      pair.path = json["path"].as<const char*>();
    }
    if (json["altPath"].is<const char*>()) {
      pair.altPath = json["altPath"].as<const char*>();
    }
#else
    if (json["path"].is<JsonVariantConst>() || json["altPath"].is<JsonVariantConst>()) {
      return ResultCode::ERR_CONFIG_DOTTED_STRINGS_NOT_SUPPORTED;
    }
    if (json["descriptor"].is<JsonVariantConst>()) {
      ResultCode rc = FieldDescriptor::fromJson(json["descriptor"], pair.descriptor);
      if (rc != ResultCode::OK) return rc;
    }
    if (json["altDescriptor"].is<JsonVariantConst>()) {
      ResultCode rc = FieldDescriptor::fromJson(json["altDescriptor"], pair.altDescriptor);
      if (rc != ResultCode::OK) return rc;
    }
#endif
    return ResultCode::OK;
  }

  ResultCode fromJson(const JsonVariantConst& json, Contexts& contexts)
  {
    contexts.clear();
    for (JsonVariantConst contextJson : json.as<JsonArrayConst>()) {
      if (isFull(contexts)) return ResultCode::ERR_SETTING_CONTROL_TOO_MANY_BINDINGS;
      Context& context = contexts.emplace_back();
      for (JsonVariantConst pairJson : contextJson.as<JsonArrayConst>()) {
        if (isFull(context)) return ResultCode::ERR_SETTING_CONTROL_TOO_MANY_BINDINGS;
        ResultCode rc = pairFromJson(pairJson, context.emplace_back());
        if (rc != ResultCode::OK) return rc;
      }
    }
    return ResultCode::OK;
  }
}
