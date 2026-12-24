#ifndef STM32H745_ADC_IQ_SOURCE_H
#define STM32H745_ADC_IQ_SOURCE_H

#include <ResultCode.h>
#include <CrossPlatformTypes.h>
#include <iq/base/IqSource.h>
#include <stm32h745i/AdcConfig.h>
#include <samples/SampleTypes.h>
#include <etl/queue_spsc_atomic.h>

#include <thread/Runnable.h>
#include <thread/Semaphore.h>
#include <thread/Thread.h>

#include <config/struct/AdcIqSourceConfig.h>


class AdcIqSource : public IqSource, public Runnable
{
public:
  AdcIqSource() : AdcIqSource(nullptr) {}
  AdcIqSource(IqSink* pSink);
  AdcIqSource(AdcIqSource&& other) noexcept;
  ~AdcIqSource() override;

  AdcIqSource& operator=(AdcIqSource&& other) noexcept;

  ResultCode configure(const Config::AdcIqSource::Fields& config);

  ResultCode initialise();
  ResultCode start(uint32_t maxPacketFrames) override;
  void stop() override;

  uint32_t getSampleRate() const override { return m_pConfig->sampleRate; };

  // The running source, or nullptr. For diagnostics.
  static const AdcIqSource* active() { return s_active; }

  // Diagnostics: samples dropped because the queue was full, and ADC/DMA error callbacks seen.
  [[nodiscard]] uint32_t droppedSamples() const { return m_droppedSamples; }
  [[nodiscard]] uint32_t adcErrors() const { return m_adcErrors; }

  void run() override;

private:
  // HAL callbacks, registered on the ADC master handle in startDma() (requires
  // USE_HAL_ADC_REGISTER_CALLBACKS). They run in DMA IRQ context and forward to s_active.
  static void onDmaHalfComplete(ADC_HandleTypeDef* hadc);
  static void onDmaComplete(ADC_HandleTypeDef* hadc);
  static void onAdcError(ADC_HandleTypeDef* hadc);
  void processDmaHalf(const uint32_t* half); // IRQ context

  // There is one I/Q ADC pair, so at most one source can be running.
  static AdcIqSource* s_active;

  ResultCode initialiseAdcs();
  ResultCode configureAdcs();
  ResultCode calibrateAdcs();
  ResultCode startDma();
  void stopDma();
  // The trigger timer follows the master's ExternalTrigConv: LPTIM1_OUT or TIM6 TRGO.
  [[nodiscard]] bool usesLptim1() const;
  ResultCode configureTimer();
  ResultCode configureTim6(uint32_t triggerRate);
  ResultCode configureLptim1(uint32_t triggerRate);
  uint32_t getTimerClockFreq();
  static uint32_t getLptim1ClockFreq();
  ResultCode startTimer();
  ResultCode startLptim1();
  void stopTimer();
  // ADC conversions per output sample, from the master's oversampling config (1 if disabled).
  [[nodiscard]] uint32_t oversamplingRatio() const;
  // Sets m_adcCentre and m_adcToFloat from the oversampling gain (Ratio / 2^RightBitShift).
  void updateSampleScaling();

  void getSamplesFromBuffer(size_t numSamples);

  Thread m_thread;
  AdcConfig* m_pConfig;
  // IqSink* m_pSink;

  // Converted complex samples: produced by the DMA IRQ, consumed by run().
  etl::queue_spsc_atomic<sdrcomplex, ADC_BUFFER_SIZE> m_iqBuffer;
  ComplexSamplesBuffer m_buffer;

  ::atomic<bool> m_isRunning;
  ::atomic<uint32_t> m_droppedSamples;
  ::atomic<uint32_t> m_adcErrors;
  // Mutex m_mutex;
  Semaphore m_dataAvailable;
  uint32_t m_maxPacketSamples;
  uint32_t m_numCurrentSamples;
  // Raw ADC value at mid-scale, and the factor from (raw - centre) to [-1.0, 1.0]. With
  // oversampling, full scale is 65535 * Ratio / 2^RightBitShift rather than 65535.
  float m_adcCentre;
  float m_adcToFloat;
  // LPTIM1 kernel clocks per trigger (one ADC conversion), set by configureLptim1().
  uint32_t m_lptimPeriod;
};

#endif // STM32H745_ADC_IQ_SOURCE_H