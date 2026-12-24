
#include "stm32h745i/config.h"
#include "stm32h745i/mpu_config.h"
#include "stm32h745i/app/support/safe_printf.h"
#include "stm32h745i/drivers/bsp/disco/stm32h745i_discovery.h"

#include <radios/iq/SingleIqRxRadio.h>
#include <settings/model/radio/iq/SingleIqRxSettings.h>

// #include <settings/model/meta/band/mostBandCategories.h>
#include <settings/model/meta/band/shortwaveBandCategories.h>
#include <settings/model/meta/mode/basicModes.h>
#include <test/settings/testRadioSettings.h>

#include "IqSink/MyIqSink.h"
#include <audio/SaiAudio.h>
#include <iq/source/AdcIqSource.h>
// #include <stm32h745i/setup/AdcConfig.h>

#include "config/radioConfig.h"
#include "tinyusb/host/usb_host.h"

#include <storage/FatFsStorage.h>
#include <storage/FatFsFileStore.h>
#include <settings/persist/SettingsPersisterT.h>

// #include "audio/audioLoopbackTask.h" // Out of the build: see single-iq-rx.cmake

BandCategoryList bandsByCategory(shortwaveBandCategories);
ModeList modeList(basicModes);
SingleIqRxSettings::Cache bandSettingsCache;

//
//
SingleIqRxSettings settings(testRadioSettingsPayloadPb, true);
//
Gpio& gpio = Gpio::getInstance();


#ifdef __cplusplus
extern "C" {
#endif

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
  uint32_t ticks = HAL_GetTick();
  // if (GPIO_Pin == Digital_Input_4_Pin) BSP_LED_Toggle(LED_GREEN);
  // if (GPIO_Pin == Digital_Input_8_Pin) BSP_LED_Toggle(LED_RED);
  gpio.handlePinTransition(GPIO_Pin, ticks);
}

// void OTG_FS_IRQHandler(void) {
//   // BSP_LED_Toggle(LED_RED);
//   tuh_int_handler(BOARD_TUH_RHPORT, true);  // or hcd_int_handler()
// }

#ifdef __cplusplus
}
#endif

// ADC IQ arrives by DMA: AdcIqSource registers its own HAL ADC callbacks, so none are defined here.

static void prvRadioTask( void *pvParameters );

// Radio settings persisted on the eMMC: saved a few seconds after they stop
// changing, and loaded at startup.
using SettingsPersister = SettingsPersisterT<
  SingleIqRxSettings, FatFsFileStore, &makesdr_SingleIqRxSettingsPayloadPb_msg>;

static void scrubTransientSettings(SingleIqRxSettings::Payload& payload)
{
  // Never come up transmitting.
  payload.body.has_ptt = false;
  payload.body.ptt = false;
}

static SettingsPersister::Options persisterOptions()
{
  SettingsPersister::Options options;
  options.fileName = "settings.binpb";
  options.quietMs = 3000;
  options.maxDelayMs = 30000;
  options.scrub = scrubTransientSettings;
  return options;
}

static SettingsPersister settingsPersister(persisterOptions());

static void saveBuiltInSettings()
{
  SettingsSaveResult result = settingsPersister.save(settings.payload());
  if (result != SettingsSaveResult::OK) {
    SAFE_PRINTF("[CM4]\t Saving built-in settings failed: %d\r\n", static_cast<int>(result));
  }
}

// Replace the built-in settings with those saved on the eMMC. If there are
// none (or they're unreadable), save the built-in ones.
static void loadSettings()
{
  StorageResult src = Storage_Init();
  if (src != STORAGE_OK) {
    SAFE_PRINTF("[CM4]\t Storage_Init() failed: %d. Using built-in settings\r\n", static_cast<int>(src));
    return;
  }

  switch (settingsPersister.load(settings.payload())) {
    case SettingsLoadResult::OK:
      SAFE_PRINTF("[CM4]\t Loaded saved settings\r\n");
      break;
    case SettingsLoadResult::NOT_FOUND:
      SAFE_PRINTF("[CM4]\t No saved settings. Saving built-in settings\r\n");
      saveBuiltInSettings();
      break;
    case SettingsLoadResult::INVALID:
      SAFE_PRINTF("[CM4]\t Saved settings are invalid. Replacing them with built-in settings\r\n");
      saveBuiltInSettings();
      break;
    case SettingsLoadResult::UNAVAILABLE:
      SAFE_PRINTF("[CM4]\t Reading saved settings failed. Using built-in settings\r\n");
      break;
  }
}

