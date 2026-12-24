#pragma once

#include <settings/model/radio/iq/SplitBandDualIqRxTxSettings.h>
#include <transport/teensy41/globalTeensy41Rings.h>

using Teensy41SplitBandDualIqSettingsRings = TaskSettingsMessageRingsT<SplitBandDualIqRxTxSettings>;

// See globalTeensy41Rings.h
Teensy41SplitBandDualIqSettingsRings& globalTeensy41DualIqSplitRings();
