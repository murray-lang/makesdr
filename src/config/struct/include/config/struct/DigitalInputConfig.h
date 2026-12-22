#pragma once

#include "ConfigBase.h"
#include "GpioInputLinesConfig.h"

namespace Config::DigitalInput
{
  static constexpr auto type = "digitalinput";

  // How a (non-encoder) button reports to its bound field. Encoders always report DELTA.
  enum class Meaning : uint8_t
  {
    VALUE, // true on press, false on release
    DELTA  // +1 per press (bool targets toggle, enums step)
  };

  struct Fields : GpioInputLines::Fields, Alternative
  {
    // For a press switch built into a rotary encoder: index (in DigitalInputs::Fields::inputs) of that encoder.
    // While held, the encoder uses its alternative binding; a press with no turn is reported as DELTA +1.
    Optional<int8_t> relatedEncoderIndex;
    // Buttons only. Defaults to VALUE. Ignored for encoders and encoder press switches.
    Optional<Meaning> meaning;
  };
}