extern "C" int main()
{
  BSP_LED_Init(LED_GREEN);
  BSP_LED_Init(LED_RED);

  HAL_StatusTypeDef halRc = HAL_Init();
  if (halRc != HAL_OK) {
    Error_Handler();
  }
  MPU_Config_Shared();

  /*HW semaphore Clock enable*/
  __HAL_RCC_HSEM_CLK_ENABLE();

  /* Activate HSEM notification for Cortex-M4*/
  HAL_HSEM_ActivateNotification(__HAL_HSEM_SEMID_TO_MASK(HSEM_ID_0));

  /*
    Domain D2 goes to STOP mode (Cortex-M4 in deep-sleep)
  */
  HAL_PWREx_ClearPendingEvent();
  HAL_PWREx_EnterSTOPMode(PWR_MAINREGULATOR_ON, PWR_STOPENTRY_WFE, PWR_D2_DOMAIN);


  /* Clear HSEM flag */
  __HAL_HSEM_CLEAR_FLAG(__HAL_HSEM_SEMID_TO_MASK(HSEM_ID_0));
  SystemCoreClockUpdate();
  // HAL_Init() set SysTick for the 64 MHz reset clock; the CM7 has since raised it
  // to 200 MHz, so re-time the HAL tick or every pre-scheduler HAL_Delay() runs ~3x
  // short. (FreeRTOS reprograms SysTick itself when the scheduler starts.)
  HAL_InitTick(uwTickPrio);

  UART_Config();  /* USART3 on PB10/PB11 - no conflict with USB on PA11/PA12 */
  SAFE_PRINTF("[CM4]\t UART_Config() returned\r\n");
  // uint32_t vtor = SCB->VTOR;
  // uint32_t* vectors = (uint32_t*)vtor;
  // uint32_t exti3_vector = vectors[16 + EXTI3_IRQn];

  MX_GPIO_Init();
  // HAL_GPIO_WritePin(USB_OTG_Power_GPIO_Port, USB_OTG_Power_Pin, GPIO_PIN_SET);
  MX_DMA_Init();
  MX_FMC_Init();
  // MX_SAI1_Init();
  // MX_I2C4_Init(); //BSP initialises this
  USB_Host_Init();


  SAFE_PRINTF("[CM4]\tCalling xTaskCreate()\r\n");
  // 1536 words: peak use measured at ~3.2 KB (-O0, decoding the saved settings). Re-measure
  // if startup work grows (e.g. parsing a JSON config).
  BaseType_t taskRc = xTaskCreate( prvRadioTask, "RX", 1536, nullptr, tskIDLE_PRIORITY, nullptr );
  // BaseType_t taskRc = xTaskCreate( vAudioLoopbackTask, "RX", 3072, nullptr, configMAX_PRIORITIES - 2, nullptr );
  if (taskRc == pdPASS) {
    SAFE_PRINTF("[CM4]\txTaskCreate() succeeded\r\n");
  } else {
    SAFE_PRINTF("[CM4]\txTaskCreate() returned: %ld\r\n", taskRc);
  }

  vTaskStartScheduler();
  while (1) {
    // HAL_Delay(1000);
  }

}

// Prints how well the CM4 is keeping up. The load is of all tasks but the idle one. Interrupts that
// arrive while idle aren't in it: the ADC's and SAI's take perhaps 2%.
static void reportLoad()
{
  static uint32_t s_lastTotal = 0;
  static uint32_t s_lastIdle = 0;
  const uint32_t total = portGET_RUN_TIME_COUNTER_VALUE();
  const auto idle = static_cast<uint32_t>(ulTaskGetIdleRunTimeCounter());
  const uint32_t elapsed = total - s_lastTotal;
  const uint32_t idled = idle - s_lastIdle;
  s_lastTotal = total;
  s_lastIdle = idle;
  const uint32_t load = (elapsed == 0 || idled > elapsed) ? 0 : 100U - static_cast<uint32_t>(100ULL * idled / elapsed);

  const AdcIqSource* pIq = AdcIqSource::active();
  const SaiAudio* pAudio = SaiAudio::active();
  const TaskHandle_t iqTask = xTaskGetHandle("ADCIQ");
  SAFE_PRINTF("[CM4]\t cpu %lu%%; I/Q dropped %lu, ADC errors %lu; audio dropped %lu, underruns %lu; "
              "unused I/Q stack %lu words\r\n",
              load,
              pIq != nullptr ? pIq->droppedSamples() : 0UL,
              pIq != nullptr ? pIq->adcErrors() : 0UL,
              pAudio != nullptr ? pAudio->droppedOutputFrames() : 0UL,
              pAudio != nullptr ? pAudio->outputUnderruns() : 0UL,
              iqTask != nullptr ? static_cast<unsigned long>(uxTaskGetStackHighWaterMark(iqTask)) : 0UL);
}

