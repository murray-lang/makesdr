#ifndef TEENSY41_SHIELD_IQ_SOURCE_H
#define TEENSY41_SHIELD_IQ_SOURCE_H

#include <ResultCode.h>
#include <config/struct/AdcIqSourceConfig.h>
#include <iq/base/IqSource.h>
#include <samples/SampleTypes.h>
#include <teensy41/audio/AudioShield.h>
#include <thread/Runnable.h>
#include <thread/Semaphore.h>
#include <thread/Thread.h>

#include <etl/queue_spsc_atomic.h>
#include <atomic>
#include <cstdint>

/**
 * I/Q from the line input of the audio shield plugged onto the Teensy, e.g. from a SoftRock:
 * I on the left, Q on the right. The shield's headphones can play the radio's audio at the
 * same time (SaiAudioOutput on SAI 1), whatever order the two are started in.
 */
class ShieldIqSource : public IqSource, public Runnable
{
public:
  static constexpr uint32_t DEFAULT_SAMPLE_RATE_HZ = 96000; // the codec's maximum

  ShieldIqSource();
  ~ShieldIqSource() override;

  ShieldIqSource(const ShieldIqSource&) = delete;
  ShieldIqSource& operator=(const ShieldIqSource&) = delete;

  /** Must come before the shield's audio output starts, as it sets the codec's sample rate. */
  ResultCode configure(const Config::AdcIqSource::Fields& config);

  ResultCode start(uint32_t maxPacketFrames) override;
  void stop() override;

  [[nodiscard]] uint32_t getSampleRate() const override { return m_sampleRate; }

  /** The started instance, or nullptr. For diagnostics. */
  static ShieldIqSource* active() { return s_pActive; }

  /** Frames lost because the sink took too long. */
  [[nodiscard]] uint32_t overrunFrames() const { return m_overrunFrames; }

  void run() override;

private:
  struct Frame
  {
    int32_t left;
    int32_t right;
  };

  static constexpr uint32_t QUEUE_FRAMES = 4096; // 43 ms at 96 kHz

  static void onRecord(void* pContext, const int32_t* pFrames, uint32_t frameCount); // interrupt

  static ShieldIqSource* volatile s_pActive;

  teensy41::audio::AudioShield& m_shield;
  uint32_t m_sampleRate;
  bool m_reverse;

  Thread m_thread;
  Semaphore m_wake;
  std::atomic<bool> m_running;
  std::atomic<uint32_t> m_overrunFrames;

  etl::queue_spsc_atomic<Frame, QUEUE_FRAMES> m_queue;
  uint32_t m_packetFrames;
  ComplexSamplesBuffer m_packet;
};

#endif // TEENSY41_SHIELD_IQ_SOURCE_H
