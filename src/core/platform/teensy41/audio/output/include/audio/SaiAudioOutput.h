#ifndef TEENSY41_SAI_AUDIO_OUTPUT_H
#define TEENSY41_SAI_AUDIO_OUTPUT_H

#include <ResultCode.h>
#include <audio/AudioOutputBase.h>
#include <samples/SampleTypes.h>

#include <iq/resample/Interpolator.h>
#include <teensy41/audio/AudioShield.h>

#include <etl/queue_spsc_atomic.h>
#include <atomic>
#include <cstdint>
#include <optional>

/**
 * Receive audio, at 24 kHz, to an audio shield's headphones: the one plugged onto the
 * Teensy (SAI1) or a wired one (SAI2), see Config::SaiAudio. It goes to the line outputs
 * too, unless the shield is also the source of the I/Q (ShieldIqSource); it then runs at
 * the I/Q's sample rate, to which the audio is interpolated. Transmit isn't implemented yet.
 *
 * Only one instance can be started.
 */
class SaiAudioOutput : public AudioOutputBase
{
public:
  // Low, because the pipeline's IF filter, AGC and demodulator run at this rate.
  static constexpr uint32_t SAMPLE_RATE_HZ = 24000;

  /** sai: 1 or 2 */
  explicit SaiAudioOutput(uint32_t sai = 2);
  ~SaiAudioOutput() override;

  SaiAudioOutput(const SaiAudioOutput&) = delete;
  SaiAudioOutput& operator=(const SaiAudioOutput&) = delete;

  ResultCode applyAfSettings(const AfSettings& afSettings) override;

  ResultCode start(uint32_t maxPacketFrames) override;
  void stop() override;

  /**
   * Pipeline thread. data holds `length` interleaved samples of numChannels channels.
   * Mono goes to both channels; channels beyond the second are ignored.
   */
  uint32_t addAudioData(const RealSamplesRef& data, uint32_t length, uint32_t numChannels) override;

  /** The started instance, or nullptr. For diagnostics. */
  static SaiAudioOutput* active() { return s_pActive; }

  [[nodiscard]] uint32_t queuedFrames() const { return static_cast<uint32_t>(m_queue.size()); }
  [[nodiscard]] uint32_t underruns() const { return m_underruns; }          // queue ran dry
  [[nodiscard]] uint32_t droppedFrames() const { return m_droppedFrames; }  // queue was full
  [[nodiscard]] uint32_t fifoErrors() const { return m_shield.playErrors(); } // DMA too late for the SAI

private:
  // Holds the bursts the pipeline delivers (see start()) with room either side for the
  // I/Q source's clock drifting against ours: at the FunCube's ~3 ppm that takes hours.
  static constexpr uint32_t QUEUE_FRAMES = 4096;

  static void onPlay(void* pContext, int32_t* pFrames, uint32_t frameCount); // DMA interrupt
  void fill(int32_t* pFrames, uint32_t frameCount);
  void take(sdrcomplex* pFrames, uint32_t frameCount);

  static SaiAudioOutput* volatile s_pActive;

  teensy41::audio::AudioShield& m_shield;
  std::optional<Interpolator> m_interpolator;   // if the shield's rate is higher than ours
  uint32_t m_ratio;                             // of the two rates
  etl::queue_spsc_atomic<sdrcomplex, QUEUE_FRAMES> m_queue; // left + j right
  uint32_t m_primeFrames;             // queue level at which playback starts
  bool m_priming;                     // interrupt only, once started
  std::atomic<float> m_gain;
  std::atomic<bool> m_mute;
  std::atomic<uint32_t> m_underruns;
  std::atomic<uint32_t> m_droppedFrames;
};

#endif // TEENSY41_SAI_AUDIO_OUTPUT_H
