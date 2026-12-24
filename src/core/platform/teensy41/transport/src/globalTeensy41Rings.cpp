#include "transport/teensy41/globalTeensy41Rings.h"

#include "board.h"

TaskMetaMessageRings&
globalTeensy41MetaRings()
{
  BOARD_OCRAM_BSS static TaskMetaMessageRings rings;
  return rings;
}

TaskRxMeteringMessageRings&
globalTeensy41RxMeteringRings()
{
  BOARD_OCRAM_BSS static TaskRxMeteringMessageRings rings;
  return rings;
}

TaskUpdateMessageRings&
globalTeensy41UpdateRings()
{
  BOARD_OCRAM_BSS static TaskUpdateMessageRings rings;
  return rings;
}

TaskSpectrumMessageRings&
globalTeensy41SpectrumRings()
{
  BOARD_OCRAM_BSS static TaskSpectrumMessageRings rings;
  return rings;
}
