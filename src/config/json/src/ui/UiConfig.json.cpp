#include "config/json/UiConfig.json.h"
#include "config/json/JsonReader.h"

namespace Config::Ui
{
  ResultCode fromJson(JsonVariantConst json, Fields& fields)
  {
    Json::Reader in(json);
    in.optional("face", fields.face, "default");
    return in.result();
  }
}
