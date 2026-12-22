#include "config/json/DigitalOutputConfig.json.h"
#include "config/json/GpioLinesConfig.json.h"
#include "config/json/FieldDescriptorConfig.json.h"
#include "config/json/JsonReader.h"

namespace Config::DigitalOutput
{
  ResultCode fromJson(const JsonVariantConst& json, Fields& fields)
  {
    fields.type = type;
    ResultCode result = GpioLines::fromJson(json, fields);
    if (result != ResultCode::OK) return result;

    const JsonVariantConst settingPath = json["settingPath"];
    if (Json::present(settingPath)) {
#ifdef USE_DOTTED_STRING_PATHS
      return Json::read(settingPath, fields.settingPath);
#else
      return ResultCode::ERR_CONFIG_DOTTED_STRINGS_NOT_SUPPORTED;
#endif
    }
    const JsonVariantConst settingDescriptor = json["settingDescriptor"];
    if (Json::present(settingDescriptor)) {
      return Json::read(settingDescriptor, fields.settingDescriptor);
    }
    return ResultCode::ERR_CONFIG_MISSING_SETTING_PATH;
  }
}
