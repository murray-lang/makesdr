#pragma once
#include <CrossPlatformTypes.h>
#include "SaiAudioOutput.h"

using AudioOutputVariant = variant<monostate, SaiAudioOutput>;
