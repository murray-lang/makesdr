#include "config/json/GpioLinesConfig.json.h"
#include "config/json/JsonReader.h"

namespace Config::GpioLines
{
  ResultCode fromJson(const JsonVariantConst& json, Fields& fields)
  {
    fields.lines.clear();

    Json::Reader in(json);
    in.required("lines", fields.lines, ResultCode::ERR_CONFIG_GPIO_MISSING_LINES);
    in.required("direction", fields.direction, ResultCode::ERR_CONFIG_GPIO_MISSING_DIRECTION);
    in.optional("bias", fields.bias, "none");
    in.optional("edge", fields.edge, "rising");
    return in.result();
  }
}
