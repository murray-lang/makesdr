#pragma once

#include <CrossPlatformTypes.h>
#include "ConfigBase.h"
#include "IqReceiverConfig.h"
#include "IqTransmitterConfig.h"

namespace Config::Sdr
{
  static constexpr auto type = "sdr";

  struct Fields
  {
    Optional<IqReceiver::Fields> receiver;
    Optional<IqTransmitter::Fields> transmitter;
  };
}
