#include "stm32h745i/config.h"

#include <stm32h745i_discovery_audio.h>
#include <stm32h745i/app/support/safe_printf.h>
// #include "tusb.h"
// #include "stm32h7xx_hal_adc.h"
// #include "stm32h7xx_hal_dac.h"
// #include "stm32h7xx_hal_sai.h"

UART_HandleTypeDef     UartHandle;

void UART_Config(void)
{

  UartHandle.Instance        = USARTx;
  UartHandle.Init.BaudRate   = 115200;
  UartHandle.Init.WordLength = UART_WORDLENGTH_8B;
  UartHandle.Init.StopBits   = UART_STOPBITS_1;
  UartHandle.Init.Parity     = UART_PARITY_NONE;
  UartHandle.Init.HwFlowCtl  = UART_HWCONTROL_NONE;
  UartHandle.Init.Mode       = UART_MODE_TX_RX;
  UartHandle.Init.OverSampling = UART_OVERSAMPLING_16;

  // Don't deinit - CM7 already configured the hardware
  // HAL_UART_DeInit(&UartHandle);
  if(HAL_UART_Init(&UartHandle) != HAL_OK)
  {
    /* Initialization Error */
    // Error_Handler();
    while(1) {
      BSP_LED_Toggle(LED_RED);
      HAL_Delay(100);
    }
  }
  // BSP_LED_Off(LED_RED);  // Signal success
}

PUTCHAR_PROTOTYPE
{
  HAL_UART_Transmit(&UartHandle, (uint8_t *)&ch, 1, 0xFFFFF);
  return ch;
}

void Error_Handler(void)
{
  SAFE_PRINTF("[CM4]:\tError!! \n");
  __disable_irq();
  while(1)
  {
  }
}

// Hardware oversampling, identical on ADC1 and ADC2 (required in dual regular-simultaneous mode).
// Multi-trigger: TIM6 runs at ADC_OVERSAMPLING_RATIO times the sample rate and each TRGO starts one
// conversion, so the RATIO conversions averaged into each output sample are spread evenly over the
// output sample period. That makes the oversampler a boxcar low-pass at the output rate, which
// rejects wideband noise that would otherwise alias, as well as averaging the ADC's own noise
// (10*log10(25) = 14 dB less for white noise). AdcIqSource reads Ratio and RightBitShift back to set
// TIM6 and to scale samples.
//  - RATIO must divide the TIM6 clock / sample rate exactly (200 MHz / 32 kHz = 6250 = 2 * 5^5), or
//    the ADC drifts against the SAI. Hence 25 rather than a power of two.
//  - The shifted sum must fit 16 bits for DAMDF = 32_10: 25 * 65535 >> 5 = 51199. The resulting
//    gain of 25/32 is undone in AdcIqSource.
//  - Conversion rate: 800 kHz per ADC, i.e. 1.25 us between conversions. At 16 bits that leaves
//    room for 1.5 cycle sampling plus 8.5 cycle conversion at the ADC clock.
#define ADC_OVERSAMPLING_RATIO 25U
#define ADC_OVERSAMPLING_SHIFT ADC_RIGHTBITSHIFT_5

static void configureOversampling(ADC_InitTypeDef* init)
{
  init->OversamplingMode = ENABLE;
  init->Oversampling.Ratio = ADC_OVERSAMPLING_RATIO;
  init->Oversampling.RightBitShift = ADC_OVERSAMPLING_SHIFT;
  init->Oversampling.TriggeredMode = ADC_TRIGGEREDMODE_MULTI_TRIGGER;
  init->Oversampling.OversamplingStopReset = ADC_REGOVERSAMPLING_CONTINUED_MODE;
}

enum ResultCode ADC1_Init(struct AdcChannelConfig* adcChannelConfig, ADC_MultiModeTypeDef* multimode)
{
  // ADC_HandleTypeDef hadc1 = {0};
  /* USER CODE BEGIN ADC1_Init 0 */

  /* USER CODE END ADC1_Init 0 */

  // ADC_MultiModeTypeDef multimode = {0};
  // ADC_ChannelConfTypeDef sConfig = {0};

  /* USER CODE BEGIN ADC1_Init 1 */

  /* USER CODE END ADC1_Init 1 */

