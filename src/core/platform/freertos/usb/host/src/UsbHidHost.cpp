#include "usb/host/UsbHidHost.h"

#include <cstring>

#include <FreeRTOS.h>
#include <task.h>
#include <tinyusb/host/tusb_config.h>
#include <tinyusb/host/tusb.h>
#include <tinyusb/host/usbh.h>
#include <tinyusb/host/hid_host.h>

// How long read() waits for a report, and write() for the previous one to be sent
static constexpr uint32_t HID_TIMEOUT_MS = 500;

UsbHidHost::UsbHidHost(uint16_t vendorId, uint16_t productId)
  : UsbHost(vendorId, productId)
    , m_instance(0)
    , m_reportPending(false)
    , m_reportBuffer{}
    , m_lastReportSize(0)
{
  // Base class UsbHost sets s_instance
}

UsbHidHost::UsbHidHost(UsbHidHost&& rhs) noexcept
  : UsbHost(std::move(rhs))
    , m_instance(rhs.m_instance)
    , m_reportPending(rhs.m_reportPending)
    , m_reportBuffer{}
    , m_lastReportSize(0)
{
}

UsbHidHost& UsbHidHost::operator=(UsbHidHost&& rhs) noexcept
{
  if (this != &rhs) {
    UsbHost::operator=(std::move(rhs));
    m_instance = rhs.m_instance;
    m_reportPending = rhs.m_reportPending;
    m_lastReportSize = 0;
  }
  return *this;
}

ResultCode UsbHidHost::initialise()
{
  // Call base class initialization
  return UsbHost::initialise();
}

bool UsbHidHost::discover()
{
  // Call base class discovery
  return UsbHost::discover();
}

ResultCode UsbHidHost::open()
{
  // Call base class open
  return UsbHost::open();
}

void UsbHidHost::close()
{
  // Call base class close
  UsbHost::close();
}

void UsbHidHost::exit()
{
  // Call base class exit
  UsbHost::exit();
}

/** Asks the device for its next report, unless already waiting for one. */
void UsbHidHost::requestReport()
{
  if (!m_reportPending && tuh_hid_receive_ready(m_devAddr, m_instance)) {
    m_reportPending = tuh_hid_receive_report(m_devAddr, m_instance);
  }
}

ResultCode UsbHidHost::read(unsigned char* data, size_t length, size_t* bytesRead)
{
  if (!m_mounted) {
    return ResultCode::ERR_USB_NOT_MOUNTED;
  }
  if (data == nullptr || bytesRead == nullptr) {
    return ResultCode::ERR_USB_HOST_INVALID_PARAMETER;
  }
  *bytesRead = 0;

  LockGuard lockGuard(m_reportMutex);
  const TickType_t start = xTaskGetTickCount();
  while (m_lastReportSize == 0) {
    if (!m_mounted) {
      return ResultCode::ERR_USB_NOT_MOUNTED;
    }
    const TickType_t elapsed = xTaskGetTickCount() - start;
    if (elapsed >= pdMS_TO_TICKS(HID_TIMEOUT_MS)) {
      return ResultCode::ERR_USB_HOST_IO;
    }
    requestReport();
    m_reportArrived.waitFor(&m_reportMutex, HID_TIMEOUT_MS - pdTICKS_TO_MS(elapsed));
  }

  const size_t copySize = (length < m_lastReportSize) ? length : m_lastReportSize;
  memcpy(data, m_reportBuffer, copySize);
  *bytesRead = copySize;
  m_lastReportSize = 0; // Mark as consumed
  requestReport();
  return ResultCode::OK;
}

ResultCode UsbHidHost::write(const unsigned char* data, size_t length, size_t* bytesWritten)
{
  if (!m_mounted) {
    return ResultCode::ERR_USB_NOT_MOUNTED;
  }
  if (data == nullptr || bytesWritten == nullptr || length == 0) {
    return ResultCode::ERR_USB_HOST_INVALID_PARAMETER;
  }
  *bytesWritten = 0;

  // The previous report may still be on its way out
  const TickType_t start = xTaskGetTickCount();
  while (!tuh_hid_send_ready(m_devAddr, m_instance)) {
    if (!m_mounted) {
      return ResultCode::ERR_USB_NOT_MOUNTED;
    }
    if (xTaskGetTickCount() - start >= pdMS_TO_TICKS(HID_TIMEOUT_MS)) {
      return ResultCode::ERR_USB_BUSY;
    }
    vTaskDelay(1);
  }

  {
    LockGuard lockGuard(m_reportMutex);
    m_lastReportSize = 0;
    requestReport();
  }

  // TinyUSB sends the report ID only if it isn't 0
  if (!tuh_hid_send_report(m_devAddr, m_instance, data[0], data + 1, static_cast<uint16_t>(length - 1))) {
    return ResultCode::ERR_USB_WRITE;
  }
  *bytesWritten = length;
  return ResultCode::OK;
}

