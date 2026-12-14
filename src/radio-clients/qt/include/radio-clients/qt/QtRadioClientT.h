#pragma once

#include <QTimer>

#include <radio-clients/RadioClientT.h>
#include <transport/client/IqCapableClientTransportT.h>
#include <transport/qt/QtDispatcher.h>
#include <transport/qt/QtRecipientT.h>
#include <transport/qt/QtSettingsMessageRingsT.h>
#include <transport/qt/QtUpdateMessageRings.h>
#include <transport/qt/QtMetaMessageRings.h>
#include <transport/qt/QtRxMeteringMessageRings.h>
#include <transport/qt/QtSpectrumMessageRings.h>
#include <transport/qt/globalQtUpdateRings.h>
#include <transport/qt/globalQtMetaRings.h>
#include <transport/qt/globalQtRxMeteringRings.h>
#include <transport/qt/globalQtSpectrumRings.h>
#include <settings/model/radio/RadioSettingsViewT.h>

#include "QtRadioClient.h"

// The client transport over the in-process Qt rings, for settings type S.
template<typename SettingsT>
using QtClientTransportT = IqCapableClientTransportT<
  QtRecipientT,
  QtDispatcher,
  QtSettingsMessageRingsT<SettingsT>,
  QtUpdateMessageRings,
  QtMetaMessageRings,
  QtRxMeteringMessageRings,
  QtSpectrumMessageRings
>;

//*****************************************************************************
// A QtRadioClient for one settings type: a RadioClientT hosted on the GUI
// thread, whose event loop delivers incoming messages. The settings are
// presented to the UI as IRadioSettingsView.
//
// Construct, start() and destroy on the GUI thread.
//*****************************************************************************
template<typename SettingsT>
class QtRadioClientT final :
  public QtRadioClient,
  private RadioClientT<QtClientTransportT<SettingsT>>::ISettingsListener,
  private RadioClientT<QtClientTransportT<SettingsT>>::IRequestAllListener,
  private MessageSinkT<RxMeteringMessage>,
  private MessageSinkT<SpectrumMessage>
{
public:
  using Client = RadioClientT<QtClientTransportT<SettingsT>>;
  using RadioSettings = SettingsT;

  // The other rings are the process-wide ones every radio shares.
  explicit QtRadioClientT(QtSettingsMessageRingsT<SettingsT>& settingsRings, QObject* parent = nullptr)
    : QtRadioClient(parent)
    , m_client(
        settingsRings,
        globalQtUpdateRings(),
        globalQtMetaRings(),
        globalQtRxMeteringRings(),
        globalQtSpectrumRings()
      )
    , m_stateView(m_client.settings())
  {
    m_client.connectSettingsListener(this);
    m_client.connectRequestAllListener(this);
    m_client.connectRxMeteringSink(this);
    m_client.connectSpectrumSink(this);

    // The event loop dispatches, so only the requestAll() timeout needs polling.
    m_requestTimer.setInterval(TimeoutPollMs);
    QObject::connect(&m_requestTimer, &QTimer::timeout, this, [this]() { m_client.checkRequestTimeout(); });
  }

  ~QtRadioClientT() override { QtRadioClientT::stop(); }

  ResultCode configure(const Config::Radio::Fields& config) override { return m_client.configure(config); }

  ResultCode start() override { return m_client.start(); }

  void stop() override
  {
    m_requestTimer.stop();
    m_client.stop();
  }

  ResultCode requestAll() override
  {
    m_requestTimer.start();
    // A failure to send is reported through requestAllCompleted as well.
    return m_client.requestAll();
  }

  [[nodiscard]] const IRadioSettingsView* getSettings() const override
  {
    return m_haveSettings ? &m_stateView : nullptr;
  }
  [[nodiscard]] const BandCategoryList* getBands() const override { return &m_client.bands(); }
  [[nodiscard]] const ModeList* getModes() const override { return &m_client.modes(); }
  RadioSettingsUpdater* getUpdater() override { return m_client.getUpdater(); }

  // The typed client, for code that knows the settings type.
  Client& client() { return m_client; }

private:
  static constexpr int TimeoutPollMs = 100;

  void radioSettingsChanged(const SettingsT& /*state*/, const SettingsT& changes) override
  {
    m_haveSettings = true;
    // Lives only for the (direct) emission; m_stateView persists.
    const RadioSettingsViewT<SettingsT> changesView(changes, &m_stateView);
    emit radioSettingsReceived(&changesView);
  }

  void requestAllFinished(ResultCode rc) override
  {
    m_requestTimer.stop();
    emit requestAllCompleted(rc);
  }

  ResultCode applyMessage(RxMeteringMessage* message) override
  {
    emit rxMeteringReceived(message);
    return ResultCode::OK;
  }

  ResultCode applyMessage(SpectrumMessage* message) override
  {
    emit spectrumReceived(message);
    return ResultCode::OK;
  }

  // Declaration order matters: the view refers to the client's settings.
  Client m_client;
  RadioSettingsViewT<SettingsT> m_stateView;
  QTimer m_requestTimer;
  bool m_haveSettings = false;
};
