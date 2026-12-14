#pragma once

#include <radio-clients/RadioClientT.h>
#include <transport/client/IqCapableClientTransportT.h>
#include <transport/freertos/TaskDispatcher.h>
#include <transport/freertos/TaskRecipientT.h>
#include <transport/stm32h745i/globalStm32H745SingleIqRxRings.h>

using Transport = IqCapableClientTransportT<
    TaskRecipientT,
    TaskDispatcher,
    Stm32H745SingleIqRxSettingsRings,
    Stm32H745UpdateMessageRings,
    Stm32H745MetaMessageRings,
    Stm32H745RxMeteringMessageRings,
    Stm32H745SpectrumMessageRings
  >;

//*****************************************************************************
// The CM7's client of the single IQ RX radio on the CM4, over the rings shared
// between the cores. See RadioClientT.
//
// The hosting task (e.g. the LVGL task) calls start(), then waitAndDispatch()
// in its loop in place of its delay.
//*****************************************************************************
class RadioClient : public RadioClientT<Transport>
{
public:
  RadioClient()
    : RadioClientT(
      globalStm32H745SingleIqRxRings(),
      globalStm32H745UpdateRings(),
      globalStm32H745MetaRings(),
      globalStm32H745RxMeteringRings(),
      globalStm32H745SpectrumRings()
      )
  {
  }
};

using SettingsMirror = RadioClient::SettingsMirror;
using ISettingsListener = RadioClient::ISettingsListener;
