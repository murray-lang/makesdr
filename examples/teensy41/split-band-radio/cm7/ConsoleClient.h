#pragma once

#include <radio-clients/teensy41/SplitBandRadioClient.h>

#include <cstdint>

/**
 * A stand-in for a display: a client of the radio, driven by keys on the console. Everything
 * goes through the transport, as it would from a display, and what is printed is what the
 * radio says its settings are.
 */
class ConsoleClient :
  public SplitBandRadioClient::ISettingsListener,
  public MessageSinkT<SpectrumMessage>,
  public MessageSinkT<RxMeteringMessage>
{
public:
  using RadioSettings = SplitBandRadioClient::RadioSettings;

  ConsoleClient();

  /** On the task that will call run(). */
  ResultCode start();

  /** Waits briefly for messages and handles them, then any key. */
  void run();

  /** One line on the signal, for the status line. */
  void printSignal() const;

  void radioSettingsChanged(const RadioSettings& state, const RadioSettings& changes) override;
  ResultCode applyMessage(SpectrumMessage* pMessage) override;
  ResultCode applyMessage(RxMeteringMessage* pMessage) override;

private:
  struct Tuning
  {
    int64_t centreHz;
    int64_t vfoHz[2];   // pipelines A and B
    bool dual;
    uint32_t focus;     // 0 = A, 1 = B
  };

  [[nodiscard]] Tuning tuning() const;
  void handleKey(char key);
  void tuneTo(int64_t hz);
  void moveOffCentre();
  void selectBand(int32_t direction);
  void printSettings() const;
  static void printHelp();
  static void check(ResultCode rc);

  SplitBandRadioClient m_client;
  uint32_t m_entry = 0;
  bool m_entering = false;
  bool m_haveSettings = false;
  bool m_bandChanged = false;
  bool m_print = false;
  float m_volume = 0.0f;
  float m_peakDb = -200.0f;
  int32_t m_peakOffsetHz = 0;
  float m_signalDb = -200.0f;
  float m_agcGainDb = 0.0f;
};
