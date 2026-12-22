#include "config/json/IqReceiverConfig.json.h"
#include "config/json/IqIoConfig.json.h"
#include "config/json/JsonReader.h"

namespace Config::IqReceiver
{
  ResultCode fromJson(JsonVariantConst json, Fields& fields)
  {
    Json::Reader in(json);
    in.required("iqIo", fields.iqIo, ResultCode::ERR_CONFIG_RX_NO_IQ_IO);
    return in.result();
  }
}
