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

  // Two rotary encoders with press switches, between their pins and ground. Lines are Teensy pins.
  constexpr uint32_t encoder1Lines[] = { 27, 26 }; // swap them to reverse the direction
  constexpr uint32_t encoder1SwitchLines[] = { 28 };
  constexpr uint32_t encoder2Lines[] = { 30, 29 };
  constexpr uint32_t encoder2SwitchLines[] = { 31 };

  constexpr DigitalInput::Fields
  encoder(GpioLines::LinesVector lines)
  {
    return {
      GpioInputLines::Fields{
        GpioLines::Fields{ lines, "input", "pull-up", "both" },
        false, // debounce
        false, // activeHigh
        true   // isRotaryEncoder
      },
      Alternative{ DigitalInput::type }
    };
  }

  constexpr DigitalInput::Fields
  encoderSwitch(GpioLines::LinesVector lines, int8_t encoderIndex)
  {
    return {
      GpioInputLines::Fields{
        GpioLines::Fields{ lines, "input", "pull-up", "both" },
        true,  // debounce
        false, // activeHigh
        false  // isRotaryEncoder
      },
      Alternative{ DigitalInput::type },
      encoderIndex
    };
  }

  constexpr DigitalInput::Fields digitalInputs[] = {
    encoder(encoder1Lines),
    encoder(encoder2Lines),
    encoderSwitch(encoder1SwitchLines, 0),
    encoderSwitch(encoder2SwitchLines, 1)
  };

  // What each of digitalInputs changes: { when turned, when turned while pressed }
  constexpr FieldBindings::Pair inputBindings[] = {
    {
      "active_bands.focus_band.focus_pipeline.base.rf.frequency",
      "active_bands.focus_band.rf.frequency"
    },
    { "receiver.af.volume", "" }
    // The switches do nothing of their own yet
  };

  constexpr FieldBindings::Context bindingContexts[] = { inputBindings };

  constexpr Control::SourceConfigVariant controlSources[] = {
    DigitalInputs::Fields{ Alternative{ DigitalInputs::type }, bindingContexts, digitalInputs }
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
    .control = { .sinks = controlSinks, .sources = controlSources },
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
