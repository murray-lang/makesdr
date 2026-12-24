#include "transport/teensy41/globalTeensy41DualIqSplitRings.h"

#include "board.h"

Teensy41SplitBandDualIqSettingsRings&
globalTeensy41DualIqSplitRings()
{
  BOARD_OCRAM_BSS static Teensy41SplitBandDualIqSettingsRings rings;
  return rings;
}
