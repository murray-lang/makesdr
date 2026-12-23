#ifndef FREERTOS_USB_HID_H_
#define FREERTOS_USB_HID_H_

#include <CrossPlatformTypes.h>
#include <ResultCode.h>
#include <usb/host/UsbHost.h>
#include <thread/Mutex.h>
#include <thread/WaitCondition.h>
#include <cstdint>

// Forward declaration of TinyUSB types
struct tuh_xfer_s;
typedef struct tuh_xfer_s tuh_xfer_t;

#define REPORT_BUFFER_SIZE 64

/**
 * TinyUSB-based USB HID Host for embedded platforms (STM32, etc.)
 *
 * Supports HID devices in host mode for standalone operation.
 * Requires TinyUSB host stack and USB OTG hardware support.
 * Inherits generic USB host functionality from UsbHost and adds HID-specific features.
 */
class UsbHidHost : public UsbHost
{
public:
  UsbHidHost(uint16_t vendorId, uint16_t productId);
  UsbHidHost(UsbHidHost&& rhs) noexcept;
  ~UsbHidHost() override = default;

  UsbHidHost& operator=(UsbHidHost&& rhs) noexcept;

  // Override base class methods
  ResultCode initialise() override;
  bool discover() override;
  ResultCode open() override;
  void close() override;
  void exit() override;

  // HID read/write, with hidapi's conventions so that callers work on Linux too.
  // Not to be called from the USB host thread (i.e. from TinyUSB callbacks).

  /**
   * Waits for a report to arrive (up to a timeout). If the device uses report IDs,
   * data[0] is the report ID; otherwise the report starts at data[0].
   */
  ResultCode read(unsigned char* data, size_t length, size_t* bytesRead);
  /**
   * Sends a report. data[0] is always the report ID and is counted in length; 0
   * means the device doesn't use them, and isn't sent. Discards any unread report,
   * so that the next read() returns the reply to this one.
   */
  ResultCode write(const unsigned char* data, size_t length, size_t* bytesWritten);

  // HID-specific callbacks for TinyUSB
  static void onHidMount(uint8_t dev_addr, uint8_t instance, uint8_t const* desc_report, uint16_t desc_len);
  static void onHidUmount(uint8_t dev_addr, uint8_t instance);
  static void onHidReportFailed(uint8_t dev_addr, uint8_t instance);
  static void onHidReport(uint8_t dev_addr, uint8_t instance, uint8_t const* report, uint16_t len);

protected:
  // HID-specific device tracking
  Mutex m_reportMutex;
  WaitCondition m_reportArrived;
  uint8_t m_instance;

  bool m_reportPending;
  // HID report buffers
  uint8_t m_reportBuffer[REPORT_BUFFER_SIZE];
  size_t m_lastReportSize;

  // Override virtual methods from UsbHost
  void handleMount(uint8_t dev_addr) override;
  void handleUmount(uint8_t dev_addr) override;

  // HID-specific helper methods
  void handleHidMount(uint8_t dev_addr, uint8_t instance);
  void handleHidUmount(uint8_t dev_addr, uint8_t instance);
  void handleReportFailed(uint8_t dev_addr, uint8_t instance);
  void requestReport(); // with m_reportMutex held
  void handleReport(uint8_t dev_addr, uint8_t instance, uint8_t const* report, uint16_t len);

private:
  // Helper to get the singleton as UsbHidHost
  static UsbHidHost* getHidInstance() {
    return static_cast<UsbHidHost*>(s_instance);
  }
};

#endif // FREERTOS_USB_HID_H_
