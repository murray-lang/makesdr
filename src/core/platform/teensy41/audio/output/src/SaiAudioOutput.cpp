#include "audio/SaiAudioOutput.h"

#include <algorithm>
#include <cmath>

using teensy41::audio::AudioShield;

namespace
{
  constexpr uint32_t CHUNK_FRAMES = 64;

  // As RtAudioOutputT: dB-linear, with 0 silent
  constexpr float VOLUME_RANGE_DB = 50.0f;
  constexpr float DEFAULT_VOLUME = 0.5f;

  float volumeToGain(float volume)
  {
    if (volume <= 0.0f) {
      return 0.0f;
    }
    return std::pow(10.0f, (std::min(volume, 1.0f) - 1.0f) * VOLUME_RANGE_DB / 20.0f);
  }

  int32_t toInt32(sdrreal sample)
  {
    // The largest float below 2^31: scaling by 2^31 would overflow at full scale
    return static_cast<int32_t>(std::clamp(sample, -1.0f, 1.0f) * 2147483520.0f);
  }
}

SaiAudioOutput* volatile SaiAudioOutput::s_pActive = nullptr;

SaiAudioOutput::SaiAudioOutput(uint32_t sai)
  : AudioOutputBase(Format{ SAMPLE_RATE_HZ, 2, 2 * sizeof(int32_t), AudioFormat::SINT32 })
  , m_shield(AudioShield::onSai(sai))
  , m_ratio(1)
  , m_primeFrames(0)
  , m_priming(true)
  , m_gain(volumeToGain(DEFAULT_VOLUME))
  , m_mute(false)
  , m_underruns(0)
  , m_droppedFrames(0)
{
}

SaiAudioOutput::~SaiAudioOutput()
{
  SaiAudioOutput::stop();
}

ResultCode
SaiAudioOutput::applyAfSettings(const AfSettings& afSettings)
{
  // Done digitally: it then applies to the line output too, and needs no I2C traffic.
  if (afSettings.hasVolume()) {
    m_gain = volumeToGain(afSettings.volume());
  }
  if (afSettings.hasMute()) {
    m_mute = afSettings.mute();
  }
  return ResultCode::OK;
}

ResultCode
SaiAudioOutput::start(uint32_t maxPacketFrames)
{
  if (s_pActive != nullptr) {
    return ResultCode::ERR_AUDIO_OUTPUT_DRIVER_ALREADY_STARTED;
  }
  // Start playing with a whole burst in hand. Bursts can be much bigger than
  // maxPacketFrames: the IF filter saves samples up until it has FIR_SIZE - 1.
  const uint32_t burst = std::max<uint32_t>(maxPacketFrames, FIR_SIZE - 1);
  m_primeFrames = std::min(burst + 2U * CHUNK_FRAMES, QUEUE_FRAMES / 2);
  m_queue.clear();
  m_priming = true;
  m_underruns = 0;
  m_droppedFrames = 0;
  m_interpolator.reset();
  m_ratio = m_shield.sampleRate() / SAMPLE_RATE_HZ;
  if (m_ratio > 1) {
    m_interpolator.emplace(m_ratio);
  }
  s_pActive = this;
  if (!m_shield.startPlaying(onPlay, this)) {
    stop();
    return ResultCode::ERR_AUDIO_OUTPUT_DRIVER_START_FAILED;
  }
  return ResultCode::OK;
}

void
SaiAudioOutput::stop()
{
  if (s_pActive != this) {
    return;
  }
  m_shield.stopPlaying();
  s_pActive = nullptr;
}

uint32_t
SaiAudioOutput::addAudioData(const RealSamplesRef& data, uint32_t length, uint32_t numChannels)
{
  if (s_pActive != this || numChannels == 0) {
    return 0;
  }
  const float gain = m_mute ? 0.0f : m_gain.load();
  const uint32_t frames = std::min<uint32_t>(length, data.size()) / numChannels;
  for (uint32_t f = 0; f < frames; ++f) {
    const sdrreal* pFrame = &data[f * numChannels];
    const sdrreal left = pFrame[0] * gain;
    const sdrreal right = (numChannels == 1) ? left : pFrame[1] * gain;
    if (!m_queue.push(sdrcomplex(left, right))) {
      m_droppedFrames += frames - f;
      break;
    }
  }
  return length;
}

void
SaiAudioOutput::onPlay(void* pContext, int32_t* pFrames, uint32_t frameCount)
{
  static_cast<SaiAudioOutput*>(pContext)->fill(pFrames, frameCount);
}

/** frameCount is at the shield's rate, and a multiple of m_ratio. */
void
SaiAudioOutput::fill(int32_t* pFrames, uint32_t frameCount)
{
  sdrcomplex taken[CHUNK_FRAMES];
  sdrcomplex raised[CHUNK_FRAMES];
  while (frameCount > 0) {
    const uint32_t count = std::min(frameCount, CHUNK_FRAMES);
    take(taken, count / m_ratio);
    const sdrcomplex* pSource = taken;
    if (m_interpolator) {
      m_interpolator->process(taken, raised, count / m_ratio);
      pSource = raised;
    }
    for (uint32_t i = 0; i < count; ++i) {
      *pFrames++ = toInt32(pSource[i].real());
      *pFrames++ = toInt32(pSource[i].imag());
    }
    frameCount -= count;
  }
}

/** From the queue; silence if it has run dry or is still filling. */
void
SaiAudioOutput::take(sdrcomplex* pFrames, uint32_t frameCount)
{
  if (m_priming && m_queue.size() >= m_primeFrames) {
    m_priming = false;
  }
  uint32_t taken = 0;
  if (!m_priming) {
    while (taken < frameCount && m_queue.pop(pFrames[taken])) {
      ++taken;
    }
    if (taken < frameCount) {
      ++m_underruns;
      m_priming = true;
    }
  }
  std::fill(pFrames + taken, pFrames + frameCount, sdrcomplex(0.0f, 0.0f));
}