// Override base class virtual methods
void UsbHidHost::handleMount(uint8_t dev_addr)
{
  // Base class sets m_devAddr and m_mounted
  UsbHost::handleMount(dev_addr);
}

void UsbHidHost::handleUmount(uint8_t dev_addr)
{
  if (m_devAddr == dev_addr) {
    m_reportMutex.lock();
    m_reportPending = false;
    m_lastReportSize = 0;
    // Base class clears m_mounted
    UsbHost::handleUmount(dev_addr);
    m_reportArrived.wakeAll(); // read() then finds the device gone
    m_reportMutex.unlock();
  }
}

// HID-specific mount handler
void UsbHidHost::handleHidMount(uint8_t dev_addr, uint8_t instance)
{
  m_instance = instance;
  m_reportMutex.lock();
  m_reportPending = false;
  m_lastReportSize = 0;
  m_reportMutex.unlock();

  // Call base mount
  handleMount(dev_addr);

  // Start receiving reports
  LockGuard lockGuard(m_reportMutex);
  requestReport();
}

// HID-specific unmount handler
void UsbHidHost::handleHidUmount(uint8_t dev_addr, uint8_t instance)
{
  if (m_devAddr == dev_addr && m_instance == instance) {
    handleUmount(dev_addr);
  }
}

void UsbHidHost::handleReport(uint8_t dev_addr, uint8_t instance, uint8_t const* report, uint16_t len)
{
  if (m_devAddr == dev_addr && m_instance == instance) {
    LockGuard lockGuard(m_reportMutex);
    // Store report for next read() call
    if (len <= REPORT_BUFFER_SIZE) {
      memcpy(m_reportBuffer, report, len);
      m_lastReportSize = len;
    }
    m_reportPending = false;

    // Continue receiving
    requestReport();
    m_reportArrived.wakeAll();
  }
}

/** The request for a report failed. The next read() or write() asks again. */
void UsbHidHost::handleReportFailed(uint8_t dev_addr, uint8_t instance)
{
  if (m_devAddr == dev_addr && m_instance == instance) {
    LockGuard lockGuard(m_reportMutex);
    m_reportPending = false;
    m_reportArrived.wakeAll();
  }
}

//--------------------------------------------------------------------+
// TinyUSB Callbacks (C linkage required)
//--------------------------------------------------------------------+

void UsbHidHost::onHidMount(uint8_t dev_addr, uint8_t instance, uint8_t const* desc_report, uint16_t desc_len)
{
  // Get device descriptor to check VID/PID
  uint16_t vid, pid;
  tuh_vid_pid_get(dev_addr, &vid, &pid);

  UsbHidHost* hidInstance = getHidInstance();
  if (hidInstance && hidInstance->matchesDevice(vid, pid)) {
    hidInstance->handleHidMount(dev_addr, instance);
  }
}

void UsbHidHost::onHidUmount(uint8_t dev_addr, uint8_t instance)
{
  UsbHidHost* hidInstance = getHidInstance();
  if (hidInstance) {
    hidInstance->handleHidUmount(dev_addr, instance);
  }
}

void UsbHidHost::onHidReport(uint8_t dev_addr, uint8_t instance, uint8_t const* report, uint16_t len)
{
  UsbHidHost* hidInstance = getHidInstance();
  if (hidInstance) {
    hidInstance->handleReport(dev_addr, instance, report, len);
  }
}

void UsbHidHost::onHidReportFailed(uint8_t dev_addr, uint8_t instance)
{
  UsbHidHost* hidInstance = getHidInstance();
  if (hidInstance) {
    hidInstance->handleReportFailed(dev_addr, instance);
  }
}

//--------------------------------------------------------------------+
// TinyUSB Host HID Callbacks (extern "C" required by TinyUSB)
//--------------------------------------------------------------------+

extern "C" {
void tuh_hid_mount_cb(uint8_t dev_addr, uint8_t instance, uint8_t const* desc_report, uint16_t desc_len)
{
  UsbHidHost::onHidMount(dev_addr, instance, desc_report, desc_len);
}

void tuh_hid_umount_cb(uint8_t dev_addr, uint8_t instance)
{
  UsbHidHost::onHidUmount(dev_addr, instance);
}

void tuh_hid_report_received_cb(uint8_t dev_addr, uint8_t instance, uint8_t const* report, uint16_t len)
{
  UsbHidHost::onHidReport(dev_addr, instance, report, len);
}

void tuh_hid_report_failed_cb(uint8_t dev_addr, uint8_t instance, xfer_result_t)
{
  UsbHidHost::onHidReportFailed(dev_addr, instance);
}
} // extern "C"

