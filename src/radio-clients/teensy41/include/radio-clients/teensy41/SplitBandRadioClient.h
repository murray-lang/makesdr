#pragma once

#include <radio-clients/RadioClientT.h>
#include <transport/client/IqCapableClientTransportT.h>
#include <transport/freertos/TaskDispatcher.h>
#include <transport/freertos/TaskRecipientT.h>
#include <transport/teensy41/globalTeensy41DualIqSplitRings.h>

/**
 * A client of the split band radio, in another task of the same program. See RadioClientT.
 *
 * The hosting task calls start(), then waitAndDispatch() in its loop in place of its delay.
 */
class SplitBandRadioClient : public RadioClientT<IqCapableClientTransportT<
  TaskRecipientT,
  TaskDispatcher,
  Teensy41SplitBandDualIqSettingsRings,
  TaskUpdateMessageRings,
  TaskMetaMessageRings,
  TaskRxMeteringMessageRings,
  TaskSpectrumMessageRings
>>
{
public:
  SplitBandRadioClient()
    : RadioClientT(
      globalTeensy41DualIqSplitRings(),
      globalTeensy41UpdateRings(),
      globalTeensy41MetaRings(),
      globalTeensy41RxMeteringRings(),
      globalTeensy41SpectrumRings()
      )
  {
  }
};
