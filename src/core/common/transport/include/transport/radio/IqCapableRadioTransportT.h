#pragma once

#include <cstdint>

#include <ResultCode.h>

#include <transport/IDispatchThreadHost.h>
#include <transport/IRadioPublishers.h>
#include <transport/RecipientSideT.h>
#include <transport/MetaRadioSideRingsT.h>
#include <transport/RxMeteringRadioSideRingsT.h>
#include <transport/SettingsRadioSideRingsT.h>
#include <transport/SpectrumRadioSideRingsT.h>
#include <transport/UpdateRadioSideRingsT.h>

#ifndef RADIO_TRANSPORT_STACK_SIZE
#define RADIO_TRANSPORT_STACK_SIZE 2048
#endif

#ifndef RADIO_TRANSPORT_PRIORITY
#define RADIO_TRANSPORT_PRIORITY 6
#endif

//*****************************************************************************
// The radio's end of the rings shared with its client, independent of
// platform: the counterpart of IqCapableClientTransportT.
//
// Settings and field updates from the client are delivered to the connected
// sinks on a dispatch thread of the transport's own, between start() and
// stop(). Everything else only goes to the client, so needs no thread.
//
// The platform supplies a recipient template and a dispatch thread, which is
// also the dispatcher its recipients register with:
//
//   FreeRTOS: TaskRecipientT, TaskDispatchThread (a task waiting on its
//             task notifications)
//   Qt:       QtRecipientT, QtDispatchThread (a QThread whose event loop
//             delivers them)
//
// The rings' notifiers must suit the recipient: TaskNotifier or HsemNotifier
// for TaskRecipientT, QtNotifier for QtRecipientT.
//
// DispatchThreadT provides:
//   bool start(const DispatchThreadOptions&, IDispatchThreadHost&)
//   void stop()   // returns once the thread has stopped dispatching
// and RecipientT<Side> is constructible from (Side&, DispatchThreadT&).
//
// There are no IQ rings to the client (the UI takes spectrum messages), so
// getIqPublisher() returns nullptr.
//*****************************************************************************
template<
  template<typename> class RecipientT,
  typename DispatchThreadT,
  typename SettingsRingsT,
  typename UpdateRingsT,
  typename MetaRingsT,
  typename RxMeteringRingsT,
  typename SpectrumRingsT
>
class IqCapableRadioTransportT : public IRadioPublishers, private IDispatchThreadHost
{
public:
  using RadioSettings = typename SettingsRingsT::RadioSettings;

  IqCapableRadioTransportT(
    SettingsRingsT& settingsRings,
    UpdateRingsT& updateRings,
    MetaRingsT& metaRings,
    RxMeteringRingsT& rxMeteringRings,
    SpectrumRingsT& spectrumRings
    )
    : m_settingsTransport(settingsRings, m_dispatchThread)
    , m_updateTransport(updateRings, m_dispatchThread)
    , m_metaTransport(metaRings)
    , m_rxMeteringTransport(rxMeteringRings)
    , m_spectrumTransport(spectrumRings)
  {
  }

  ~IqCapableRadioTransportT() override
  {
    stop();
  }

  IqCapableRadioTransportT(const IqCapableRadioTransportT&) = delete;
  IqCapableRadioTransportT& operator=(const IqCapableRadioTransportT&) = delete;

  // Nothing to configure: the channels are fixed.
  ResultCode configure() { return ResultCode::OK; }

  // Starts the dispatch thread, which attaches the settings and update sides
  // (the only ones that receive) once it is running.
  ResultCode start()
  {
    const DispatchThreadOptions options{
      "RadioTransport", RADIO_TRANSPORT_STACK_SIZE, RADIO_TRANSPORT_PRIORITY
    };
    return m_dispatchThread.start(options, *this)
      ? ResultCode::OK
      : ResultCode::ERR_TRANSPORT_THREAD_START_FAILED;
  }

  // Returns once nothing more will be delivered to the sinks.
  void stop()
  {
    m_dispatchThread.stop();
  }

  void connectRadioSettingsSink(MessageSinkT<RadioSettings>* settingsSink)
  {
    m_settingsTransport.connectRadioSettingsSink(settingsSink);
  }

  void connectFieldUpdateSink(MessageSinkT<FieldUpdateMessage>* updateSink)
  {
    m_updateTransport.connectFieldUpdateSink(updateSink);
  }

  // Connect before start(). See IDispatchThreadHost::dispatchThreadPolled().
  void connectPoll(IDispatchThreadPoll* pPoll) { m_pPoll = pPoll; }

  // For handing work to the thread that delivers to the sinks (see FieldUpdateQueue).
  [[nodiscard]] const DispatchThreadT& dispatchThread() const { return m_dispatchThread; }

  RxMeteringPublisher* getRxMeteringPublisher() override { return m_rxMeteringTransport.getRxMeteringPublisher(); }
  IqPublisher* getIqPublisher() override { return nullptr; }
  SpectrumPublisher* getSpectrumPublisher() override { return m_spectrumTransport.getSpectrumPublisher(); }

  ResultCode send(CapabilitiesMessage* caps) { return m_metaTransport.send(caps); }
  ResultCode send(RadioSettings* settings)   { return m_settingsTransport.send(settings); }
  ResultCode send(ModeList* modes)           { return m_metaTransport.send(modes); }
  ResultCode send(BandCategoryList* bands)   { return m_metaTransport.send(bands); }

private:
  // On the dispatch thread
  void dispatchThreadStarted() override
  {
    m_settingsTransport.attachRecipient();
    m_updateTransport.attachRecipient();
  }

  void dispatchThreadStopping() override
  {
    m_settingsTransport.detachRecipient();
    m_updateTransport.detachRecipient();
  }

  // Declaration order matters: the dispatch thread is constructed before the
  // recipients that register with it, and destroyed after them.
  void dispatchThreadPolled() override
  {
    if (m_pPoll != nullptr) {
      m_pPoll->dispatchThreadPolled();
    }
  }

  DispatchThreadT m_dispatchThread;
  IDispatchThreadPoll* m_pPoll = nullptr;

  RecipientSideT<SettingsRadioSideRingsT<SettingsRingsT>, RecipientT> m_settingsTransport;
  RecipientSideT<UpdateRadioSideRingsT<UpdateRingsT>, RecipientT>     m_updateTransport;
  MetaRadioSideRingsT<MetaRingsT>                                     m_metaTransport;
  RxMeteringRadioSideRingsT<RxMeteringRingsT>                         m_rxMeteringTransport;
  SpectrumRadioSideRingsT<SpectrumRingsT>                             m_spectrumTransport;
};
