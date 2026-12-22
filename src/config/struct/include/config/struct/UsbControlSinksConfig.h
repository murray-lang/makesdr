#pragma once
#include <CrossPlatformTypes.h>
#include "config/struct/ConfigBase.h"
#include "config/struct/FunCubeConfig.h"
#include "config/struct/SoftRockConfig.h"

namespace Config::UsbControlSinks
{
  static constexpr auto type = "usbcontrolsinks";

  using UsbControlSinkConfigVariant = variant<FunCube::Fields, SoftRock::Fields>;

  using UsbControlSinkConfigVector = Vector<UsbControlSinkConfigVariant, MAX_USB_CONTROL_SINKS>;

  struct Fields : Alternative
  {
    UsbControlSinkConfigVector devices;
  };
}