  /** Common config
  */
  adcChannelConfig->adc.Instance = ADC1;
  adcChannelConfig->adc.Init.ClockPrescaler = ADC_CLOCK_ASYNC_DIV2;
  adcChannelConfig->adc.Init.Resolution = ADC_RESOLUTION_16B;
  adcChannelConfig->adc.Init.ScanConvMode = ADC_SCAN_DISABLE;
  adcChannelConfig->adc.Init.EOCSelection = ADC_EOC_SINGLE_CONV;
  adcChannelConfig->adc.Init.LowPowerAutoWait = DISABLE;
  adcChannelConfig->adc.Init.ContinuousConvMode = DISABLE;
  adcChannelConfig->adc.Init.NbrOfConversion = 1;
  adcChannelConfig->adc.Init.DiscontinuousConvMode = DISABLE;
  adcChannelConfig->adc.Init.ExternalTrigConv = ADC_EXTERNALTRIG_T6_TRGO;
  adcChannelConfig->adc.Init.ExternalTrigConvEdge = ADC_EXTERNALTRIGCONVEDGE_RISING;
  // Dual regular-simultaneous with DMA: master and slave are both set to DMA circular (as in ST's
  // dual-mode examples); only the master's DMA stream is started, reading ADC12_CDR.
  // Overwrite on overrun so a late DMA can't stall conversions.
  adcChannelConfig->adc.Init.ConversionDataManagement = ADC_CONVERSIONDATA_DMA_CIRCULAR;
  adcChannelConfig->adc.Init.Overrun = ADC_OVR_DATA_OVERWRITTEN;
  adcChannelConfig->adc.Init.LeftBitShift = ADC_LEFTBITSHIFT_NONE;
  configureOversampling(&adcChannelConfig->adc.Init);
  HAL_StatusTypeDef rc = HAL_ADC_Init(&adcChannelConfig->adc);
  if (rc != HAL_OK)
  {
    return ERR_ADC_INIT;
  }

  /** Configure the ADC multi-mode
  */
  multimode->Mode = ADC_DUALMODE_REGSIMULT;
  multimode->DualModeData = ADC_DUALMODEDATAFORMAT_32_10_BITS;
  multimode->TwoSamplingDelay = ADC_TWOSAMPLINGDELAY_1CYCLE;
  rc = HAL_ADCEx_MultiModeConfigChannel(&adcChannelConfig->adc, multimode);
  if (rc != HAL_OK)
  {
    return ERR_ADC_INIT;
  }

  /** Configure Regular Channel
  */
  adcChannelConfig->channel.Channel = ADC_CHANNEL_1;
  adcChannelConfig->channel.Rank = ADC_REGULAR_RANK_1;
  adcChannelConfig->channel.SamplingTime = ADC_SAMPLETIME_1CYCLE_5;
  adcChannelConfig->channel.SingleDiff = ADC_SINGLE_ENDED;
  adcChannelConfig->channel.OffsetNumber = ADC_OFFSET_NONE;
  adcChannelConfig->channel.Offset = 0;
  adcChannelConfig->channel.OffsetSignedSaturation = DISABLE;
  rc = HAL_ADC_ConfigChannel(&adcChannelConfig->adc, &adcChannelConfig->channel);
  if (rc != HAL_OK)
  {
    return ERR_ADC_INIT;
  }
  HAL_NVIC_SetPriority(ADC_IRQn, 6, 0);
  HAL_NVIC_EnableIRQ(ADC_IRQn);
  // The ADC master's DMA stream (linked in HAL_ADC_MspInit) runs AdcIqSource's callbacks, which
  // call FreeRTOS FromISR APIs: its priority must be numerically >=
  // configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY (5). MX_DMA_Init sets it to 0.
  HAL_NVIC_SetPriority(DMA1_Stream4_IRQn, 6, 0);
  HAL_NVIC_EnableIRQ(DMA1_Stream4_IRQn);
  /* USER CODE BEGIN ADC1_Init 2 */

  /* USER CODE END ADC1_Init 2 */
  return OK;
}

/**
  * @brief ADC2 Initialization Function
  * @param None
  * @retval None
  */
