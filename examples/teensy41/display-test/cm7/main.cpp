/*
 * Teensy 4.1 display hardware test: LVGL on an ILI9341 with a bare resistive touch panel.
 *
 *   Display  SCK 13, MOSI 11, MISO 12, CS 10, D/C 9, RST 2. LED (backlight) to 3.3 V, through
 *              a resistor if the module hasn't one.
 *   Touch    Y+ 16 (A2), X- 17 (A3), X+ 4, Y- 5
 *   Console  LPUART6, pins 0/1, 115200
 *
 * The audio shield can stay on, with nothing in its SD card slot. The LED is on the SPI clock's
 * pin, so it flickers as the display is drawn.
 *
 * What to look for:
 *   colours    the bars match their names. Red and blue swapped, or mirror writing?
 *   position   the white frame touches all four edges, and the text isn't mirrored
 *              Both are settings in LvglPort's Config.
 *   touch      after calibrating (key c), the button and slider work, and the dot is under the
 *              finger. The console then prints the calibration, to put in the program.
 *   speed      key f times redrawing the whole screen, and keys 1 to 3 set the SPI clock. Specks
 *              or wrong colours mean it is too fast for the wiring.
 */
#include <cmath>

#include "FreeRTOS.h"
#include "task.h"

#include "board.h"
#include "fsl_debug_console.h"
#include "fsl_lpuart.h"

#include <teensy41/diagnostics/Diagnostics.h>
#include <teensy41/lvgl/LvglPort.h>

namespace port = teensy41::lvgl;
using teensy41::display::ResistiveTouch;
using teensy41::display::TouchCalibration;

