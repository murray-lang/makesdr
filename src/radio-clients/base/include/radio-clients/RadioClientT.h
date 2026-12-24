#pragma once

#include <cstdint>
#include <utility>

#include <ResultCode.h>
#include <radios/base/RadioBase.h>
#include <settings/model/message/MessageSinkT.h>
#include <settings/model/meta/band/BandCategoryList.h>
#include <settings/model/meta/mode/ModeList.h>
#include <settings/model/radio/CapabilitiesMessage.h>
#include <settings/model/radio/IRadioSettingsUpdater.h>
#include <settings/model/radio/RadioCommander.h>
#include <settings/model/radio/RadioSettingsMirrorT.h>
#include <settings/model/radio/RadioSettingsUpdater.h>
#include <settings/model/radio/RxMeteringMessage.h>
#include <settings/model/radio/iq/SpectrumMessage.h>

//*****************************************************************************
// A client of a radio, independent of platform: the settings type and the
// platform are fixed by TransportT (e.g. an IqCapableClientTransportT).
//
// Single-threaded: the thread that calls start() hosts the transport, so
// incoming messages, the settings mirror and the listeners all run on it,
// with no locking. That thread must not block waiting for a reply, so
// requestAll() is a sequence advanced by the replies themselves. Its timeout
// is checked by waitAndDispatch(), or by checkRequestTimeout() for a host
// whose event loop does the dispatching (e.g. Qt).
//
// Spectrum and metering go straight to the sinks connected for them. Settings
// go through the mirror, whose listener receives the accumulated state and,
// separately, what changed.
//
// TransportT provides, beyond what RadioSettingsMirrorT needs:
//   attach(), detach(), bool waitAndDispatch(uint32_t ms), static uint32_t nowMs()
//   connectCapabilitiesSink/ModesSink/BandsSink/SpectrumSink/RxMeteringSink()
//*****************************************************************************
template<typename TransportT>
class RadioClientT :
  public RadioSettingsMirrorT<TransportT>::IListener,
  public IRadioSettingsUpdater,
  public RadioBase,
  public MessageSinkT<CapabilitiesMessage>,
  public MessageSinkT<BandCategoryList>,
  public MessageSinkT<ModeList>
{
public:
  using Transport = TransportT;
  using SettingsMirror = RadioSettingsMirrorT<TransportT>;
  using ISettingsListener = typename SettingsMirror::IListener;
  using RadioSettings = typename TransportT::RadioSettings;

  using MessageSinkT<CapabilitiesMessage>::applyMessage;
  using MessageSinkT<BandCategoryList>::applyMessage;
  using MessageSinkT<ModeList>::applyMessage;

  // Told when a requestAll() sequence ends, on the hosting thread.
  class IRequestAllListener
  {
  public:
    virtual void requestAllFinished(ResultCode rc) = 0;
  protected:
    ~IRequestAllListener() = default;
  };

  static constexpr uint32_t RequestTimeoutMs = 2000;

  // Arguments are passed to the transport's constructor (normally its rings).
  template<typename... TransportArgs>
  explicit RadioClientT(TransportArgs&&... transportArgs)
    : m_transport(std::forward<TransportArgs>(transportArgs)...)
    , m_settingsMirror(m_transport, this)
    , m_pUpdater(m_settingsMirror.updater())
  {
    // Settings go to m_settingsMirror; spectrum and metering to whatever the
    // application connects.
    m_transport.connectCapabilitiesSink(this);
    m_transport.connectBandsSink(this);
    m_transport.connectModesSink(this);

    m_requester.connectFieldUpdateSink(&m_transport.getUpdateTransport());
  }

  RadioClientT(const RadioClientT&) = delete;
  RadioClientT& operator=(const RadioClientT&) = delete;

  ~RadioClientT() { m_transport.detach(); }

  // Nothing to configure: the channels are fixed.
  ResultCode configure(const Config::Radio::Fields& /*config*/) override { return ResultCode::OK; }

  // Makes the calling thread the one that hosts the transport.
  ResultCode start() override
  {
    m_transport.attach();
    return ResultCode::OK;
  }

  void stop() override
  {
    m_awaiting = Awaiting::None;
    m_transport.detach();
  }

  // The hosting thread's wait, for a host without an event loop that
  // dispatches: delivers incoming messages and times out the requestAll()
  // sequence. Returns true if anything was waiting.
  bool waitAndDispatch(uint32_t timeoutMs)
  {
    const bool dispatched = m_transport.waitAndDispatch(timeoutMs);
    checkRequestTimeout();
    return dispatched;
  }

  // Fails the requestAll() sequence if the awaited reply is overdue.
  void checkRequestTimeout()
  {
    if (m_awaiting != Awaiting::None
        && static_cast<uint32_t>(TransportT::nowMs() - m_requestSentAtMs) >= RequestTimeoutMs) {
      failRequestAll(ResultCode::ERR_RADIO_REQUEST_TIMEOUT);
    }
  }

  // Starts requesting modes, bands then settings, each once the previous has
  // been answered. Returns at once; see requestAllStatus(), or connect an
  // IRequestAllListener.
  ResultCode requestAll()
  {
    m_requestAllStatus = ResultCode::OK;
    // Capabilities aren't requested yet: start with modes
    return request(Awaiting::Modes);
  }

  // ERR_RADIO_REQUEST_TIMEOUT (or a send error) if the sequence failed,
  // OK otherwise, including while it is still in progress.
  [[nodiscard]] ResultCode requestAllStatus() const { return m_requestAllStatus; }
  [[nodiscard]] bool requestAllDone() const { return m_awaiting == Awaiting::None; }

  // Connect before start().
  void connectSettingsListener(ISettingsListener* listener) { m_pSettingsListener = listener; }
  void connectRequestAllListener(IRequestAllListener* listener) { m_pRequestAllListener = listener; }
  // Transport sources take a single sink and this client must stay on them to
  // keep m_bands/m_modes and advance requestAll(), so these are forwarded to.
  void connectBandsSink(MessageSinkT<BandCategoryList>* sink) { m_pBandsSink = sink; }
  void connectModesSink(MessageSinkT<ModeList>* sink) { m_pModesSink = sink; }
  void connectSpectrumSink(MessageSinkT<SpectrumMessage>* sink) { m_transport.connectSpectrumSink(sink); }
  void connectRxMeteringSink(MessageSinkT<RxMeteringMessage>* sink) { m_transport.connectRxMeteringSink(sink); }

  [[nodiscard]] const RadioSettings& settings() const { return m_settingsMirror.settings(); }
  [[nodiscard]] const BandCategoryList& bands() const { return m_bands; }
  [[nodiscard]] const ModeList& modes() const { return m_modes; }
  // nullptr for settings types without indirect updates.
  RadioSettingsUpdater* getUpdater() { return m_pUpdater; }

  ResultCode requestSettings() { return m_settingsMirror.requestSettings(); }
  ResultCode requestCapabilities() { return m_requester.requestCapabilities(); }
  ResultCode requestCurrentSettings() { return m_requester.requestSettings(); }
  ResultCode requestModes() { return m_requester.requestModes(); }
  ResultCode requestBands() { return m_requester.requestBands(); }

  // FieldUpdateSink: straight to the radio.
  ResultCode applyFieldUpdate(const FieldUpdate& update) final
  {
    return m_transport.getUpdateTransport().applyFieldUpdate(update);
  }

  ResultCode applyMessage(CapabilitiesMessage* /*message*/) final
  {
    notifyReceived(Awaiting::Capabilities);
    return ResultCode::OK;
  }

  ResultCode applyMessage(BandCategoryList* message) final
  {
    if (message != nullptr) {
      m_bands = *message;
      if (m_pBandsSink != nullptr) {
        m_pBandsSink->applyMessage(message);
      }
    }
    notifyReceived(Awaiting::Bands);
    return ResultCode::OK;
  }

  ResultCode applyMessage(ModeList* message) final
  {
    if (message != nullptr) {
      m_modes = *message;
      if (m_pModesSink != nullptr) {
        m_pModesSink->applyMessage(message);
      }
    }
    notifyReceived(Awaiting::Modes);
    return ResultCode::OK;
  }

  // Called by the settings mirror, on the hosting thread.
  void radioSettingsChanged(const RadioSettings& state, const RadioSettings& changes) override
  {
    if (m_pSettingsListener != nullptr) {
      m_pSettingsListener->radioSettingsChanged(state, changes);
    }
    notifyReceived(Awaiting::Settings);
  }

  // IRadioSettingsUpdater overrides
  ResultCode ptt(bool on) override
  {
    return m_pUpdater != nullptr ? m_pUpdater->ptt(on) : ResultCode::ERR_UPDATER_NOT_SET;
  }
  ResultCode selectBand(const char* bandName, bool final) override
  {
    return m_pUpdater != nullptr ? m_pUpdater->selectBand(bandName, final) : ResultCode::ERR_UPDATER_NOT_SET;
  }
  ResultCode setMultiPipeline(SplitBandId bandId, bool isMulti, bool final) override
  {
    return m_pUpdater != nullptr ? m_pUpdater->setMultiPipeline(bandId, isMulti, final) : ResultCode::ERR_UPDATER_NOT_SET;
  }
  ResultCode closePipeline(SplitBandId bandId, PipelineId pipelineId, bool final) override
  {
    return m_pUpdater != nullptr ? m_pUpdater->closePipeline(bandId, pipelineId, final) : ResultCode::ERR_UPDATER_NOT_SET;
  }
  ResultCode setTxBand(SplitBandId bandId, bool final) override
  {
    return m_pUpdater != nullptr ? m_pUpdater->setTxBand(bandId, final) : ResultCode::ERR_UPDATER_NOT_SET;
  }
  ResultCode setTxPipeline(SplitBandId bandId, PipelineId pipelineId, bool final) override
  {
    return m_pUpdater != nullptr ? m_pUpdater->setTxPipeline(bandId, pipelineId, final) : ResultCode::ERR_UPDATER_NOT_SET;
  }
  ResultCode setFocusBand(SplitBandId bandId, bool final) override
  {
    return m_pUpdater != nullptr ? m_pUpdater->setFocusBand(bandId, final) : ResultCode::ERR_UPDATER_NOT_SET;
  }
  ResultCode setFocusPipeline(SplitBandId bandId, PipelineId pipelineId, bool final) override
  {
    return m_pUpdater != nullptr ? m_pUpdater->setFocusPipeline(bandId, pipelineId, final) : ResultCode::ERR_UPDATER_NOT_SET;
  }
  ResultCode mutePipeline(SplitBandId bandId, PipelineId pipelineId, bool mute, bool final) override
  {
    return m_pUpdater != nullptr ? m_pUpdater->mutePipeline(bandId, pipelineId, mute, final) : ResultCode::ERR_UPDATER_NOT_SET;
  }
  ResultCode split(bool final) override
  {
    return m_pUpdater != nullptr ? m_pUpdater->split(final) : ResultCode::ERR_UPDATER_NOT_SET;
  }
  ResultCode unsplit(SplitBandId closeBandId, bool final) override
  {
    return m_pUpdater != nullptr ? m_pUpdater->unsplit(closeBandId, final) : ResultCode::ERR_UPDATER_NOT_SET;
  }
  ResultCode setFocusMode(Mode::Type modeType, bool final) override
  {
    return m_pUpdater != nullptr ? m_pUpdater->setFocusMode(modeType, final) : ResultCode::ERR_UPDATER_NOT_SET;
  }
  ResultCode setFocusAgc(AgcSpeed agcSpeed, bool final) override
  {
    return m_pUpdater != nullptr ? m_pUpdater->setFocusAgc(agcSpeed, final) : ResultCode::ERR_UPDATER_NOT_SET;
  }
  ResultCode setCentreFrequency(int64_t frequency, bool final) override
  {
    return m_pUpdater != nullptr ? m_pUpdater->setCentreFrequency(frequency, final) : ResultCode::ERR_UPDATER_NOT_SET;
  }
  ResultCode stepCentreFrequency(int32_t steps, bool final) override
  {
    return m_pUpdater != nullptr ? m_pUpdater->stepCentreFrequency(steps, final) : ResultCode::ERR_UPDATER_NOT_SET;
  }
  ResultCode setFocusPipelineFrequency(int64_t frequency, bool final) override
  {
    return m_pUpdater != nullptr ? m_pUpdater->setFocusPipelineFrequency(frequency, final) : ResultCode::ERR_UPDATER_NOT_SET;
  }
  ResultCode stepFocusPipelineFrequency(int32_t steps, bool final) override
  {
    return m_pUpdater != nullptr ? m_pUpdater->stepFocusPipelineFrequency(steps, final) : ResultCode::ERR_UPDATER_NOT_SET;
  }
  ResultCode setRxVolume(float volume, bool final) override
  {
    return m_pUpdater != nullptr ? m_pUpdater->setRxVolume(volume, final) : ResultCode::ERR_UPDATER_NOT_SET;
  }
  ResultCode muteRxVolume(bool mute, bool final) override
  {
    return m_pUpdater != nullptr ? m_pUpdater->muteRxVolume(mute, final) : ResultCode::ERR_UPDATER_NOT_SET;
  }

private:
  enum class Awaiting : uint8_t { None, Capabilities, Modes, Bands, Settings };

  // Sends the request for 'what' and starts its timeout.
  ResultCode request(Awaiting what)
  {
    // Set before sending, so that a send failure reports what was awaited.
    // The reply can't arrive before this returns: it is dispatched on this thread.
    m_awaiting = what;
    m_requestSentAtMs = TransportT::nowMs();

    ResultCode rc = ResultCode::OK;
    switch (what) {
      case Awaiting::Capabilities: rc = requestCapabilities(); break;
      case Awaiting::Modes:        rc = requestModes(); break;
      case Awaiting::Bands:        rc = requestBands(); break;
      // The reply goes to m_settingsMirror, which calls radioSettingsChanged() and so notifyReceived(Settings)
      case Awaiting::Settings:     rc = requestSettings(); break;
      case Awaiting::None:         break;
    }
    if (rc != ResultCode::OK) {
      failRequestAll(rc);
    }
    return rc;
  }

  void failRequestAll(ResultCode rc)
  {
    m_awaiting = Awaiting::None;
    m_requestAllStatus = rc;
    if (m_pRequestAllListener != nullptr) {
      m_pRequestAllListener->requestAllFinished(rc);
    }
  }

  // Called from applyMessage()/radioSettingsChanged() on the hosting thread.
  // Unsolicited messages (e.g. settings pushed by the radio) don't advance
  // the sequence.
  void notifyReceived(Awaiting what)
  {
    if (what != m_awaiting) {
      return;
    }
    switch (what) {
      case Awaiting::Modes:    request(Awaiting::Bands); break;
      case Awaiting::Bands:    request(Awaiting::Settings); break;
      default:
        m_awaiting = Awaiting::None;
        if (m_pRequestAllListener != nullptr) {
          m_pRequestAllListener->requestAllFinished(m_requestAllStatus);
        }
        break;
    }
  }

  TransportT m_transport;
  SettingsMirror m_settingsMirror;
  RadioSettingsUpdater* m_pUpdater;
  BandCategoryList m_bands;
  ModeList m_modes;
  RadioCommander m_requester;

  ISettingsListener* m_pSettingsListener{nullptr};
  IRequestAllListener* m_pRequestAllListener{nullptr};
  MessageSinkT<BandCategoryList>* m_pBandsSink{nullptr};
  MessageSinkT<ModeList>* m_pModesSink{nullptr};

  // The hosting thread only
  Awaiting   m_awaiting{Awaiting::None};
  uint32_t   m_requestSentAtMs{0};
  ResultCode m_requestAllStatus{ResultCode::OK};
};
