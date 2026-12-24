#include "radioConfig.h"

// For how these are written, see examples/stm32h745i-disco/single-iq-rx/cm4/config.
namespace
{
  using namespace Config;

  constexpr UsbControlSinks::UsbControlSinkConfigVariant usbControlDevices[] = {
    FunCube::Fields{}
  };

  constexpr Control::SinkConfigVariant controlSinks[] = {
    UsbControlSinks::Fields{ Alternative{ UsbControlSinks::type }, usbControlDevices }
  };

  constexpr FrequencyRange::Fields frequencyRanges[] = {
    { .min = 150000, .max = 240000000 },
    { .min = 420000000, .max = 1900000000 }
  };

  // The FunCube's I/Q
  constexpr Audio::Fields iqInput{
    Alternative{ Audio::type },
    true,   // isInput
    true,   // isIq
    "",     // soundApi
    "",     // searchExpression
    192000, // sampleRate
    2,      // channelCount
    ""      // format
  };

  constexpr Radio::Fields config = {
    .capabilities = { .frequencyRanges = frequencyRanges },
    .control = { .sinks = controlSinks, .sources = {} },
    .sdr = Sdr::Fields{
      .receiver = IqReceiver::Fields{
        .iqIo = {
          .iqSource = AudioSignalIqSource::Fields{
            AudioIqSource::Fields{ Alternative{ AudioSignalIqSource::type }, iqInput },
            false // reverse
          },
          // The shield plugged onto the Teensy
          .audioOutput = SaiAudio::Fields{ Alternative{ SaiAudio::type }, 1 }
        }
      },
      .transmitter = {} // not yet
    },
    .ui = {}
  };
}

const Config::Radio::Fields&
radioConfig()
{
  return config;
}
