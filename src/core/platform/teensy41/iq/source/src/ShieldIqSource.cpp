#include "iq/source/ShieldIqSource.h"

#include <algorithm>

using teensy41::audio::AudioShield;

namespace
{
  constexpr uint32_t STACK_WORDS = 2048;
  constexpr uint32_t THREAD_PRIORITY = 6; // just below the USB thread, as UsbAudioIqSource
  constexpr sdrreal INT32_TO_REAL = 1.0f / 2147483648.0f;
}

ShieldIqSource* volatile ShieldIqSource::s_pActive = nullptr;

ShieldIqSource::ShieldIqSource()
  : m_shield(AudioShield::onSai(1))
  , m_sampleRate(DEFAULT_SAMPLE_RATE_HZ)
  , m_reverse(false)
  , m_thread(*this)
  , m_running(false)
  , m_overrunFrames(0)
  , m_packetFrames(0)
{
}

ShieldIqSource::~ShieldIqSource()
{
  ShieldIqSource::stop();
}

ResultCode
ShieldIqSource::configure(const Config::AdcIqSource::Fields& config)
{
  m_sampleRate = (config.sampleRate != 0) ? config.sampleRate : DEFAULT_SAMPLE_RATE_HZ;
  m_reverse = config.reverse;
  return m_shield.recordAt(m_sampleRate) ? ResultCode::OK : ResultCode::ERR_AUDIO_INPUT_DRIVER_START_FAILED;
}

ResultCode
ShieldIqSource::start(uint32_t maxPacketFrames)
{
  if (m_running) {
    return ResultCode::ERR_AUDIO_INPUT_DRIVER_ALREADY_STARTED;
  }
  m_packetFrames = std::min<uint32_t>(maxPacketFrames, m_packet.capacity());
  m_packet.resize(m_packetFrames);
  m_queue.clear();
  m_overrunFrames = 0;

  m_running = true;
  if (!m_thread.start(STACK_WORDS, THREAD_PRIORITY, "SHIELDIQ")) {
    m_running = false;
    return ResultCode::ERR_IQ_THREAD_START_FAILED;
  }
  s_pActive = this;
  if (!m_shield.startRecording(onRecord, this)) {
    stop();
    return ResultCode::ERR_AUDIO_INPUT_DRIVER_START_FAILED;
  }
  return ResultCode::OK;
}

void
ShieldIqSource::stop()
{
  if (!m_running) {
    return;
  }
  m_shield.stopRecording();
  m_running = false;
  m_wake.post();
  m_thread.join();
  s_pActive = nullptr;
}

void
ShieldIqSource::onRecord(void* pContext, const int32_t* pFrames, uint32_t frameCount)
{
  auto* pSelf = static_cast<ShieldIqSource*>(pContext);
  for (uint32_t i = 0; i < frameCount; ++i) {
    if (!pSelf->m_queue.push(Frame{ pFrames[2 * i], pFrames[2 * i + 1] })) {
      pSelf->m_overrunFrames += frameCount - i;
      break;
    }
  }
  if (pSelf->m_queue.size() >= pSelf->m_packetFrames) {
    BaseType_t switchTask = pdFALSE;
    pSelf->m_wake.postFromISR(&switchTask);
    portYIELD_FROM_ISR(switchTask);
  }
}

void
ShieldIqSource::run()
{
  while (m_running) {
    m_wake.wait();
    while (m_running && m_queue.size() >= m_packetFrames) {
      Frame frame{};
      for (uint32_t i = 0; i < m_packetFrames; ++i) {
        m_queue.pop(frame);
        const sdrreal left = static_cast<sdrreal>(frame.left) * INT32_TO_REAL;
        const sdrreal right = static_cast<sdrreal>(frame.right) * INT32_TO_REAL;
        m_packet[i] = m_reverse ? sdrcomplex(right, left) : sdrcomplex(left, right);
      }
      if (m_pIqSink != nullptr) {
        m_pIqSink->sinkIq(m_packet, m_packetFrames);
      }
    }
  }
}
