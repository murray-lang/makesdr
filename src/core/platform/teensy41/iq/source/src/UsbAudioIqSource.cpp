#include "iq/source/UsbAudioIqSource.h"

#include <usb/host/UsbHost.h>

#include <tinyusb/host/tusb.h>
#include <tinyusb/host/usbh.h>
#include <class/audio/audio_host.h>

#include <algorithm>

namespace
{
  constexpr uint32_t STACK_WORDS = 2048;
  constexpr uint32_t THREAD_PRIORITY = 6;      // just below the USB thread, as on the STM32
  constexpr uint32_t BYTES_PER_FRAME = 4;      // 16-bit stereo
  constexpr uint32_t PACKETS_PER_SECOND = 1000;
  constexpr uint32_t RETRY_MS = 500;
  constexpr sdrreal INT16_TO_REAL = 1.0f / 32768.0f;
}

UsbAudioIqSource* volatile UsbAudioIqSource::s_pActive = nullptr;
std::atomic<uint32_t> UsbAudioIqSource::s_device{ NO_DEVICE };

UsbAudioIqSource::UsbAudioIqSource()
  : m_sampleRate(DEFAULT_SAMPLE_RATE_HZ)
  , m_reverse(false)
  , m_thread(*this)
  , m_running(false)
  , m_device(0)
  , m_stream(0)
  , m_starting(false)
  , m_streaming(false)
  , m_lostPackets(0)
  , m_filledPackets(0)
  , m_receivedFrames(0)
  , m_consumedFrames(0)
  , m_packetFrames(0)
  , m_filled(0)
  , m_raw{}
{
}

UsbAudioIqSource::~UsbAudioIqSource()
{
  UsbAudioIqSource::stop();
}

ResultCode
UsbAudioIqSource::configure(const Config::AudioSignalIqSource::Fields& config)
{
  m_sampleRate = (config.audioInput.sampleRate != 0) ? config.audioInput.sampleRate : DEFAULT_SAMPLE_RATE_HZ;
  m_reverse = config.reverse;
  return ResultCode::OK;
}

ResultCode
UsbAudioIqSource::start(uint32_t maxPacketFrames)
{
  static_assert(READ_FRAMES * BYTES_PER_FRAME >= CFG_TUH_AUDIO_STREAM_BUFSIZE, "See READ_FRAMES");
  if (m_running || s_pActive != nullptr) {
    return ResultCode::ERR_AUDIO_INPUT_DRIVER_ALREADY_STARTED;
  }
  const ResultCode rc = UsbHost::startThread();
  if (rc != ResultCode::OK) return rc;

  m_packetFrames = std::min<uint32_t>(maxPacketFrames, m_packet.capacity());
  m_packet.resize(m_packetFrames);
  m_starting = false;
  m_streaming = false;
  m_lostPackets = 0;

  m_running = true;
  s_pActive = this;
  if (!m_thread.start(STACK_WORDS, THREAD_PRIORITY, "USBIQ")) {
    s_pActive = nullptr;
    m_running = false;
    return ResultCode::ERR_IQ_THREAD_START_FAILED;
  }
  return ResultCode::OK;
}

void
UsbAudioIqSource::stop()
{
  if (!m_running) {
    return;
  }
  m_running = false;
  m_wake.post();
  m_thread.join();
  if (m_streaming) {
    tuh_audio_stop(m_device, m_stream);
  }
  s_pActive = nullptr;
}

uint32_t
UsbAudioIqSource::overrunFrames() const
{
  if (!m_streaming) {
    return 0;
  }
  taskENTER_CRITICAL();
  const uint32_t unread = m_receivedFrames - m_consumedFrames;
  const uint32_t available = tuh_audio_read_available(m_device, m_stream);
  taskEXIT_CRITICAL();
  // The FIFO is filled just before its packet is counted, so can briefly be ahead
  return (static_cast<int32_t>(unread - available) > 0) ? unread - available : 0;
}

void
UsbAudioIqSource::run()
{
  TickType_t lastAttempt = xTaskGetTickCount() - pdMS_TO_TICKS(RETRY_MS);
  while (m_running) {
    m_wake.waitFor(RETRY_MS); // posted for each packet and event
    if (!m_running) {
      break;
    }
    if (m_streaming) {
      readStream();
    }
    else if (s_device != NO_DEVICE && !m_starting && xTaskGetTickCount() - lastAttempt >= pdMS_TO_TICKS(RETRY_MS)) {
      lastAttempt = xTaskGetTickCount();
      startStream();
    }
  }
}

