#include "radioConfig.h"

/*
 * The whole radio configuration as one constexpr object, so it lives in flash.
 *
 * Config::Vector is etl::span<const T> when CONFIG_IS_CONSTEXPR is defined, and a span can't
 * own an inline list such as { 4, 8 }. So every list is a named constexpr array, declared
 * before the object that refers to it, leaves first.
 *
 * Aggregates with base classes (most Fields derive from Config::Alternative) can't use
 * designated initialisers, so those are positional, bases first. Fields with no base, such
 * as Radio::Fields and IqIo::Fields, can use designated initialisers.
 */

namespace
{
  using namespace Config;

  // ---- Control sinks ----------------------------------------------------------------------

  constexpr UsbControlSinks::UsbControlSinkConfigVariant usbControlDevices[] = {
    SoftRock::Fields{}
  };

  constexpr Control::SinkConfigVariant controlSinks[] = {
    UsbControlSinks::Fields{ Alternative{ "usbControlSinks" }, usbControlDevices }
  };

  // ---- Control sources: digital inputs ----------------------------------------------------

  constexpr uint32_t encoder1Lines[] = { 4, 8 };
  constexpr uint32_t encoder2Lines[] = { 1, 3 };
  constexpr uint32_t buttonLines[] = { 13 };

  // Base order matters: DigitalInput::Fields : GpioInputLines::Fields, Alternative
  constexpr DigitalInput::Fields digitalInputs[] = {
    { // Rotary encoder 1
      GpioInputLines::Fields{
        GpioLines::Fields{ encoder1Lines, "input", "none", "both" },
        false, // debounce
        true,  // activeHigh
        true   // isRotaryEncoder
      },
      Alternative{ DigitalInput::type }
    },
    { // Rotary encoder 2
      GpioInputLines::Fields{
        GpioLines::Fields{ encoder2Lines, "input", "none", "both" },
        false, // debounce
        true,  // activeHigh
        true   // isRotaryEncoder
      },
      Alternative{ DigitalInput::type }
    },
    { // Encoder 1's press switch
      GpioInputLines::Fields{
        GpioLines::Fields{ buttonLines, "input", "none", "both" },
        true,  // debounce
        true,  // activeHigh
        false  // isRotaryEncoder
      },
      Alternative{ DigitalInput::type },
      0 // relatedEncoderIndex
    }
  };

  // contexts[c][i] binds digitalInputs[i] in context c. { path, altPath }; "" = no target.
  constexpr FieldBindings::Pair context0[] = {
    {
      "active_bands.focus_band.focus_pipeline.base.rf.frequency",
      "active_bands.focus_band.rf.frequency"
    },
    {
      "active_bands.focus_band.focus_pipeline.base.iq_corrections.amplitude",
      "active_bands.focus_band.focus_pipeline.base.iq_corrections.phase"
    }
  };

  constexpr FieldBindings::Context bindingContexts[] = {
    context0,
    {} // Context 1: nothing bound
  };

  constexpr Control::SourceConfigVariant controlSources[] = {
    DigitalInputs::Fields{ Alternative{ DigitalInputs::type }, bindingContexts, digitalInputs }
  };

  // ---- The radio --------------------------------------------------------------------------

  constexpr Radio::Fields config = {
    .capabilities = {},
    .control = { .sinks = controlSinks, .sources = controlSources },
    .sdr = Sdr::Fields{
      .receiver = IqReceiver::Fields{
        .iqIo = {
          // IQ from the ADCs
          .iqSource = AdcIqSource::Fields{ Alternative{ AdcIqSource::type }, 48000 },
          // Speaker on receive, line-in on transmit (half duplex): the WM8994 on SAI2.
          .audioOutput = SaiAudio::Fields{ Alternative{ SaiAudio::type } }
        }
      }
    },
    .ui = {}
  };
}

const Config::Radio::Fields& radioConfig()
{
  return config;
}
