#include "teensy41/lvgl/LvglPort.h"

#include <algorithm>

#include "FreeRTOS.h"
#include "task.h"

#include "board.h"

#include <teensy41/display/DisplaySpi.h>

namespace teensy41::lvgl {

namespace {

constexpr uint8_t CMD_READ_ID4 = 0xD3;

// LVGL draws into one of these while the other is being sent
constexpr uint32_t BUFFER_LINES = 20;   // 2 x 12.5 KB
constexpr uint32_t BUFFER_PIXELS = WIDTH * BUFFER_LINES;
static_assert(BUFFER_PIXELS <= display::DisplaySpi::MAX_PIXELS);
BOARD_OCRAM_BSS alignas(32) uint16_t g_buffers[2][BUFFER_PIXELS];

constexpr uint32_t TOUCH_PERIOD_MS = 5;
constexpr uint16_t TOUCH_NOTICED_PRESSURE = 300;   // too light to accept, but not nothing
constexpr int32_t TOUCH_AGREES_PIXELS = 24;   // or a fast drag wouldn't count

display::DisplaySpi g_spi;
display::ResistiveTouch g_touch;
display::TouchCalibration g_calibration;
lv_display_t* g_pDisplay = nullptr;
lv_indev_t* g_pTouchInput = nullptr;
bool g_mirrored = false;
bool g_bgr = false;
bool g_upsideDown = false;
IgnoredTouch g_unaccepted{};   // so far, in a touch still going on
IgnoredTouch g_ignored{};

uint32_t
tickMs()
{
  return static_cast<uint32_t>(xTaskGetTickCount()) * portTICK_PERIOD_MS;
}

void
delayMs(uint32_t ms)
{
  vTaskDelay(pdMS_TO_TICKS(ms));
}

void
sendCommand(lv_display_t*, const uint8_t* pCommand, size_t, const uint8_t* pParams, size_t count)
{
  g_spi.sendCommand(*pCommand, pParams, count);
}

void
sendPixels(lv_display_t*, const uint8_t* pCommand, size_t, uint8_t* pPixels, size_t bytes)
{
  g_spi.sendPixels(*pCommand, reinterpret_cast<const uint16_t*>(pPixels), bytes / sizeof(uint16_t));
}

/** LVGL then knows it has finished, so nothing calls lv_display_flush_ready(). */
void
waitForPixels(lv_display_t*)
{
  g_spi.waitForPixels();
}

lv_point_t
toScreen(const display::ResistiveTouch::Reading& reading)
{
  const auto point = g_calibration.apply({ static_cast<float>(reading.x), static_cast<float>(reading.y) });
  const int32_t x = std::clamp<int32_t>(static_cast<int32_t>(point.x), 0, WIDTH - 1);
  const int32_t y = std::clamp<int32_t>(static_cast<int32_t>(point.y), 0, HEIGHT - 1);
  return g_upsideDown ? lv_point_t{ WIDTH - 1 - x, HEIGHT - 1 - y } : lv_point_t{ x, y };
}

bool
agree(const lv_point_t& a, const lv_point_t& b)
{
  return LV_ABS(a.x - b.x) <= TOUCH_AGREES_PIXELS && LV_ABS(a.y - b.y) <= TOUCH_AGREES_PIXELS;
}

/** Keeps count of a touch that hasn't been accepted, until it ends. */
void
noteUnaccepted(bool read)
{
  const uint16_t pressure = g_touch.lastPressure();
  if (read || pressure >= TOUCH_NOTICED_PRESSURE) {
    g_unaccepted.readings += read ? 1U : 0U;
    g_unaccepted.peakPressure = std::max(g_unaccepted.peakPressure, pressure);
  }
  else if (g_unaccepted.peakPressure != 0) {
    g_ignored = g_unaccepted;
    g_unaccepted = {};
  }
}

/**
 * The start of a touch. The panel can read wrongly just as a finger lands, and LVGL gives the whole
 * touch to whatever is at its first position. So this waits for the position to settle, or if it
 * was only a quick tap, uses the last position that two readings agreed on. The quickest only get
 * one reading, which will do if it was firm.
 */
bool
readLanding(lv_point_t& point)
{
  constexpr uint32_t INTERVAL_MS = 2;
  constexpr uint32_t SETTLED = 7;            // readings that agree with the one before: 14 ms
  constexpr uint32_t MAX_READINGS = 20;
  constexpr uint16_t FIRM = 3500;
  bool found = false;
  bool firstIsFirm = false;
  lv_point_t previous{};
  for (uint32_t i = 0, agreed = 0; i < MAX_READINGS && agreed < SETTLED; ++i) {
    display::ResistiveTouch::Reading reading;
    const bool read = g_touch.read(reading, i > 0);
    noteUnaccepted(read);
    if (!read) {
      if (i == 1 && firstIsFirm) {
        point = previous;
        found = true;
      }
      break;
    }
    const lv_point_t latest = toScreen(reading);
    if (i > 0 && agree(latest, previous)) {
      ++agreed;
      point = latest;
      found = true;
    }
    else {
      agreed = 0;
    }
    firstIsFirm = i == 0 && reading.pressure >= FIRM;
    previous = latest;
    vTaskDelay(pdMS_TO_TICKS(INTERVAL_MS));
  }
  if (found) {
    g_unaccepted = {};
    g_ignored = {};
  }
  return found;
}

/** The touch ends when it has been missed a few times running, as contact can be patchy. */
void
readTouch(lv_indev_t*, lv_indev_data_t* pData)
{
  constexpr uint32_t MISSES_TO_RELEASE = 4;
  static lv_point_t s_point = { 0, 0 };      // the last that counted
  static lv_point_t s_previous = { 0, 0 };   // the last reading
  static bool s_pressed = false;
  static uint32_t s_misses = 0;

  if (!s_pressed) {
    lv_point_t point;
    if (readLanding(point)) {
      s_pressed = true;
      s_misses = 0;
      s_point = s_previous = point;
    }
  }
  else if (display::ResistiveTouch::Reading reading; g_touch.read(reading, true)) {
    const lv_point_t point = toScreen(reading);
    if (agree(point, s_previous)) {
      s_point = point;
    }
    s_previous = point;
    s_misses = 0;
  }
  else if (++s_misses >= MISSES_TO_RELEASE) {
    s_pressed = false;
  }
  pData->state = s_pressed ? LV_INDEV_STATE_PRESSED : LV_INDEV_STATE_RELEASED;
  pData->point = s_point;
}

/**
 * The controller is a portrait one: landscape is with its rows and columns swapped. Its Y is then
 * the screen's horizontal direction.
 */
void
applyOrientation()
{
  lv_lcd_generic_mipi_set_address_mode(g_pDisplay, g_upsideDown, g_upsideDown != g_mirrored, true, g_bgr);
}

} // namespace

bool
start(const Config& config)
{
  g_calibration = config.calibration;
  g_mirrored = config.mirrored;
  g_bgr = config.bgr;
  g_upsideDown = config.upsideDown;
  g_spi.start(config.spiClockHz);

  lv_init();
  lv_tick_set_cb(tickMs);
  lv_delay_set_cb(delayMs);

  g_pDisplay = lv_ili9341_create(WIDTH, HEIGHT, LV_LCD_FLAG_NONE, sendCommand, sendPixels);
  if (g_pDisplay == nullptr) {
    return false;
  }
  lv_display_set_flush_wait_cb(g_pDisplay, waitForPixels);
  lv_display_set_buffers(g_pDisplay, g_buffers[0], g_buffers[1], sizeof(g_buffers[0]), LV_DISPLAY_RENDER_MODE_PARTIAL);
  applyOrientation();

  const bool touchOk = g_touch.start();
  g_pTouchInput = lv_indev_create();
  lv_indev_set_type(g_pTouchInput, LV_INDEV_TYPE_POINTER);
  lv_indev_set_read_cb(g_pTouchInput, readTouch);
  lv_timer_set_period(lv_indev_get_read_timer(g_pTouchInput), TOUCH_PERIOD_MS);
  return touchOk;
}

uint16_t
readDisplayId()
{
  uint8_t data[4] = {};   // a dummy byte, 0x00, then the ID
  g_spi.readRegister(CMD_READ_ID4, data, sizeof(data));
  return static_cast<uint16_t>((data[2] << 8) | data[3]);
}

uint32_t
setSpiClock(uint32_t hz)
{
  return g_spi.setClock(hz);
}

void
setUpsideDown(bool upsideDown)
{
  g_upsideDown = upsideDown;
  applyOrientation();
  lv_obj_invalidate(lv_screen_active());
}

void
setCalibration(const display::TouchCalibration& calibration)
{
  g_calibration = calibration;
}

bool
takeIgnoredTouch(IgnoredTouch& ignored)
{
  ignored = g_ignored;
  g_ignored = {};
  return ignored.peakPressure != 0;
}

display::ResistiveTouch&
touch()
{
  return g_touch;
}

lv_indev_t*
touchInput()
{
  return g_pTouchInput;
}

void
makeFingerFriendly(lv_obj_t* pSlider, int32_t margin)
{
  lv_obj_set_ext_click_area(pSlider, margin);
  // The limit belongs to the touch input. It is only changed for this slider's touches, so that
  // an unsteady tap elsewhere doesn't become a scroll.
  lv_obj_add_event_cb(pSlider, [](lv_event_t*) {
    lv_indev_set_scroll_limit(g_pTouchInput, 0);
  }, LV_EVENT_PRESSED, nullptr);
  const lv_event_cb_t restore = [](lv_event_t*) {
    lv_indev_set_scroll_limit(g_pTouchInput, LV_INDEV_DEF_SCROLL_LIMIT);
  };
  lv_obj_add_event_cb(pSlider, restore, LV_EVENT_RELEASED, nullptr);
  lv_obj_add_event_cb(pSlider, restore, LV_EVENT_PRESS_LOST, nullptr);
}

} // namespace teensy41::lvgl
