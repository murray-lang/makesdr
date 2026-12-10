#include "iq/source/AdcIqSource.h"
#include "stm32h745i/AdcConfig.h"
#include "stm32h745i/config.h"

// Mid-scale of a 16-bit conversion, and the factor from (raw - mid-scale) to [-1.0, 1.0],
// before any oversampling gain (see updateSampleScaling()).
constexpr float ADC_MID_SCALE = 32768.0f;
constexpr float ADC_TO_FLOAT = 1.0f / 32768.0f;

#if USE_HAL_ADC_REGISTER_CALLBACKS != 1
#error "AdcIqSource registers its own ADC callbacks: set USE_HAL_ADC_REGISTER_CALLBACKS to 1U in stm32h7xx_hal_conf.h"
#endif

static_assert(ADC_BUFFER_SIZE >= 2 * ADC_DMA_HALF_FRAMES,
  "ADC_BUFFER_SIZE (sample queue) must hold at least one full DMA buffer (2 * ADC_DMA_HALF_FRAMES)");

// Dual regular-simultaneous mode with DAMDF = 32_10_BITS: each 32-bit word read from ADC12_CDR
// holds master (ADC1 = I) in bits [15:0] and slave (ADC2 = Q) in bits [31:16].
// Circular: the first half is ready at the half-transfer callback, the second at transfer complete.
// Must be in .dma_buffer (DMA_RAM, 0x30000000): DMA1 can't use the CM4's 0x1000xxxx alias of D2
// SRAM, where .bss lives. The CM4 has no data cache, so no cache maintenance is needed.
static uint32_t s_adcDmaBuffer[2 * ADC_DMA_HALF_FRAMES] __attribute__((section(".dma_buffer"), aligned(32)));

AdcIqSource* AdcIqSource::s_active = nullptr;

AdcIqSource::AdcIqSource(IqSink* pSink)
  : IqSource(pSink)
  , m_thread(*this)
  , m_pConfig(getAdcConfig())
  // , m_pSink(pSink)
  , m_iqBuffer()
  // , m_adcBufferI{0}
  // , m_adcBufferQ{0}
  // , m_writeIndex(0)
  // , m_bufferHalfFull(false)
  , m_isRunning(false)
  , m_droppedSamples(0)
  , m_adcErrors(0)
  , m_maxPacketSamples(0)
  , m_numCurrentSamples(0)
  , m_adcCentre(ADC_MID_SCALE)
  , m_adcToFloat(ADC_TO_FLOAT)
  , m_lptimPeriod(0)
{
  m_pConfig->sampleRate = SAMPLE_RATE;
}

AdcIqSource::AdcIqSource(AdcIqSource&& other) noexcept
  : IqSource(std::move(other))
  , m_thread(*this)
  , m_pConfig(other.m_pConfig)
  // , m_pSink(other.m_pSink)
  , m_isRunning(false)
  , m_droppedSamples(0)
  , m_adcErrors(0)
  , m_maxPacketSamples(other.m_maxPacketSamples)
  , m_numCurrentSamples(0)
  , m_adcCentre(other.m_adcCentre)
  , m_adcToFloat(other.m_adcToFloat)
  , m_lptimPeriod(other.m_lptimPeriod)
{
  other.m_pIqSink = nullptr;
}

AdcIqSource::~AdcIqSource()
{
  AdcIqSource::stop();
}

AdcIqSource&
AdcIqSource::operator=(AdcIqSource&& other) noexcept
{
  IqSource::operator=(std::move(other));
  m_pIqSink = other.m_pIqSink;
  other.m_pIqSink = nullptr;
  m_pConfig = other.m_pConfig;
  m_maxPacketSamples = other.m_maxPacketSamples;
  m_numCurrentSamples = 0;
  m_adcCentre = other.m_adcCentre;
  m_adcToFloat = other.m_adcToFloat;
  m_lptimPeriod = other.m_lptimPeriod;
  m_isRunning = false;
  return *this;
}

ResultCode
AdcIqSource::configure(const Config::AdcIqSource::Fields& config)
{
  if (config.sampleRate != 0) {
    m_pConfig->sampleRate = config.sampleRate;
  } else {
    m_pConfig->sampleRate = SAMPLE_RATE;
  }
  return initialise();
}

