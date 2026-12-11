#pragma once

#include <transport/radio/IqCapableRadioTransportT.h>
#include <transport/qt/QtDispatchThread.h>
#include <transport/qt/QtRecipientT.h>

#include <transport/qt/QtMetaMessageRings.h>
#include <transport/qt/QtRxMeteringMessageRings.h>
#include <transport/qt/QtSpectrumMessageRings.h>
#include <transport/qt/QtUpdateMessageRings.h>

// The radio transport over the in-process Qt rings, for a radio whose
// settings travel on SettingsRingsT. Settings and field updates from the
// client are delivered on the transport's own QThread.
template<typename SettingsRingsT>
using QtIqCapableRadioTransportT = IqCapableRadioTransportT<
  QtRecipientT,
  QtDispatchThread,
  SettingsRingsT,
  QtUpdateMessageRings,
  QtMetaMessageRings,
  QtRxMeteringMessageRings,
  QtSpectrumMessageRings
>;