namespace {

constexpr uint32_t REPORT_MS = 5000;
constexpr uint32_t UI_STACK_WORDS = 3072;

lv_obj_t* g_pTouchLabel = nullptr;
lv_obj_t* g_pCountLabel = nullptr;
lv_obj_t* g_pSlider = nullptr;
lv_obj_t* g_pDot = nullptr;
uint32_t g_presses = 0;
bool g_printTouch = false;
bool g_upsideDown = false;

void
createScreen()
{
  lv_obj_t* pScreen = lv_screen_active();
  lv_obj_set_style_bg_color(pScreen, lv_color_black(), 0);
  lv_obj_set_style_text_color(pScreen, lv_color_white(), 0);
  lv_obj_set_style_border_color(pScreen, lv_color_white(), 0);
  lv_obj_set_style_border_width(pScreen, 1, 0);
  lv_obj_set_scrollable(pScreen, false);

  struct Bar
  {
    const char* pName;
    uint32_t colour;
    uint32_t textColour;
  };
  static const Bar BARS[] = {
    { "RED", 0xFF0000, 0xFFFFFF }, { "GREEN", 0x00FF00, 0x000000 }, { "BLUE", 0x0000FF, 0xFFFFFF },
    { "WHITE", 0xFFFFFF, 0x000000 }, { "GREY", 0x808080, 0xFFFFFF },
  };
  constexpr int32_t BAR_WIDTH = 60;
  for (int32_t i = 0; i < 5; ++i) {
    lv_obj_t* pBar = lv_label_create(pScreen);
    lv_label_set_text(pBar, BARS[i].pName);
    lv_obj_set_size(pBar, BAR_WIDTH, 40);
    lv_obj_set_pos(pBar, 9 + i * BAR_WIDTH, 34);
    lv_obj_set_style_pad_top(pBar, 12, 0);
    lv_obj_set_style_text_align(pBar, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_set_style_bg_opa(pBar, LV_OPA_COVER, 0);
    lv_obj_set_style_bg_color(pBar, lv_color_hex(BARS[i].colour), 0);
    lv_obj_set_style_text_color(pBar, lv_color_hex(BARS[i].textColour), 0);
  }

  lv_obj_t* pTitle = lv_label_create(pScreen);
  lv_label_set_text(pTitle, "Top left");
  lv_obj_align(pTitle, LV_ALIGN_TOP_LEFT, 8, 8);

  g_pTouchLabel = lv_label_create(pScreen);
  lv_label_set_text(g_pTouchLabel, "Not touched");
  lv_obj_align(g_pTouchLabel, LV_ALIGN_TOP_RIGHT, -8, 8);

  lv_obj_t* pButton = lv_button_create(pScreen);
  lv_obj_set_size(pButton, 110, 44);
  lv_obj_align(pButton, LV_ALIGN_LEFT_MID, 9, 0);
  lv_obj_t* pButtonLabel = lv_label_create(pButton);
  lv_label_set_text(pButtonLabel, "Press me");
  lv_obj_center(pButtonLabel);
  g_pCountLabel = lv_label_create(pScreen);
  lv_label_set_text(g_pCountLabel, "0 presses");
  lv_obj_align(g_pCountLabel, LV_ALIGN_LEFT_MID, 135, 0);
  lv_obj_add_event_cb(pButton, [](lv_event_t*) {
    lv_label_set_text_fmt(g_pCountLabel, "%u presses", static_cast<unsigned>(++g_presses));
  }, LV_EVENT_CLICKED, nullptr);

  lv_obj_t* pSlider = g_pSlider = lv_slider_create(pScreen);
  lv_obj_set_size(pSlider, 220, 20);
  port::makeFingerFriendly(pSlider, 19);   // almost up to the button
  lv_obj_align(pSlider, LV_ALIGN_LEFT_MID, 20, 52);
  static lv_obj_t* s_pSliderLabel;
  s_pSliderLabel = lv_label_create(pScreen);
  lv_label_set_text(s_pSliderLabel, "0");
  lv_obj_align(s_pSliderLabel, LV_ALIGN_LEFT_MID, 264, 52);
  lv_obj_add_event_cb(pSlider, [](lv_event_t* pEvent) {
    const auto* pTarget = static_cast<const lv_obj_t*>(lv_event_get_target(pEvent));
    lv_label_set_text_fmt(s_pSliderLabel, "%d", static_cast<int>(lv_slider_get_value(pTarget)));
  }, LV_EVENT_VALUE_CHANGED, nullptr);

  // Something that always moves, to see that it is alive, and smooth
  lv_obj_t* pMover = lv_obj_create(pScreen);
  lv_obj_set_size(pMover, 24, 12);
  lv_obj_set_scrollable(pMover, false);
  lv_obj_set_pos(pMover, 9, 216);
  lv_obj_set_style_bg_color(pMover, lv_color_hex(0xFFA000), 0);
  lv_obj_set_style_border_width(pMover, 0, 0);
  lv_anim_t anim;
  lv_anim_init(&anim);
  lv_anim_set_var(&anim, pMover);
  lv_anim_set_values(&anim, 9, port::WIDTH - 9 - 24);
  lv_anim_set_duration(&anim, 2000);
  lv_anim_set_playback_duration(&anim, 2000);
  lv_anim_set_repeat_count(&anim, LV_ANIM_REPEAT_INFINITE);
  lv_anim_set_exec_cb(&anim, [](void* pObject, int32_t x) { lv_obj_set_x(static_cast<lv_obj_t*>(pObject), x); });
  lv_anim_start(&anim);

  g_pDot = lv_obj_create(lv_layer_top());
  lv_obj_set_size(g_pDot, 9, 9);
  lv_obj_set_style_radius(g_pDot, LV_RADIUS_CIRCLE, 0);
  lv_obj_set_style_bg_color(g_pDot, lv_color_hex(0xFFFF00), 0);
  lv_obj_set_style_border_width(g_pDot, 0, 0);
  lv_obj_set_clickable(g_pDot, false);
  lv_obj_set_hidden(g_pDot, true);
}

/** The dot under the finger, and the coordinates. */
void
showTouch()
{
  static bool s_wasPressed = false;
  static lv_point_t s_last = { -1, -1 };
  static lv_point_t s_first = { -1, -1 };
  static TickType_t s_start = 0;
  static uint32_t s_pressesBefore = 0;
  static uint16_t s_pressure = 0;
  static int32_t s_sliderBefore = 0;
  static uint16_t s_lightest = 0;
  static int32_t s_slider = 0;   // before LVGL last ran
  lv_indev_t* pInput = port::touchInput();
  const bool pressed = lv_indev_get_state(pInput) == LV_INDEV_STATE_PRESSED;
  lv_point_t point;
  lv_indev_get_point(pInput, &point);
  if (pressed && !s_wasPressed) {
    s_first = point;
    s_start = xTaskGetTickCount();
    s_pressesBefore = g_presses;
    s_sliderBefore = s_slider;
    s_pressure = 0;
    s_lightest = 4095;
  }
  if (pressed) {
    // Not counting where it has been lifted, but LVGL hasn't been told yet
    const uint16_t now = port::touch().lastPressure();
    s_pressure = LV_MAX(s_pressure, now);
    if (now >= 700) {
      s_lightest = LV_MIN(s_lightest, now);
    }
  }
  if (pressed && (!s_wasPressed || point.x != s_last.x || point.y != s_last.y)) {
    lv_label_set_text_fmt(g_pTouchLabel, "%d, %d", static_cast<int>(point.x), static_cast<int>(point.y));
    lv_obj_set_pos(g_pDot, point.x - 4, point.y - 4);
    lv_obj_set_hidden(g_pDot, false);
    s_last = point;
  }
  else if (!pressed && s_wasPressed) {
    lv_label_set_text(g_pTouchLabel, "Not touched");
    lv_obj_set_hidden(g_pDot, true);
    PRINTF("touch from %d, %d to %d, %d, %u ms, pressure %u to %u%s\r\n", static_cast<int>(s_first.x), static_cast<int>(s_first.y),
           static_cast<int>(s_last.x), static_cast<int>(s_last.y),
           static_cast<unsigned>((xTaskGetTickCount() - s_start) * portTICK_PERIOD_MS), static_cast<unsigned>(s_lightest),
           static_cast<unsigned>(s_pressure),
           g_presses != s_pressesBefore ? ", button clicked" : "");
    if (const int32_t slider = lv_slider_get_value(g_pSlider); slider != s_sliderBefore) {
      PRINTF("  slider from %d to %d\r\n", static_cast<int>(s_sliderBefore), static_cast<int>(slider));
    }
  }
  s_slider = lv_slider_get_value(g_pSlider);
  s_wasPressed = pressed;

  port::IgnoredTouch ignored{};
  if (port::takeIgnoredTouch(ignored)) {
    PRINTF("touch IGNORED: %u readings, pressure %u\r\n", static_cast<unsigned>(ignored.readings), ignored.peakPressure);
  }
}

/** Runs LVGL for a while, for when something other than the main loop is waiting. */
void
runLvgl(uint32_t ms)
{
  lv_timer_handler();
  teensy41::diagnostics::alive();
  vTaskDelay(pdMS_TO_TICKS(ms));
}

/**
 * Averages the readings while a target is held, letting brief dropouts pass. Shows what the panel
 * reads meanwhile. False if it hasn't worked after 30 s.
 */
bool
readTarget(TouchCalibration::Point& average, lv_obj_t* pStatus)
{
  constexpr uint32_t IGNORED = 5;      // while the finger settles
  constexpr uint32_t WANTED = 20;
  constexpr uint32_t MAX_MISSES = 20;  // running: it was lifted
  constexpr uint32_t POLL_MS = 15;
  constexpr uint32_t STATUS_POLLS = 10;
  constexpr uint32_t PRINT_POLLS = 100;
  constexpr uint32_t MAX_POLLS = 2000;
  float sumX = 0.0f;
  float sumY = 0.0f;
  uint32_t count = 0;
  uint32_t misses = 0;
  for (uint32_t poll = 0; count < IGNORED + WANTED; ++poll) {
    if (poll > MAX_POLLS) {
      return false;
    }
    ResistiveTouch::Reading reading{};
    if (port::touch().read(reading, count > 0)) {
      misses = 0;
      if (++count > IGNORED) {
        sumX += reading.x;
        sumY += reading.y;
      }
    }
    else if (++misses > MAX_MISSES) {
      sumX = sumY = 0.0f;
      count = 0;
    }
    if (poll % STATUS_POLLS == 0) {
      lv_label_set_text_fmt(pStatus, "x %u  y %u  pressure %u", reading.x, reading.y, port::touch().lastPressure());
    }
    if (poll % PRINT_POLLS == PRINT_POLLS - 1U) {
      PRINTF("  waiting: x %u y %u pressure %u, %u good readings\r\n", reading.x, reading.y,
             port::touch().lastPressure(), static_cast<unsigned>(count));
    }
    runLvgl(POLL_MS);
  }
  average = { sumX / WANTED, sumY / WANTED };
  return true;
}

void
waitForRelease()
{
  ResistiveTouch::Reading reading;
  for (uint32_t released = 0; released < 10;) {
    released = port::touch().read(reading) ? 0 : released + 1;
    runLvgl(15);
  }
}

/** As text: the SDK's PRINTF is built without floating point. */
void
printFloat(float value, const char* pAfter)
{
  const auto millionths = std::llround(std::fabs(value) * 1e6f);
  PRINTF("%s%u.%06uf%s", value < 0.0f ? "-" : "", static_cast<unsigned>(millionths / 1000000),
         static_cast<unsigned>(millionths % 1000000), pAfter);
}

/** Three crosses to work it out from, and a fourth to check it. */
void
calibrate()
{
  constexpr uint32_t TARGETS = 4;
  constexpr float MAX_ERROR = 8.0f;
  constexpr int32_t ARM = 10;
  static const TouchCalibration::Point SCREEN[TARGETS] = { { 30, 30 }, { 290, 120 }, { 100, 210 }, { 240, 40 } };

  lv_indev_enable(port::touchInput(), false);
  // Readings are matched with the screen the right way up, as LvglPort turns the result
  if (g_upsideDown) {
    port::setUpsideDown(false);
  }
  lv_obj_t* pPage = lv_obj_create(lv_layer_sys());
  lv_obj_set_size(pPage, port::WIDTH, port::HEIGHT);
  lv_obj_set_style_radius(pPage, 0, 0);
  lv_obj_set_style_border_width(pPage, 0, 0);
  lv_obj_set_style_pad_all(pPage, 0, 0);
  lv_obj_set_style_bg_color(pPage, lv_color_black(), 0);
  lv_obj_set_style_text_color(pPage, lv_color_white(), 0);
  lv_obj_t* pText = lv_label_create(pPage);
  lv_obj_set_style_text_align(pText, LV_TEXT_ALIGN_CENTER, 0);
  lv_obj_center(pText);
  lv_obj_t* pStatus = lv_label_create(pPage);
  lv_obj_align(pStatus, LV_ALIGN_CENTER, 0, 30);
  lv_obj_t* pLines[2];
  for (lv_obj_t*& pLine : pLines) {
    pLine = lv_obj_create(pPage);
    lv_obj_set_style_radius(pLine, 0, 0);
    lv_obj_set_style_border_width(pLine, 0, 0);
    lv_obj_set_style_bg_color(pLine, lv_color_hex(0xFFFF00), 0);
  }
  lv_obj_set_size(pLines[0], 2 * ARM + 1, 1);
  lv_obj_set_size(pLines[1], 1, 2 * ARM + 1);

  PRINTF("calibrating: hold each cross on the display until it says to lift\r\n");
  TouchCalibration::Point raw[TARGETS] = {};
  bool ok = true;
  waitForRelease();
  for (uint32_t i = 0; i < TARGETS && ok; ++i) {
    const auto x = static_cast<int32_t>(SCREEN[i].x);
    const auto y = static_cast<int32_t>(SCREEN[i].y);
    lv_label_set_text(pText, "Hold the centre of the cross");
    lv_obj_set_pos(pLines[0], x - ARM, y);
    lv_obj_set_pos(pLines[1], x, y - ARM);
    ok = readTarget(raw[i], pStatus);
    if (ok) {
      PRINTF("  %d, %d reads %d, %d\r\n", static_cast<int>(x), static_cast<int>(y), static_cast<int>(raw[i].x),
             static_cast<int>(raw[i].y));
      lv_label_set_text(pText, "Got it: lift your finger");
      lv_obj_set_hidden(pLines[0], true);
      lv_obj_set_hidden(pLines[1], true);
      waitForRelease();
      lv_obj_set_hidden(pLines[0], false);
      lv_obj_set_hidden(pLines[1], false);
    }
  }

  TouchCalibration result{};
  if (!ok) {
    PRINTF("no steady touch for 30 s: calibration abandoned\r\n");
  }
  else if (!TouchCalibration::fromPoints({ raw[0], raw[1], raw[2] }, { SCREEN[0], SCREEN[1], SCREEN[2] }, result)) {
    PRINTF("FAILED: the readings hardly change across the panel. Check the touch wiring.\r\n");
  }
  else {
    const auto check = result.apply(raw[3]);
    const float error = std::hypot(check.x - SCREEN[3].x, check.y - SCREEN[3].y);
    PRINTF("the fourth cross is out by %d pixels: %s\r\n", static_cast<int>(std::lround(error)),
           error <= MAX_ERROR ? "ok" : "NOT used, try again");
    if (error <= MAX_ERROR) {
      port::setCalibration(result);
      PRINTF("calibration = { ");
      printFloat(result.xx, ", ");
      printFloat(result.xy, ", ");
      printFloat(result.x0, ", ");
      printFloat(result.yx, ", ");
      printFloat(result.yy, ", ");
      printFloat(result.y0, " }\r\n");
    }
  }
  lv_obj_delete(pPage);
  if (g_upsideDown) {
    port::setUpsideDown(true);
  }
  lv_indev_enable(port::touchInput(), true);
}

void
timeFullRedraw()
{
  constexpr uint32_t COUNT = 20;
  const TickType_t start = xTaskGetTickCount();
  for (uint32_t i = 0; i < COUNT; ++i) {
    lv_obj_invalidate(lv_screen_active());
    lv_refr_now(nullptr);
  }
  const uint32_t ms = (xTaskGetTickCount() - start) * portTICK_PERIOD_MS;
  PRINTF("whole screen: %u.%u ms\r\n", static_cast<unsigned>(ms / COUNT), static_cast<unsigned>(ms % COUNT * 10U / COUNT));
}

void
setClock(uint32_t hz)
{
  const uint32_t actual = port::setSpiClock(hz);
  PRINTF("SPI clock %u kHz\r\n", static_cast<unsigned>(actual / 1000U));
  lv_obj_invalidate(lv_screen_active());
}

void
printHelp()
{
  PRINTF("keys: c calibrate touch | f time a full redraw | r turn by 180 degrees | t print raw touch readings\r\n"
         "      1 SPI at 17.6 MHz | 2 26.4 MHz | 3 35.2 MHz | h help\r\n");
}

void
handleKey(char key)
{
  switch (key) {
    case 'c': calibrate(); break;
    case 'f': timeFullRedraw(); break;
    case 'r':
      g_upsideDown = !g_upsideDown;
      port::setUpsideDown(g_upsideDown);
      break;
    case 't': g_printTouch = !g_printTouch; break;
    case '1': setClock(17600000); break;
    case '2': setClock(26400000); break;
    case '3': setClock(35200000); break;
    case 'h': printHelp(); break;
    default: break;
  }
}

void
printRawTouch()
{
  static TickType_t s_last = 0;
  if (xTaskGetTickCount() - s_last < pdMS_TO_TICKS(250)) {
    return;
  }
  s_last = xTaskGetTickCount();
  ResistiveTouch::Reading reading{};
  const bool touched = port::touch().read(reading);
  PRINTF("touch %s x %u y %u pressure %u\r\n", touched ? "yes" : "no ", reading.x, reading.y,
         port::touch().lastPressure());
}

void
uiTask(void*)
{
  const bool touchOk = port::start({});
  const uint16_t id = port::readDisplayId();
  PRINTF("display ID %x: %s\r\n", id, id == 0x9341 ? "ILI9341, ok" : "not an ILI9341's 9341. Check MISO, or carry on if there is a picture");
  PRINTF("touch ADC %s\r\n", touchOk ? "ok" : "calibration FAILED");
  createScreen();
  printHelp();

  TickType_t lastReport = xTaskGetTickCount();
  uint32_t reports = 0;
  for (;;) {
    teensy41::diagnostics::alive();
    lv_timer_handler();
    showTouch();
    if (g_printTouch) {
      printRawTouch();
    }
    if ((LPUART_GetStatusFlags(LPUART6) & kLPUART_RxDataRegFullFlag) != 0U) {
      handleKey(static_cast<char>(LPUART_ReadByte(LPUART6)));
    }
    if (xTaskGetTickCount() - lastReport >= pdMS_TO_TICKS(REPORT_MS)) {
      lastReport = xTaskGetTickCount();
      lv_mem_monitor_t memory;
      lv_mem_monitor(&memory);
      PRINTF("cpu %u%% | LVGL heap %u bytes used at most\r\n", static_cast<unsigned>(teensy41::diagnostics::takeCpuLoad()),
             static_cast<unsigned>(memory.max_used));
      if (++reports % 12 == 2) {
        teensy41::diagnostics::printMemory();
      }
    }
    vTaskDelay(pdMS_TO_TICKS(5));
  }
}

} // namespace

int
main()
{
  BOARD_InitHardware();
  PRINTF("\r\nteensy41 display test, build %s %s\r\n", __DATE__, __TIME__);
  xTaskCreate(uiTask, "ui", UI_STACK_WORDS, nullptr, 1, nullptr);
  static const char* const TASKS[] = { "ui", nullptr };
  teensy41::diagnostics::start(TASKS);
  vTaskStartScheduler();
  for (;;) {
  }
}