ResultCode
AdcIqSource::initialise()
{
  ResultCode rc = initialiseAdcs();
  if (rc != ResultCode::OK) return rc;
  updateSampleScaling();

  return configureTimer();
}

ResultCode
AdcIqSource::start(uint32_t maxPacketFrames)
{
  if (m_isRunning) {
    return ResultCode::ERR_AUDIO_INPUT_DRIVER_ALREADY_STARTED;
  }
  // Reset the queue and packet state before anything can produce or consume.
  m_iqBuffer.clear();
  m_maxPacketSamples = std::min<uint32_t>(maxPacketFrames, static_cast<uint32_t>(m_buffer.capacity()));
  m_buffer.resize(m_maxPacketSamples);
  m_numCurrentSamples = 0;
  m_droppedSamples = 0;
  m_adcErrors = 0;

  m_isRunning = true;
  if (!m_thread.start(STACK_SIZE/sizeof(uint32_t), THREAD_PRIORITY, "ADCIQ")) {
    m_isRunning = false;
    return ResultCode::ERR_IQ_THREAD_START_FAILED;
  }

  ResultCode rc = startDma();
  if (rc == ResultCode::OK) {
    rc = startTimer();
  }
  if (rc != ResultCode::OK) {
    stop(); // Stops whatever started and joins the thread.
  }
  return rc;
}

void AdcIqSource::stop()
{
  if (!m_isRunning)
    return;

  stopTimer();
  stopDma();

  m_isRunning = false;
  m_dataAvailable.post();
  m_thread.join();
}

ResultCode
AdcIqSource::initialiseAdcs()
{
  ResultCode rc = configureAdcs();
  if (rc != ResultCode::OK) return rc;
  return calibrateAdcs();
}

ResultCode
AdcIqSource::configureAdcs()
{
  ResultCode rc = ADC1_Init(&m_pConfig->I, &m_pConfig->multimode);
  if (rc != ResultCode::OK) return rc;
  return ADC2_Init(&m_pConfig->Q);
}

ResultCode
AdcIqSource::calibrateAdcs()
{
  // Calibrate ADCs
  if (HAL_ADCEx_Calibration_Start(&m_pConfig->I.adc, ADC_CALIB_OFFSET_LINEARITY, ADC_SINGLE_ENDED) != HAL_OK)
  {
    return ResultCode::ERR_ADC_CALIBRATION;
  }
  if (HAL_ADCEx_Calibration_Start(&m_pConfig->Q.adc, ADC_CALIB_OFFSET_LINEARITY, ADC_SINGLE_ENDED) != HAL_OK)
  {
    return ResultCode::ERR_ADC_CALIBRATION;
  }
  return ResultCode::OK;
}

ResultCode
AdcIqSource::startDma()
{
  ADC_HandleTypeDef* master = &m_pConfig->I.adc;
  if (master->DMA_Handle == nullptr) {
    return ResultCode::ERR_DMA_START; // HAL_ADC_MspInit didn't link a DMA stream to the master.
  }
  if (HAL_ADC_RegisterCallback(master, HAL_ADC_CONVERSION_HALF_CB_ID, &AdcIqSource::onDmaHalfComplete) != HAL_OK
   || HAL_ADC_RegisterCallback(master, HAL_ADC_CONVERSION_COMPLETE_CB_ID, &AdcIqSource::onDmaComplete) != HAL_OK
   || HAL_ADC_RegisterCallback(master, HAL_ADC_ERROR_CB_ID, &AdcIqSource::onAdcError) != HAL_OK) {
    return ResultCode::ERR_DMA_START;
  }
  s_active = this;

  // Only the master is started: ADC2 converts simultaneously and both results come through
  // ADC12_CDR on the master's DMA stream. Conversions begin on the first trigger.
  if (HAL_ADCEx_MultiModeStart_DMA(master, s_adcDmaBuffer, 2 * ADC_DMA_HALF_FRAMES) != HAL_OK) {
    s_active = nullptr;
    return ResultCode::ERR_DMA_START;
  }
  return ResultCode::OK;
}

