#pragma once

#include <cstdint>
#include <optional>

#include "teensy41/audio/SaiDuplex.h"
#include "teensy41/audio/Sgtl5000.h"

namespace teensy41::audio {

/**
 * One PJRC audio shield (codec + SAI), shared by whatever plays to it and records from it:
 * in a single-shield radio the receiver's I/Q comes in while its audio goes out.
 *
 * The codec has one sample rate for both directions. Playing alone runs at 24 kHz;
 * once recordAt() has been called it is whatever that asked for, and the player must supply
 * samples at sampleRate().
 *
 * Not thread-safe: configure, start and stop from one thread. The board's pins for the SAI
 * and the codecs' I2C must be set up first.
 */
class AudioShield
{
public:
  static constexpr uint32_t PLAY_ONLY_RATE_HZ = 24000;

  // Called from the DMA interrupt with interleaved L,R 32-bit frames
  using Player = SaiDuplex::TxCallback;    ///< fills them
  using Recorder = SaiDuplex::RxCallback;  ///< takes them

  /** sai: 1 = plugged onto the Teensy (I2C 0x0A), 2 = wired (0x2A). */
  static AudioShield& onSai(uint32_t sai);

  AudioShield(const AudioShield&) = delete;
  AudioShield& operator=(const AudioShield&) = delete;

  /**
   * Prepares for recording line-in I/Q too. Before anything starts, since playing may start
   * first. The line outputs are then muted, as they lead to the transmitter. False if the
   * rate isn't possible or the shield is already running.
   */
  bool recordAt(uint32_t sampleRate);

  uint32_t sampleRate() const { return m_sampleRate; }

  /** The first to start starts the hardware; the last to stop stops it. */
  bool startPlaying(Player player, void* pContext);
  bool startRecording(Recorder recorder, void* pContext);
  void stopPlaying();
  void stopRecording();

  /** Line-in analogue gain, 0..15 in 1.5 dB steps. Kept for the next start if not running. */
  bool setLineInLevel(uint8_t level);

  uint32_t playErrors() const { return m_sai ? m_sai->txFifoErrors() : 0; }
  uint32_t recordErrors() const { return m_sai ? m_sai->rxFifoErrors() : 0; }

private:
  explicit AudioShield(uint32_t sai);

  bool start();
  void stopIfUnused();

  static void onPlay(void* pContext, int32_t* pFrames, uint32_t frameCount);
  static void onRecord(void* pContext, const int32_t* pFrames, uint32_t frameCount);

  struct User
  {
    void* volatile pContext = nullptr;
    volatile bool active = false;
  };

  uint32_t m_saiNumber;
  uint32_t m_sampleRate = PLAY_ONLY_RATE_HZ;
  bool m_records = false;
  uint8_t m_lineInLevel = 0;
  std::optional<SaiDuplex> m_sai;
  Sgtl5000 m_codec;
  Player volatile m_player = nullptr;
  Recorder volatile m_recorder = nullptr;
  User m_playing;
  User m_recording;
};

} // namespace teensy41::audio