/** Starts the first 16-bit stereo capture stream at our sample rate, if there is one. */
void
UsbAudioIqSource::startStream()
{
  const uint32_t deviceOrNone = s_device;
  if (deviceOrNone == NO_DEVICE) {
    return;
  }
  const auto device = static_cast<uint8_t>(deviceOrNone);
  for (uint8_t stream = 0; stream < tuh_audio_stream_count(device); ++stream) {
    if (!tuh_audio_stream_exists(device, stream)
        || tuh_audio_stream_direction(device, stream) != TUH_AUDIO_STREAM_CAPTURE) {
      continue;
    }
    for (uint8_t i = 0; i < tuh_audio_config_count(device, stream); ++i) {
      tuh_audio_stream_config_t config = {};
      if (!tuh_audio_config_get(device, stream, i, &config) || config.channels != 2
          || config.format != TUH_AUDIO_FORMAT_S16_LE || config.sample_rate != m_sampleRate) {
        continue;
      }
      m_device = device;
      m_stream = stream;
      m_filled = 0;
      m_filledPackets = m_lostPackets;
      m_receivedFrames = 0;
      m_consumedFrames = 0;
      m_starting = true; // before starting: onStarted() may come at once
      if (!tuh_audio_configure(device, stream, i) || !tuh_audio_start(device, stream)) {
        m_starting = false; // run() tries again later
      }
      return;
    }
  }
}

void
UsbAudioIqSource::readStream()
{
  // Silence for lost packets keeps the audio output fed at the right rate. It may be
  // a few packets out of place, which doesn't matter: there is a glitch either way.
  while (m_filledPackets != m_lostPackets) {
    ++m_filledPackets;
    for (uint32_t i = 0; i < m_sampleRate / PACKETS_PER_SECOND; ++i) {
      append(sdrcomplex(0.0f, 0.0f));
    }
  }
  const uint32_t iIndex = m_reverse ? 1 : 0;
  uint32_t count;
  while (m_running && (count = tuh_audio_read(m_device, m_stream, m_raw, READ_FRAMES)) > 0) {
    m_consumedFrames += count;
    for (uint32_t i = 0; i < count; ++i) {
      append(sdrcomplex(static_cast<sdrreal>(m_raw[2 * i + iIndex]) * INT16_TO_REAL,
                        static_cast<sdrreal>(m_raw[2 * i + 1 - iIndex]) * INT16_TO_REAL));
    }
  }
}

void
UsbAudioIqSource::append(sdrcomplex sample)
{
  m_packet[m_filled++] = sample;
  if (m_filled == m_packetFrames) {
    m_filled = 0;
    if (m_pIqSink != nullptr) {
      m_pIqSink->sinkIq(m_packet, m_packetFrames);
    }
  }
}

// ---- USB thread ----

void
UsbAudioIqSource::onMount(uint8_t device)
{
  s_device = device;
  if (UsbAudioIqSource* pSelf = s_pActive) {
    pSelf->m_wake.post();
  }
}

void
UsbAudioIqSource::onUnmount(uint8_t device)
{
  if (s_device != device) {
    return;
  }
  s_device = NO_DEVICE;
  if (UsbAudioIqSource* pSelf = s_pActive) {
    pSelf->m_streaming = false;
    pSelf->m_starting = false;
  }
}

void
UsbAudioIqSource::onStarted(bool success)
{
  if (UsbAudioIqSource* pSelf = s_pActive) {
    pSelf->m_streaming = success;
    pSelf->m_starting = false;
  }
}

void
UsbAudioIqSource::onStopped()
{
  if (UsbAudioIqSource* pSelf = s_pActive) {
    pSelf->m_streaming = false; // run() starts it again unless the source is stopping
  }
}

void
UsbAudioIqSource::onPacket(uint32_t frames)
{
  UsbAudioIqSource* pSelf = s_pActive;
  if (pSelf == nullptr) {
    return;
  }
  if (frames == 0) {
    ++pSelf->m_lostPackets;
  }
  else {
    pSelf->m_receivedFrames += frames;
  }
  pSelf->m_wake.post();
}

extern "C" {

void
tuh_audio_mount_cb(uint8_t device)
{
  UsbAudioIqSource::onMount(device);
}

void
tuh_audio_umount_cb(uint8_t device)
{
  UsbAudioIqSource::onUnmount(device);
}

void
tuh_audio_event_cb(uint8_t, uint8_t, tuh_audio_event_t event, tusb_xfer_result_t result)
{
  switch (event) {
    case TUH_AUDIO_EVENT_START_COMPLETE:
      UsbAudioIqSource::onStarted(result == XFER_RESULT_SUCCESS);
      break;
    case TUH_AUDIO_EVENT_STOP_COMPLETE:
    case TUH_AUDIO_EVENT_XFER_FAILED: // TinyUSB gave up after repeated failures
      UsbAudioIqSource::onStopped();
      break;
  }
}

/** Every USB frame (1 ms) while streaming; byteCount is 0 if the packet was lost. */
void
tuh_audio_capture_cb(uint8_t, uint8_t, uint16_t byteCount)
{
  UsbAudioIqSource::onPacket(byteCount / BYTES_PER_FRAME);
}

} // extern "C"