void
AdcIqSource::stopDma()
{
  ADC_HandleTypeDef* master = &m_pConfig->I.adc;
  HAL_ADCEx_MultiModeStop_DMA(master);
  s_active = nullptr;
  HAL_ADC_UnRegisterCallback(master, HAL_ADC_CONVERSION_HALF_CB_ID);
  HAL_ADC_UnRegisterCallback(master, HAL_ADC_CONVERSION_COMPLETE_CB_ID);
  HAL_ADC_UnRegisterCallback(master, HAL_ADC_ERROR_CB_ID);
}

uint32_t
AdcIqSource::getTimerClockFreq()
{
  // Get the APB1 timer clock frequency
  uint32_t apb1TimerClock;

  // Get APB1 peripheral clock
  uint32_t pclk1 = HAL_RCC_GetPCLK1Freq();

  // Timer clock is 2x APB clock if APB prescaler != 1, otherwise same as APB clock
  RCC_ClkInitTypeDef clkConfig;
  uint32_t flashLatency;
  HAL_RCC_GetClockConfig(&clkConfig, &flashLatency);

  if (clkConfig.APB1CLKDivider == RCC_APB1_DIV1)
    apb1TimerClock = pclk1;
  else
    apb1TimerClock = pclk1 * 2;

  return apb1TimerClock;
}

bool
AdcIqSource::usesLptim1() const
{
  return m_pConfig->I.adc.Init.ExternalTrigConv == ADC_EXTERNALTRIG_LPTIM1_OUT;
}

ResultCode
AdcIqSource::configureTimer()
{
  if (m_pConfig->sampleRate == 0) {
    return ERR_ADC_SAMPLE_RATE_NOT_SET;
  }
  // With multi-trigger oversampling, each trigger starts one of the Ratio conversions per sample.
  const uint32_t triggerRate = m_pConfig->sampleRate * oversamplingRatio();
  if (triggerRate == 0) {
    return ResultCode::ERR_ADC_TIMER_CONFIG;
  }
  return usesLptim1() ? configureLptim1(triggerRate) : configureTim6(triggerRate);
}

ResultCode
AdcIqSource::configureTim6(uint32_t triggerRate)
{
  // Enable TIM6 clock
  __HAL_RCC_TIM6_CLK_ENABLE();

  const uint32_t timerClock = getTimerClockFreq();

  if (timerClock % triggerRate != 0) {
    // An inexact period makes the ADC drift against the SAI's audio clock: periodic underruns
    // (or drops). Pick a Ratio that divides timerClock / sampleRate.
    return ResultCode::ERR_ADC_TIMER_CONFIG;
  }
  const uint32_t period = (timerClock / triggerRate) - 1;

  m_pConfig->timer.Instance = TIM6;
  m_pConfig->timer.Init.Prescaler = 0;
  m_pConfig->timer.Init.CounterMode = TIM_COUNTERMODE_UP;
  m_pConfig->timer.Init.Period = period;
  m_pConfig->timer.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;

  if (HAL_TIM_Base_Init(&m_pConfig->timer) != HAL_OK) {
    return ResultCode::ERR_ADC_TIMER_CONFIG;
  }

  // Configure TRGO to update event
  TIM_MasterConfigTypeDef sMasterConfig = {0};
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_UPDATE;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;

  if (HAL_TIMEx_MasterConfigSynchronization(&m_pConfig->timer, &sMasterConfig) != HAL_OK) {
    return ResultCode::ERR_ADC_TIMER_CONFIG;
  }
  return ResultCode::OK;
}

uint32_t
AdcIqSource::getLptim1ClockFreq()
{
  switch (__HAL_RCC_GET_LPTIM1_SOURCE()) {
    case RCC_LPTIM1CLKSOURCE_D2PCLK1:
      return HAL_RCC_GetPCLK1Freq();
    case RCC_LPTIM1CLKSOURCE_PLL2: {
      PLL2_ClocksTypeDef pll2;
      HAL_RCCEx_GetPLL2ClockFreq(&pll2);
      return pll2.PLL2_P_Frequency;
    }
    case RCC_LPTIM1CLKSOURCE_PLL3: {
      PLL3_ClocksTypeDef pll3;
      HAL_RCCEx_GetPLL3ClockFreq(&pll3);
      return pll3.PLL3_R_Frequency;
    }
    default:
      return 0; // LSE/LSI/PER_CK: not useful as an audio-rate trigger.
  }
}