enum ResultCode ADC2_Init(struct AdcChannelConfig* adcChannelConfig)
{
  // ADC_HandleTypeDef hadc2 = {0};
  /* USER CODE BEGIN ADC2_Init 0 */

  /* USER CODE END ADC2_Init 0 */

  // ADC_ChannelConfTypeDef sConfig = {0};

  /* USER CODE BEGIN ADC2_Init 1 */

  /* USER CODE END ADC2_Init 1 */

  /** Common config
  */
  adcChannelConfig->adc.Instance = ADC2;
  adcChannelConfig->adc.Init.ClockPrescaler = ADC_CLOCK_ASYNC_DIV2;
  adcChannelConfig->adc.Init.Resolution = ADC_RESOLUTION_16B;
  adcChannelConfig->adc.Init.ScanConvMode = ADC_SCAN_DISABLE;
  adcChannelConfig->adc.Init.EOCSelection = ADC_EOC_SINGLE_CONV;
  adcChannelConfig->adc.Init.LowPowerAutoWait = DISABLE;
  adcChannelConfig->adc.Init.ContinuousConvMode = DISABLE;
  adcChannelConfig->adc.Init.NbrOfConversion = 1;
  adcChannelConfig->adc.Init.DiscontinuousConvMode = DISABLE;
  // Dual regular-simultaneous with DMA: master and slave are both set to DMA circular (as in ST's
  // dual-mode examples); only the master's DMA stream is started, reading ADC12_CDR.
  // Overwrite on overrun so a late DMA can't stall conversions.
  adcChannelConfig->adc.Init.ConversionDataManagement = ADC_CONVERSIONDATA_DMA_CIRCULAR;
  adcChannelConfig->adc.Init.Overrun = ADC_OVR_DATA_OVERWRITTEN;
  adcChannelConfig->adc.Init.LeftBitShift = ADC_LEFTBITSHIFT_NONE;
  configureOversampling(&adcChannelConfig->adc.Init);
  if (HAL_ADC_Init(&adcChannelConfig->adc) != HAL_OK)
  {
    return ERR_ADC_INIT;
  }

  /** Configure Regular Channel
  */
  adcChannelConfig->channel.Channel = ADC_CHANNEL_0; // PA0_C (Q)
  adcChannelConfig->channel.Rank = ADC_REGULAR_RANK_1;
  adcChannelConfig->channel.SamplingTime = ADC_SAMPLETIME_1CYCLE_5;
  adcChannelConfig->channel.SingleDiff = ADC_SINGLE_ENDED;
  adcChannelConfig->channel.OffsetNumber = ADC_OFFSET_NONE;
  adcChannelConfig->channel.Offset = 0;
  adcChannelConfig->channel.OffsetSignedSaturation = DISABLE;
  if (HAL_ADC_ConfigChannel(&adcChannelConfig->adc, &adcChannelConfig->channel) != HAL_OK)
  {
    return ERR_ADC_INIT;
  }
  /* USER CODE BEGIN ADC2_Init 2 */

  /* USER CODE END ADC2_Init 2 */
  return OK;
}

// SAI2/3 kernel clock = PLL2P (49.152 MHz), configured by the CM7 (setup3).
// The BSP's default would stop and reprogram PLL2, which also clocks QSPI (CM7 XIP) and the ADC.
extern HAL_StatusTypeDef MX_SAI2_ClockConfig(SAI_HandleTypeDef *hsai, uint32_t SampleRate)
{
  (void)hsai;
  // Only the 48 kHz family (8/16/32/48/96k) is valid with this PLL2 setting
  if ((SampleRate == AUDIO_FREQUENCY_11K) || (SampleRate == AUDIO_FREQUENCY_22K) ||
      (SampleRate == AUDIO_FREQUENCY_44K)) {
    return HAL_ERROR;
  }
  // Select PLL2P as the source without touching PLL2. The CM7's PeriphCommonClock_Config sets
  // Sai1ClockSelection rather than Sai23ClockSelection, which leaves SAI2 on PLL1Q (50 MHz), so the
  // SAI would run 1.7% fast (32552 Hz instead of 32000).
  // __HAL_RCC_SAI23_CONFIG(RCC_SAI23CLKSOURCE_PLL2);
  return HAL_OK;
}
