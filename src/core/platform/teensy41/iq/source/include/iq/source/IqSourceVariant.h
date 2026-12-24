#pragma once
#include <CrossPlatformTypes.h>
#include "ShieldIqSource.h"
#include "UsbAudioIqSource.h"

using IqSourceVariant = variant<monostate, UsbAudioIqSource, ShieldIqSource>;