static void prvRadioTask( void *pvParameters )
{
  static SingleIqRxRadio radio(bandsByCategory, modeList, bandSettingsCache);
  SAFE_PRINTF("[CM4]\t In prvRadioTask()\r\n");
  ResultCode rc = radio.configure(radioConfig());
  if (rc != ResultCode::OK) {
    SAFE_PRINTF("[CM4]\t radio.configure() returned %d\r\n", static_cast<int>(rc));
  } else {
    SAFE_PRINTF("[CM4]\t radio.configure() successful\r\n");
  }

  loadSettings();
  radio.setSettings(settings);

  rc = radio.start();
  if (rc != ResultCode::OK) {
    radio.stop();
    SAFE_PRINTF("[CM4]\t radio.start() returned %d\r\n", static_cast<int>(rc));
  } else {
    SAFE_PRINTF("[CM4]\t radio.start() successful\r\n");
    // After start(), so the settings applied at startup don't count as a change.
    radio.setSettingsObserver(&settingsPersister);
    // Lowest priority: saving only needs spare CPU, and the eMMC write blocks.
    if (!settingsPersister.start(768, tskIDLE_PRIORITY, "SettingsSave")) {
      SAFE_PRINTF("[CM4]\t Starting the settings save thread failed\r\n");
    }
  }

  TickType_t xLastWakeTime = xTaskGetTickCount();
  const TickType_t xFrequency = pdMS_TO_TICKS(5000);
  while (1) {
    // vTaskDelay(pdMS_TO_TICKS(1000)); // Sleep to avoid wasting CPU
    // if (rc == ResultCode::OK) {
    //   int64_t& centerFrequency = radioSettings.body().active_bands.band_1.pipeline_a.base.rf.centre_frequency.value;
    //   SAFE_PRINTF("[CM4]\t Centre frequency %ld\r\n", static_cast<int32_t>(centerFrequency));
    // }
    // BSP_LED_Toggle(LED_GREEN);
    //if (rc == ResultCode::OK) {
    // tuh_task_ext(xFrequency, false);
    // tuh_task();
    // }


    // Wait for next cycle
    vTaskDelayUntil(&xLastWakeTime, xFrequency);
    reportLoad();
  }
}

// void vApplicationMallocFailedHook( void )
// {
//   /* Total heap exhaustion or memory fragmentation occurred */
//
//   /* 1. Disable interrupts to stabilize the system */
//   __disable_irq();
//
//   /* 2. Force a breakpoint for debugging, or log the failure */
//   // printf("Error: pvPortMalloc failed due to insufficient heap!\n");
//   BSP_LED_On(LED_RED);
//   /* 3. Enter a safe state / infinite loop or trigger a system reset */
//   while( 1 )
//   {
//     // Blink an error LED or wait for a watchdog reset
//
//   }
// }

void vApplicationStackOverflowHook( TaskHandle_t xTask, char *pcTaskName )
{
  /* The task specified by xTask has exceeded its stack size */

  /* 1. Prevent context switching and disable interrupts */
  // __disable_irq();

  /* 2. Extract the name of the culprit task (pcTaskName contains this string) */
  (void) xTask;       /* Avoid compiler warning if unused */
  // (void) pcTaskName;  /* Avoid compiler warning if unused */

  // SAFE_PRINTF("Stack overflow detected: %s\r\n", pcTaskName);
  BSP_LED_On(LED_RED);

  /* 3. Enter a safe state, signal a fault condition, or force a reset */
  while( 1 )
  {
    /* Turn on a red fault LED or wait for a watchdog reset */
  }
}
