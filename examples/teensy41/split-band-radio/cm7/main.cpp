/*
 * Teensy 4.1 radio: the split band, dual pipeline radio of the Linux examples.
 *
 *   FunCube Pro+ on the USB host port, plugged in directly (not through a hub), before or
 *     after starting: 192 kHz I/Q.
 *   Audio shield plugged onto the Teensy: headphones.
 *   Display: ILI9341, SPI, 320x240, with a bare resistive touch panel. See the display-test
 *     example for its wiring and for calibrating it. The radio runs without it too.
 *   Two rotary encoders with press switches, each pin's other side to ground:
 *     1: SW 28, A/B 26/27  tunes the pipeline in focus, or the FunCube while pressed
 *     2: SW 31, A/B 29/30  volume
 *   Console on LPUART6, pins 0/1, 115200: does more than the display does. See ConsoleClient.
 *
 * Every five seconds it prints:
 *   cpu      all CPU time used, including USB and interrupts
 *   lost     1 ms USB packets the bus failed to deliver (each retune costs one or two)
 *   overrun  I/Q frames dropped because the DSP was late
 *   under/drop  times the audio queue ran dry / frames dropped because it was full
 *   S        signal in pipeline A's IF filter, dBFS, and its AGC's gain
 *   peak     strongest signal in the FunCube's 192 kHz, dBFS, and its frequency
 *
 * The LED toggles while running. If something goes wrong, see teensy41/diagnostics.
 */
#include <algorithm>
#include <cstring>

#include "FreeRTOS.h"
#include "task.h"

#include "board.h"
#include "fsl_debug_console.h"
#include "pin_mux.h"
#include "teensy41/diagnostics/Diagnostics.h"

#include <tinyusb/host/usb_host.h>

#include <audio/SaiAudioOutput.h>
#include <gpio/service/Gpio.h>
#include <iq/source/UsbAudioIqSource.h>
#include <radios/iq/SplitBandDualIqRadio.h>
#include <settings/model/meta/band/mostBandCategories.h>
#include <settings/model/meta/mode/basicModes.h>
#include <teensy41/gpio/GpioInputs.h>
#include <teensy41/lvgl/LvglPort.h>
#include <ui/lvgl/RadioDisplay.h>

#include "ConsoleClient.h"
#include "radioConfig.h"

