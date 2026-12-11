#pragma once

#include <cstdint>

#include <ResultCode.h>
#include <transport/RecipientSideT.h>
#include <transport/MetaClientSideRingsT.h>
#include <transport/RxMeteringClientSideRingsT.h>
#include <transport/SettingsClientSideRingsT.h>
#include <transport/SpectrumClientSideRingsT.h>
#include <transport/UpdateClientSideRingsT.h>
#include <settings/model/radio/RxMeteringMessage.h>

//*****************************************************************************
// The client's end of the rings shared with an IQ-capable radio, independent
// of platform.
//
// The platform supplies how incoming messages reach the sinks, as a recipient
// template and the dispatcher its recipients register with:
//
//   FreeRTOS: TaskRecipientT, TaskDispatcher (the hosting task waits on its
//             task notifications)
//   Qt:       QtRecipientT, QtDispatcher (the hosting thread's event loop
//             delivers them)
//
// The rings' notifiers must suit the recipient: TaskNotifier or HsemNotifier
// for TaskRecipientT, QtNotifier for QtRecipientT.
//
// The transport is hosted: the thread or task that consumes (e.g. the LVGL
// task, or the Qt GUI thread) calls attach() once before anything is
// requested, so no wake is missed, and detach() when done. All incoming
// messages are then delivered on that thread.
//
// A host with no event loop of its own (FreeRTOS, or a Qt thread not running
// one) calls waitAndDispatch() in its loop in place of its delay.
//
// DispatcherT provides:
//   void bindToCurrentThread()
//   bool waitAndDispatch(uint32_t timeoutMs)  // true if anything was waiting
//   static uint32_t nowMs()                   // monotonic, may wrap
// and RecipientT<Side> is constructible from (Side&, DispatcherT&).
//
// There are no IQ rings to the client (the UI takes spectrum messages).
//*****************************************************************************

template<
  template<typename> class RecipientT,
  typename DispatcherT,
  typename SettingsRingsT,
  typename UpdateRingsT,
  typename MetaRingsT,
  typename RxMeteringRingsT,
  typename SpectrumRingsT
>
class IqCapableClientTransportT
{
public:
  using Dispatcher = DispatcherT;
  using SettingsRings = SettingsRingsT;
  using RadioSettings = typename SettingsRingsT::RadioSettings;
  using SettingsTransport = RecipientSideT<SettingsClientSideRingsT<SettingsRingsT>, RecipientT>;
  using UpdateTransport = UpdateClientSideRingsT<UpdateRingsT>;

  IqCapableClientTransportT(
    SettingsRingsT& settingsRings,
    UpdateRingsT& updateRings,
    MetaRingsT& metaRings,
    RxMeteringRingsT& rxMeteringRings,
    SpectrumRingsT& spectrumRings
    )
    : m_settingsTransport(settingsRings, m_dispatcher)
    , m_updateTransport(updateRings)
    , m_metaTransport(metaRings, m_dispatcher)
    , m_rxMeteringTransport(rxMeteringRings, m_dispatcher)
    , m_spectrumTransport(spectrumRings, m_dispatcher)
  {
  }

  ~IqCapableClientTransportT() { detach(); }

  IqCapableClientTransportT(const IqCapableClientTransportT&) = delete;
  IqCapableClientTransportT& operator=(const IqCapableClientTransportT&) = delete;

  // Makes the calling thread the one that delivers incoming messages to the
  // sinks. Call before anything is requested, so no wake is missed.
  void attach()
  {
    if (m_attached) {
      return;
    }
    m_dispatcher.bindToCurrentThread();
    m_settingsTransport.attachRecipient();
    m_metaTransport.attachRecipient();
    m_rxMeteringTransport.attachRecipient();
    m_spectrumTransport.attachRecipient();
    m_attached = true;
  }

  void detach()
  {
    if (!m_attached) {
      return;
    }
    m_settingsTransport.detachRecipient();
    m_metaTransport.detachRecipient();
    m_rxMeteringTransport.detachRecipient();
    m_spectrumTransport.detachRecipient();
    m_attached = false;
  }

  // The hosting thread only. Blocks until messages are waiting or timeoutMs
  // has passed, then delivers them to the sinks. Returns true if anything was
  // waiting.
  bool waitAndDispatch(uint32_t timeoutMs) { return m_dispatcher.waitAndDispatch(timeoutMs); }

  static uint32_t nowMs() { return DispatcherT::nowMs(); }

  void connectRadioSettingsSink(MessageSinkT<RadioSettings>* settingsSink)
  {
    m_settingsTransport.connectRadioSettingsSink(settingsSink);
  }

  void connectRxMeteringSink(MessageSinkT<RxMeteringMessage>* meteringSink)
  {
    m_rxMeteringTransport.connectRxMeteringSink(meteringSink);
  }

  void connectCapabilitiesSink(MessageSinkT<CapabilitiesMessage>* caps)
  {
    m_metaTransport.connectCapabilitiesSink(caps);
  }

  void connectModesSink(MessageSinkT<ModeList>* sink)
  {
    m_metaTransport.connectModesSink(sink);
  }

  void connectBandsSink(MessageSinkT<BandCategoryList>* sink)
  {
    m_metaTransport.connectBandsSink(sink);
  }

  void connectSpectrumSink(MessageSinkT<SpectrumMessage>* sink)
  {
    m_spectrumTransport.connectSpectrumSink(sink);
  }

  ResultCode send(FieldUpdateMessage* update) { return m_updateTransport.send(update); }

  SettingsTransport& getSettingsTransport() { return m_settingsTransport; }
  UpdateTransport& getUpdateTransport() { return m_updateTransport; }

private:
  // Declaration order matters: the dispatcher is constructed before the
  // recipients that register with it, and destroyed after them.
  DispatcherT m_dispatcher;

  SettingsTransport                                                        m_settingsTransport;
  UpdateTransport                                                          m_updateTransport;
  RecipientSideT<MetaClientSideRingsT<MetaRingsT>, RecipientT>             m_metaTransport;
  RecipientSideT<RxMeteringClientSideRingsT<RxMeteringRingsT>, RecipientT> m_rxMeteringTransport;
  RecipientSideT<SpectrumClientSideRingsT<SpectrumRingsT>, RecipientT>     m_spectrumTransport;

  bool m_attached = false;   // the hosting thread only
};
