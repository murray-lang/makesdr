#include "config/json/IqTransmitterConfig.json.h"
#include "config/json/IqIoConfig.json.h"
#include "config/json/JsonReader.h"

namespace Config::IqTransmitter
{
  ResultCode fromJson(JsonVariantConst json, Fields& fields)
  {
    Json::Reader in(json);
    in.required("iqIo", fields.iqIo, ResultCode::ERR_CONFIG_TX_NO_IQ_IO);
    return in.result();
  }
}
