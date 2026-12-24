#pragma once
#include <ResultCode.h>
#include <config/struct/UsbControlSinksConfig.h>
#include <settings/control/SettingsControlSinkT.h>
#include "settings/control/usb/UsbControlSinkTypesT.h"
#include "settings/control/usb/UsbControlSinkFactoryT.h"

template <typename RadioSettingsT>
class UsbControlSinksT : public SettingsControlSinkT<RadioSettingsT>, public FieldUpdateSink
{
public:
  UsbControlSinksT() = default;
  ~UsbControlSinksT() override = default;

  UsbControlSinksT(UsbControlSinksT&&)  noexcept = default;
  UsbControlSinksT& operator=(UsbControlSinksT&&)  noexcept = default;

  // ControlBase overrides;
  ResultCode configure(const Config::UsbControlSinks::Fields& config) { return createDevices(config); }
  bool discover() override { return true; }
  ResultCode open() override
  {
    for (auto& device : m_devices) {
      ResultCode rc = visit([](auto&& dev) -> ResultCode
      {
        ResultCode devRc = dev.open();
        if (devRc == ResultCode::ERR_USB_NOT_MOUNTED) {
          return ResultCode::OK;
        }
        return devRc;
      }, device);
      if (rc != ResultCode::OK) {
        return rc;
      }
    }
    return ResultCode::OK;
  }

  void close() override
  {
    for (auto& device : m_devices) {
      visit([](auto&& dev)
      {
        dev.close();
      }, device);
    }
  }
  void exit() override {}

  ResultCode applySettings(RadioSettingsT& settings) override
  {
    for (auto& device : m_devices) {
      const ResultCode rc = visit([&settings] (auto&& dev) -> ResultCode
      {
        if (!dev.isPresent()) {
          return ResultCode::OK; // needsRefresh() says when it has been plugged in
        }
        return dev.applySettings(settings);
      }, device);
      if (rc != ResultCode::OK) {
        return rc;
      }
    }
    return ResultCode::OK;
  }
  ResultCode applyFieldUpdate(const FieldUpdate& settingDelta) override
  {
    for (auto& device : m_devices) {
      const ResultCode rc = visit([&settingDelta] (auto&& dev) -> ResultCode
      {
        return dev.applyFieldUpdate(settingDelta);
      }, device);
      if (rc != ResultCode::OK) {
        return rc;
      }
    }
    return ResultCode::OK;
  }

  /**
   * True once each time a device has been plugged in (including before starting): it then needs
   * all the settings. To be polled; a device must be there twice running, as its interfaces may
   * not all be ready at first.
   */
  bool needsRefresh()
  {
    bool refresh = false;
    for (size_t i = 0; i < m_devices.size() && i < MAX_USB_CONTROL_SINKS; ++i) {
      const bool present = visit([](auto&& dev) { return dev.isPresent(); }, m_devices[i]);
      m_presentPolls[i] = !present ? 0 : (m_presentPolls[i] < POLLS_TO_REFRESH + 1U) ? m_presentPolls[i] + 1U
                                                                                       : m_presentPolls[i];
      refresh = refresh || (m_presentPolls[i] == POLLS_TO_REFRESH);
    }
    return refresh;
  }

  ResultCode ptt(bool on) override
  {
    for (auto& device : m_devices)
    {
      visit([on](auto&& dev)-> void
      {
        dev.ptt(on);
      }, device) ;
    }
    return ResultCode::OK;
  }

protected:
  ResultCode createDevices(const Config::UsbControlSinks::Fields& config)
  {
    m_devices.clear();
    ResultCode rc = ResultCode::OK;
    for (const auto& deviceConfig : config.devices) {
      m_devices.emplace_back();
      rc = UsbControlSinkFactoryT<RadioSettingsT>::create(deviceConfig, m_devices.back());
      if (rc != ResultCode::OK) {
        m_devices.pop_back();
        return rc;
      }
    }
    return rc;
  }

  static constexpr uint32_t POLLS_TO_REFRESH = 3;

  UsbControlSinkTypesT<RadioSettingsT>::VariantVector m_devices;
  uint32_t m_presentPolls[MAX_USB_CONTROL_SINKS] = {};
};