ResultCode
AdcIqSource::configureLptim1(uint32_t triggerRate)
{
  // LPTIM1 counts its kernel clock, which the setup selects (with __HAL_RCC_LPTIM1_CONFIG) to be
  // the SAI's kernel clock. The SAI derives its frame clock from the same clock by an integer
  // divider, so with an integer LPTIM period the ADC is locked to the SAI and cannot drift.
  const uint32_t clock = getLptim1ClockFreq();
  if (clock == 0) {
    return ResultCode::ERR_ADC_TIMER_CONFIG;
  }
  const uint32_t period = (clock + triggerRate / 2) / triggerRate;
  // The HAL reports a fractional PLL truncated to a whole Hz (49.152 MHz nominal reads as
  // 49151992), so allow a few ppm. That residue is the PLL's own offset, shared with the SAI;
  // anything larger means the period isn't an integer and the ADC would drift.
  const uint64_t actual = static_cast<uint64_t>(period) * triggerRate;
  const uint64_t error = (actual > clock) ? (actual - clock) : (clock - actual);
  if (period < 2 || period > 0x10000U || error * 1000000U > static_cast<uint64_t>(clock) * 10U) {
    return ResultCode::ERR_ADC_TIMER_CONFIG;
  }
  m_lptimPeriod = period;
  return ResultCode::OK;
}

uint32_t
AdcIqSource::oversamplingRatio() const
{
  const ADC_InitTypeDef& init = m_pConfig->I.adc.Init;
  if (init.OversamplingMode != ENABLE) {
    return 1;
  }
  // Multi-trigger needs one TRGO per conversion; single-trigger bursts all of them from one.
  return (init.Oversampling.TriggeredMode == ADC_TRIGGEREDMODE_MULTI_TRIGGER) ? init.Oversampling.Ratio : 1;
}

void
AdcIqSource::updateSampleScaling()
{
  const ADC_InitTypeDef& init = m_pConfig->I.adc.Init;
  float gain = 1.0f;
  if (init.OversamplingMode == ENABLE) {
    const uint32_t shift = init.Oversampling.RightBitShift >> ADC_CFGR2_OVSS_Pos;
    gain = static_cast<float>(init.Oversampling.Ratio) / static_cast<float>(1u << shift);
  }
  m_adcCentre = ADC_MID_SCALE * gain;
  m_adcToFloat = ADC_TO_FLOAT / gain;
}

ResultCode AdcIqSource::startTimer()
{
  if (usesLptim1()) {
    return startLptim1();
  }
  // Ensure TIM6 clock is enabled (might be gated after STOP mode)
  __HAL_RCC_TIM6_CLK_ENABLE();

  // Timer should already be configured to generate TRGO events at the sample rate
  // Start the timer manually (bypass HAL if it hangs)
  __HAL_TIM_ENABLE(&m_pConfig->timer);

  return ResultCode::OK;
}

// Waits for an LPTIM ISR flag (set a few kernel clocks after an ARR/CMP write) and clears it.
static bool waitLptimFlag(uint32_t isrFlag, uint32_t clearFlag)
{
  for (uint32_t i = 0; i < 100000U; ++i) {
    if ((LPTIM1->ISR & isrFlag) != 0U) {
      LPTIM1->ICR = clearFlag;
      return true;
    }
  }
  return false;
}

ResultCode AdcIqSource::startLptim1()
{
  // Programmed from scratch on every start: ARR and CMP can only be written while enabled, and
  // only take effect at the kernel clock, hence the ARROK/CMPOK handshakes.
  __HAL_RCC_LPTIM1_CLK_ENABLE();
  LPTIM1->CR = 0;
  // Internal kernel clock, no prescaler, software start, PWM output with direct polarity. The
  // output rises once per period (CNT reaching CMP), and LPTIM1_OUT's rising edge triggers the ADC.
  LPTIM1->CFGR = 0;
  LPTIM1->CR = LPTIM_CR_ENABLE;
  LPTIM1->ARR = m_lptimPeriod - 1U;
  if (!waitLptimFlag(LPTIM_ISR_ARROK, LPTIM_ICR_ARROKCF)) {
    LPTIM1->CR = 0;
    return ResultCode::ERR_ADC_TIMER_CONFIG;
  }
  LPTIM1->CMP = m_lptimPeriod / 2U - 1U;
  if (!waitLptimFlag(LPTIM_ISR_CMPOK, LPTIM_ICR_CMPOKCF)) {
    LPTIM1->CR = 0;
    return ResultCode::ERR_ADC_TIMER_CONFIG;
  }
  LPTIM1->CR = LPTIM_CR_ENABLE | LPTIM_CR_CNTSTRT;
  return ResultCode::OK;
}

