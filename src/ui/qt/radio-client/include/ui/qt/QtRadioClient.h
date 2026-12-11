#pragma once

#include <QObject>

#include <ResultCode.h>
#include <config/struct/RadioConfig.h>
#include <settings/model/meta/band/BandCategoryList.h>
#include <settings/model/meta/mode/ModeList.h>
#include <settings/model/radio/IRadioSettingsView.h>
#include <settings/model/radio/RadioSettingsUpdater.h>
#include <settings/model/radio/RxMeteringMessage.h>
#include <settings/model/radio/iq/SpectrumMessage.h>

//*****************************************************************************
// What the Qt UI sees of a radio client, whatever its settings type: the
// signals, and the accumulated state. Instantiate a QtRadioClientT for the
// settings type of the radio in use.
//
// All on the GUI thread: signals are emitted from the event loop, and the
// views passed with them are valid only during emission, so connect
// directly, not queued.
//*****************************************************************************
class QtRadioClient : public QObject
{
  Q_OBJECT
public:
  explicit QtRadioClient(QObject* parent = nullptr) : QObject(parent) {}
  ~QtRadioClient() override = default;

  virtual ResultCode configure(const Config::Radio::Fields& config) = 0;
  // Call on the GUI thread, before requestAll().
  virtual ResultCode start() = 0;
  virtual void stop() = 0;

  // Requests modes, bands then settings. Returns at once; requestAllCompleted
  // is emitted when the sequence ends.
  virtual ResultCode requestAll() = 0;

  // nullptr until settings have first been received.
  [[nodiscard]] virtual const IRadioSettingsView* getSettings() const = 0;
  [[nodiscard]] virtual const BandCategoryList* getBands() const = 0;
  [[nodiscard]] virtual const ModeList* getModes() const = 0;
  // nullptr for settings types without indirect updates.
  virtual RadioSettingsUpdater* getUpdater() = 0;

signals:
  void requestAllCompleted(ResultCode rc);
  // Views only what changed (see has_*), valid only during emission: connect directly, not queued.
  void radioSettingsReceived(const IRadioSettingsView* changes);
  void rxMeteringReceived(const RxMeteringMessage* rxMetering);
  void spectrumReceived(const SpectrumMessage* spectrum);
};
