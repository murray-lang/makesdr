#include "teensy41/audio/AudioShield.h"

#include <cstring>

namespace teensy41::audio {

namespace {

constexpr uint32_t HALF_FRAMES = 256;       // 2.7 ms at 96 kHz, 10.7 ms at 24 kHz
constexpr uint32_t RX_DMA_CHANNEL = 0;
constexpr uint32_t TX_DMA_CHANNEL = 1;
constexpr uint32_t DMA_CHANNELS_PER_SAI = 2;
constexpr uint8_t DMA_IRQ_PRIORITY = 3;     // may call FreeRTOS
constexpr uint8_t HEADPHONE_0_DB = 0x18;

// DTCM is scarce, so the buffers are shared: only one shield can be running
AT_NONCACHEABLE_SECTION_ALIGN(int32_t s_playBuffer[2 * HALF_FRAMES * 2], 32);
AT_NONCACHEABLE_SECTION_ALIGN(int32_t s_recordBuffer[2 * HALF_FRAMES * 2], 32);
AudioShield* s_pRunning = nullptr;

/** The codec's internal rate is 96 kHz, or 48 kHz divided down; its MCLK is 256 x that. */
uint32_t
mclkFor(uint32_t sampleRate)
{
  return 256U * ((sampleRate > 48000U) ? 96000U : 48000U);
}

} // namespace

AudioShield::AudioShield(uint32_t sai)
  : m_saiNumber(sai)
  , m_codec((sai == 1) ? Sgtl5000::ADDRESS_DEFAULT : Sgtl5000::ADDRESS_ALTERNATE)
{
}

AudioShield&
AudioShield::onSai(uint32_t sai)
{
  static AudioShield s_onSai1(1);
  static AudioShield s_onSai2(2);
  return (sai == 1) ? s_onSai1 : s_onSai2;
}

bool
AudioShield::recordAt(uint32_t sampleRate)
{
  if (m_sai || (sampleRate != 96000 && sampleRate != 48000 && sampleRate != 24000)) {
    return false;
  }
  m_sampleRate = sampleRate;
  m_records = true;
  return true;
}

bool
AudioShield::startPlaying(Player player, void* pContext)
{
  m_player = player;
  m_playing.pContext = pContext;
  m_playing.active = true;
  if (!start()) {
    stopPlaying();
    return false;
  }
  return true;
}

bool
AudioShield::startRecording(Recorder recorder, void* pContext)
{
  if (!m_records) {
    return false;
  }
  m_recorder = recorder;
  m_recording.pContext = pContext;
  m_recording.active = true;
  if (!start()) {
    stopRecording();
    return false;
  }
  return true;
}

void
AudioShield::stopPlaying()
{
  m_playing.active = false;
  stopIfUnused();
}

void
AudioShield::stopRecording()
{
  m_recording.active = false;
  stopIfUnused();
}

bool
AudioShield::start()
{
  if (m_sai) {
    return true;
  }
  if (s_pRunning != nullptr) {
    return false; // the other shield
  }
  s_pRunning = this;
  const uint32_t mclkHz = mclkFor(m_sampleRate);
  const uint32_t firstChannel = (m_saiNumber - 1U) * DMA_CHANNELS_PER_SAI;
  m_sai.emplace(SaiDuplex::Config{
    .sai = (m_saiNumber == 1) ? SAI1 : SAI2,
    .sampleRate = m_sampleRate,
    .mclkHz = mclkHz,
    .rxIsClockMaster = (m_saiNumber == 1), // whose clocks are on the pins
    .rxDmaChannel = firstChannel + RX_DMA_CHANNEL,
    .txDmaChannel = firstChannel + TX_DMA_CHANNEL,
    .pRxBuffer = m_records ? s_recordBuffer : nullptr,
    .pTxBuffer = s_playBuffer,
    .halfFrames = HALF_FRAMES,
    .dmaIrqPriority = DMA_IRQ_PRIORITY,
  });
  m_sai->setTxCallback(onPlay, this);
  m_sai->setRxCallback(onRecord, this);

  // The codec only answers on I2C while it is getting MCLK, so the SAI goes first.
  const bool ok = m_sai->start()
    && m_codec.probe() == kStatus_Success
    && m_codec.enable(m_sampleRate, mclkHz) == kStatus_Success
    && m_codec.setLineInLevel(m_lineInLevel, m_lineInLevel) == kStatus_Success
    && m_codec.muteLineOut(m_records) == kStatus_Success
    && m_codec.setHeadphoneAttenuation(HEADPHONE_0_DB, HEADPHONE_0_DB) == kStatus_Success
    && m_codec.muteHeadphone(false) == kStatus_Success;
  if (!ok) {
    m_sai->stop();
    m_sai.reset();
    s_pRunning = nullptr;
  }
  return ok;
}

void
AudioShield::stopIfUnused()
{
  if (m_sai && !m_playing.active && !m_recording.active) {
    m_sai->stop();
    m_sai.reset();
    s_pRunning = nullptr;
  }
}

bool
AudioShield::setLineInLevel(uint8_t level)
{
  m_lineInLevel = (level > 15) ? 15 : level;
  return !m_sai || m_codec.setLineInLevel(m_lineInLevel, m_lineInLevel) == kStatus_Success;
}

void
AudioShield::onPlay(void* pContext, int32_t* pFrames, uint32_t frameCount)
{
  auto* pSelf = static_cast<AudioShield*>(pContext);
  if (pSelf->m_playing.active) {
    pSelf->m_player(pSelf->m_playing.pContext, pFrames, frameCount);
  }
  else {
    std::memset(pFrames, 0, frameCount * 2 * sizeof(int32_t));
  }
}

void
AudioShield::onRecord(void* pContext, const int32_t* pFrames, uint32_t frameCount)
{
  auto* pSelf = static_cast<AudioShield*>(pContext);
  if (pSelf->m_recording.active) {
    pSelf->m_recorder(pSelf->m_recording.pContext, pFrames, frameCount);
  }
}

} // namespace teensy41::audio