namespace {

constexpr uint32_t REPORT_MS = 5000;
constexpr uint32_t MAX_WAIT_MS = 10;      // for messages, so that keys are noticed
constexpr int32_t SLIDER_MARGIN = 12;     // pixels
constexpr float VOLUME_STEP = 0.05f;      // per click of its encoder

BOARD_OCRAM_BSS SplitBandDualIqRxTxSettings::Cache g_bandSettingsCache;

/** What the radio starts with. The rest comes from the band's defaults. */
void
initialiseSettings(SplitBandDualIqRxTxSettings& settings)
{
  auto& body = settings.body();
  body.has_active_bands = true;
  auto& bands = body.active_bands;
  bands.focus_band = makesdr_SplitBandId_SPLIT_BAND_ONE;
  bands.has_focus_band_id = true;
  bands.focus_band_id = makesdr_SplitBandId_SPLIT_BAND_ONE;
  bands.has_rx_band_id = true;
  bands.rx_band_id = makesdr_SplitBandId_SPLIT_BAND_ONE;
  bands.has_tx_band_id = true;
  bands.tx_band_id = makesdr_SplitBandId_SPLIT_BAND_ONE;
  bands.has_is_split = true;
  bands.is_split = false;
  const char* const names[] = { "MW", "40m" };
  makesdr_RxTxDualIqBandSettingsPb* const pBands[] = { &bands.band_1, &bands.band_2 };
  bands.has_band_1 = true;
  bands.has_band_2 = true;
  for (uint32_t i = 0; i < 2; ++i) {
    makesdr_RxTxDualIqBandSettingsPb& band = *pBands[i];
    band.which_band_or_request = makesdr_RxTxDualIqBandSettingsPb_band_request_tag;
    strncpy(band.band_or_request.band_request, names[i], sizeof(band.band_or_request.band_request) - 1);
    band.has_rf = true;
    band.rf.has_gain = true;        // LNA on
    band.has_if_ = true;
    band.if_.has_bandwidth = true;
    band.if_.bandwidth = 200000;
    band.if_.has_gain = true;
    band.if_.gain.value = 0.0f;
    band.has_focus_pipeline_id = true;
    band.focus_pipeline_id = makesdr_PipelineId_PIPELINE_A;
    band.has_is_multi_pipeline = true;
    band.is_multi_pipeline = false;
    band.has_pipeline_a = true;
    band.pipeline_a.has_agc_speed = true;
    band.pipeline_a.agc_speed = makesdr_AgcSpeed_AGC_MEDIUM;
    band.has_pipeline_b = true;
    band.pipeline_b.has_agc_speed = true;
    band.pipeline_b.agc_speed = makesdr_AgcSpeed_AGC_MEDIUM;
  }
  body.has_receiver = true;
  body.receiver.has_af = true;
  body.receiver.af.has_volume = true;
  body.receiver.af.volume.value = 0.5f;
  body.receiver.af.volume.coarse_delta = VOLUME_STEP;
}

bool
startRadio()
{
  // In a function, not globals: the pipelines copy global window functions, which might not
  // have been initialised before them.
  BOARD_OCRAM_BSS static BandCategoryList s_bands(mostBandCategories);
  static ModeList s_modes(basicModes);
  BOARD_OCRAM_BSS static SplitBandDualIqRxTxRadio s_radio(s_bands, s_modes, g_bandSettingsCache);
  BOARD_OCRAM_BSS static SplitBandDualIqRxTxSettings s_settings;

  ResultCode rc = s_radio.configure(radioConfig());
  if (rc != ResultCode::OK) {
    PRINTF("radio configure failed (code %d)\r\n", static_cast<int>(rc));
    return false;
  }
  initialiseSettings(s_settings);
  s_radio.setSettings(s_settings);
  rc = s_radio.start();
  if (rc != ResultCode::OK) {
    PRINTF("radio start failed (code %d): is the audio shield plugged in?\r\n", static_cast<int>(rc));
    return false;
  }
  gpioInputsStart();
  return true;
}

void
report(const ConsoleClient& client)
{
  const UsbAudioIqSource* pSource = UsbAudioIqSource::active();
  const SaiAudioOutput* pOutput = SaiAudioOutput::active();
  const uint32_t load = teensy41::diagnostics::takeCpuLoad();
  if (pSource == nullptr || pOutput == nullptr) {
    return;
  }
  if (!pSource->isStreaming()) {
    PRINTF("cpu %u%% | no I/Q: plug the FunCube in\r\n", (unsigned)load);
    return;
  }
  PRINTF("cpu %u%% | lost %u overrun %u | under %u drop %u | ", (unsigned)load, (unsigned)pSource->lostPackets(),
         (unsigned)pSource->overrunFrames(), (unsigned)pOutput->underruns(), (unsigned)pOutput->droppedFrames());
  client.printSignal();
  PRINTF("\r\n");
}

/** The radio's screen, empty until the radio's client gets the settings. */
void
startDisplay(RadioDisplay& display)
{
  if (!teensy41::lvgl::start({})) {
    PRINTF("touch ADC calibration FAILED\r\n");
  }
  display.start();
  lv_obj_tree_walk(lv_screen_active(), [](lv_obj_t* pObject, void*) {
    if (lv_obj_check_type(pObject, &lv_slider_class)) {
      teensy41::lvgl::makeFingerFriendly(pObject, SLIDER_MARGIN);
    }
    return LV_OBJ_TREE_WALK_NEXT;
  }, nullptr);
}

/** Starts the radio, which has tasks of its own, then becomes its client and runs the display. */
void
clientTask(void*)
{
  const bool started = startRadio();
  PRINTF("radio %s\r\n", started ? "started" : "NOT started");

  static RadioDisplay s_display;
  BOARD_OCRAM_BSS static ConsoleClient s_client(s_display);
  startDisplay(s_display);
  if (started) {
    const ResultCode rc = s_client.start();
    if (rc != ResultCode::OK) {
      PRINTF("client start failed (code %d)\r\n", static_cast<int>(rc));
    }
  }
  TickType_t lastReport = xTaskGetTickCount();
  uint32_t reports = 0;
  for (;;) {
    teensy41::diagnostics::alive();
    const uint32_t waitMs = std::clamp<uint32_t>(lv_timer_handler(), 1U, MAX_WAIT_MS);
    if (started) {
      s_client.run(waitMs);
    }
    else {
      vTaskDelay(pdMS_TO_TICKS(waitMs));
    }
    if (xTaskGetTickCount() - lastReport >= pdMS_TO_TICKS(REPORT_MS)) {
      lastReport = xTaskGetTickCount();
      BOARD_LedToggle();
      if (started) {
        report(s_client);
      }
      if (++reports % 12 == 2) {
        teensy41::diagnostics::printMemory();
      }
    }
  }
}

} // namespace

void
gpioInputCallback(GpioLineMask line)
{
  Gpio::getInstance().handlePinTransition(line, now());
}

int
main()
{
  BOARD_InitHardware();
  BOARD_InitCodecI2cPins();
  BOARD_InitSai1Pins();
  PRINTF("\r\nteensy41 split band radio, build %s %s\r\n", __DATE__, __TIME__);
  PRINTF("USB host init: %s\r\n", USB_Host_Init() ? "ok" : "FAILED");

  xTaskCreate(clientTask, "client", 4096, nullptr, 1, nullptr);
  static const char* const TASKS[] = { "client", "RadioTransport", "USBIQ", "USB Host", "gpio", nullptr };
  teensy41::diagnostics::start(TASKS);
  vTaskStartScheduler();
  for (;;) {
  }
}
