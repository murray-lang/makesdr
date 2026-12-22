#include "config/json/SdrConfig.json.h"
#include "config/json/IqReceiverConfig.json.h"
#include "config/json/IqTransmitterConfig.json.h"
#include "config/json/JsonReader.h"

namespace Config::Sdr
{
  ResultCode fromJson(JsonVariantConst json, Fields& fields)
  {
    Json::Reader in(json);
    in.required(IqReceiver::type, fields.receiver, ResultCode::ERR_CONFIG_RXTX_NO_RX);
    in.optional(IqTransmitter::type, fields.transmitter);
    return in.result();
  }
}
