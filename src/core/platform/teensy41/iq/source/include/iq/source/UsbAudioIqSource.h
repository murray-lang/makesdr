#ifndef TEENSY41_USB_AUDIO_IQ_SOURCE_H
#define TEENSY41_USB_AUDIO_IQ_SOURCE_H

#include <ResultCode.h>
#include <config/struct/AudioSignalIqSourceConfig.h>
#include <iq/base/IqSource.h>
#include <samples/SampleTypes.h>
#include <thread/Runnable.h>
#include <thread/Semaphore.h>
#include <thread/Thread.h>

#include <atomic>
#include <cstdint>

/**
 * I/Q from a USB Audio 1.0 device on the host port that streams 16-bit stereo, such as
 * the FunCube Pro+ (192 kHz): the counterpart of AudioSignalIqSource on Linux.
 *
 * The device may be plugged in before or after start(), and unplugged and replugged:
 * the source's thread starts the stream whenever a suitable device is there. The IQ
 * sink runs on that thread.
 *
 * TinyUSB's audio callbacks have no user data, so only one instance can be started.
 */
class UsbAudioIqSource : public IqSource, public Runnable
{
public:
  static constexpr uint32_t DEFAULT_SAMPLE_RATE_HZ = 192000;

  UsbAudioIqSource();
  ~UsbAudioIqSource() override;

  UsbAudioIqSource(const UsbAudioIqSource&) = delete;
  UsbAudioIqSource& operator=(const UsbAudioIqSource&) = delete;

  /**
   * Uses audioInput.sampleRate (0 = 192 kHz) and reverse (swap I and Q). The rest of
   * audioInput is for choosing among a PC's sound cards.
   */
  ResultCode configure(const Config::AudioSignalIqSource::Fields& config);

  ResultCode start(uint32_t maxPacketFrames) override;
  void stop() override;

  [[nodiscard]] uint32_t getSampleRate() const override { return m_sampleRate; }

  /** The started instance, or nullptr. For diagnostics. */
  static UsbAudioIqSource* active() { return s_pActive; }

  [[nodiscard]] bool isStreaming() const { return m_streaming; }
  /** 1 ms packets that the bus failed to deliver. Silence takes their place. */
  [[nodiscard]] uint32_t lostPackets() const { return m_lostPackets; }
  /** Frames that arrived but were overwritten because the sink took too long. */
  [[nodiscard]] uint32_t overrunFrames() const;

  void run() override;

  // USB thread: called by TinyUSB's callbacks
  static void onMount(uint8_t device);
  static void onUnmount(uint8_t device);
  static void onStarted(bool success);
  static void onStopped();
  static void onPacket(uint32_t frames);

private:
  static constexpr uint32_t NO_DEVICE = UINT32_MAX;
  // All that TinyUSB can have waiting (its FIFO's size), not just what we'd like at a time.
  // tuh_audio_read() can return more than it is asked for: its TU_MIN() macro counts what is
  // waiting twice, and a packet may arrive in between.
  static constexpr uint32_t READ_FRAMES = 2048;

  void startStream();
  void readStream();
  void append(sdrcomplex sample);

  static UsbAudioIqSource* volatile s_pActive;
  static std::atomic<uint32_t> s_device; // also tracked while no instance is started

  uint32_t m_sampleRate;
  bool m_reverse;

  Thread m_thread;
  Semaphore m_wake;
  std::atomic<bool> m_running;

  // The stream
  uint8_t m_device;
  uint8_t m_stream;
  std::atomic<bool> m_starting;
  std::atomic<bool> m_streaming;
  std::atomic<uint32_t> m_lostPackets;
  uint32_t m_filledPackets;                // of m_lostPackets, those made up with silence
  std::atomic<uint32_t> m_receivedFrames;  // since the stream started; these two may wrap
  std::atomic<uint32_t> m_consumedFrames;

  uint32_t m_packetFrames;
  uint32_t m_filled;                       // frames in m_packet
  int16_t m_raw[READ_FRAMES * 2];
  ComplexSamplesBuffer m_packet;
};

#endif // TEENSY41_USB_AUDIO_IQ_SOURCE_H
