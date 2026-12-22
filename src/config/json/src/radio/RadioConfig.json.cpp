#include "config/json/RadioConfig.json.h"
#include "config/json/CapabilitiesConfig.json.h"
#include "config/json/ControlConfig.json.h"
#include "config/json/SdrConfig.json.h"
#include "config/json/UiConfig.json.h"
#include "config/json/JsonReader.h"

namespace Config::Radio
{
  ResultCode fromJson(const JsonVariantConst& json, Fields& fields)
  {
    Json::Reader in(json);
    in.required(Capabilities::type, fields.capabilities, ResultCode::ERR_CONFIG_MISSING_CAPABILITIES);
    in.optional(Control::type, fields.control);
    in.optional(Sdr::type, fields.sdr);
    in.optional(Ui::type, fields.ui);
    return in.result();
  }
}

// inline Config::Radio::Fields tempConfig {
//   .control{
//     .sinks = {
//       Config::Control::SinkConfigVariant {
//         Config::DigitalOutput::Fields {
//           "digitaloutput",
//           Config::GpioLines::Fields{
//             .lines{ 23 },
//             .direction = "output", // Shouldn't have to set this for outputs
//             .bias = "none",
//             .edge = "rising" // What about level?
//           },
//           "ptt" // settingPath
//         }
//       },
//       Config::Control::SinkConfigVariant{
//         Config::FunCube::Fields{ "funcube" }
//       }
//     },
//     // .sources = {
//     // }
//   },
//   .receiver{
//     .iqIo{
//     }
//   },
//   .transmitter{
//     .iqIo{
//     }
//   },
//   .ui{
//     .face = "default"
//   }
// };