void AdcIqSource::stopTimer()
{
  if (usesLptim1()) {
    LPTIM1->CR = 0;
  } else {
    HAL_TIM_Base_Stop(&m_pConfig->timer);
  }
}

void
AdcIqSource::onDmaHalfComplete(ADC_HandleTypeDef* /*hadc*/)
{
  if (s_active != nullptr) {
    s_active->processDmaHalf(&s_adcDmaBuffer[0]);
  }
}

void
AdcIqSource::onDmaComplete(ADC_HandleTypeDef* /*hadc*/)
{
  if (s_active != nullptr) {
    s_active->processDmaHalf(&s_adcDmaBuffer[ADC_DMA_HALF_FRAMES]);
  }
}

void
AdcIqSource::onAdcError(ADC_HandleTypeDef* /*hadc*/)
{
  if (s_active != nullptr) {
    s_active->m_adcErrors++;
    BSP_LED_Toggle(LED_GREEN);
  }
}

// IRQ context. Converts one half of the DMA buffer into the queue, then wakes run().
// The DMA is filling the other half meanwhile, so this must finish within
// ADC_DMA_HALF_FRAMES sample periods (it takes a few microseconds).
void
AdcIqSource::processDmaHalf(const uint32_t* half)
{
  uint32_t dropped = 0;
  for (uint32_t n = 0; n < ADC_DMA_HALF_FRAMES; ++n) {
    const uint32_t word = half[n];
    const float iSample = (static_cast<float>(word & 0xFFFFu) - m_adcCentre) * m_adcToFloat;
    const float qSample = (static_cast<float>(word >> 16) - m_adcCentre) * m_adcToFloat;
    if (!m_iqBuffer.push(sdrcomplex(iSample, qSample))) {
      dropped += ADC_DMA_HALF_FRAMES - n; // run() isn't keeping up: drop the rest of this half.
      break;
    }
  }
  if (dropped != 0) {
    m_droppedSamples += dropped;
    static uint32_t counter = 0;
    counter++;
    if (counter > 5) {
      BSP_LED_Toggle(LED_RED);
      counter = 0;
    }
  } else {
    // static uint32_t counter = 0;
    // counter++;
    // if (counter > 5) {
    //   BSP_LED_Toggle(LED_GREEN);
    //   counter = 0;
    // }
  }

  BaseType_t xHigherPriorityTaskWoken = pdFALSE;
  m_dataAvailable.postFromISR(&xHigherPriorityTaskWoken);
  portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
}

void
AdcIqSource::run()
{

  while (m_isRunning) {
    {

      if (m_iqBuffer.empty()) {
        m_dataAvailable.wait();
      }
      if (!m_isRunning) {

        break;
      }

      if (!m_iqBuffer.empty()) {

        uint32_t requiredSamples = m_maxPacketSamples - m_numCurrentSamples;
        uint32_t numIncomingSamples = m_iqBuffer.size();
        uint32_t samplesToRead = std::min(requiredSamples, numIncomingSamples);
        getSamplesFromBuffer(samplesToRead);
      }
    }
    if (m_numCurrentSamples == m_maxPacketSamples) {

      // static uint32_t counter = 0;
      // counter++;
      // if (counter > 10) {
      //   BSP_LED_Toggle(LED_RED);
      //   counter = 0;
      // }
      if (m_pIqSink) {
        m_pIqSink->sinkIq(m_buffer, m_numCurrentSamples);
      }

      m_numCurrentSamples = 0;
    }
  }
}

void
AdcIqSource::getSamplesFromBuffer(size_t numSamples)
{
  for (size_t i = 0; i < numSamples; i++) {
    m_buffer.at(m_numCurrentSamples++) = m_iqBuffer.front();
    m_iqBuffer.pop();
  }
}