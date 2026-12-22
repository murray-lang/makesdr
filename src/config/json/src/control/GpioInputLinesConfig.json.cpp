#include "config/json/GpioInputLinesConfig.json.h"
#include "config/json/GpioLinesConfig.json.h"
#include "config/json/JsonReader.h"

namespace Config::GpioInputLines
{
  ResultCode fromJson(const JsonVariantConst& json, Fields& fields)
  {
    ResultCode result = GpioLines::fromJson(json, fields);
    if (result != ResultCode::OK) return result;

    Json::Reader in(json);
    in.optional("debounce", fields.debounce, false);
    in.optional("activeHigh", fields.activeHigh, true);
    in.optional("rotaryEncoder", fields.isRotaryEncoder, false);
    return in.result();
  }
}
