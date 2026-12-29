#pragma once

#include <cstdint>

#include <lvgl/lvgl.h>

#include <teensy41/display/ResistiveTouch.h>
#include <teensy41/display/TouchCalibration.h>

/**
 * LVGL on an ILI9341 with a resistive touch panel, as a 320x240 landscape display. Everything
 * here, and all of LVGL, is for one task only, with the scheduler running.
 */
namespace teensy41::lvgl {

constexpr int32_t WIDTH = 320;
constexpr int32_t HEIGHT = 240;

struct Config
{
  /** The fastest up to this. 105.6 MHz / 4 = 26.4 MHz; the next up is 35.2 MHz. */
  uint32_t spiClockHz = 26400000;
  /** For panels that scan their long side the other way, so that text would be in mirror writing. */
  bool mirrored = true;
  /** For panels with red and blue the other way round. */
  bool bgr = false;
  /** The picture turned by 180 degrees. */
  bool upsideDown = false;
  /** For when it isn't upside down. This is one particular panel's, from the display test: each
      needs its own. */
  display::TouchCalibration calibration = { 0.002627f, 0.092234f, -48.781090f,
                                            -0.070337f, 0.002963f, 259.609902f };
};

/** Resets the display, then initialises LVGL with the display and touch panel. Takes 0.7 s. */
bool start(const Config& config);

/** The ILI9341's ID: 0x9341. Something else means the wiring to or from the display is wrong,
    or just that it doesn't connect MISO. Not while LVGL is drawing. */
uint16_t readDisplayId();

/** Returns the actual rate. */
uint32_t setSpiClock(uint32_t hz);

void setUpsideDown(bool upsideDown);
void setCalibration(const display::TouchCalibration& calibration);

/** A touch that LVGL wasn't told about, for finding out why: too light, too short or unsteady. */
struct IgnoredTouch
{
  uint32_t readings;       ///< that were pressed hard enough
  uint16_t peakPressure;
};

/** True if there has been one since last called. */
bool takeIgnoredTouch(IgnoredTouch& ignored);

/** The panel itself, for calibrating it. Disable the input device first. */
display::ResistiveTouch& touch();
lv_indev_t* touchInput();

/**
 * Makes a slider easier to use with a finger: it can be grabbed from this many pixels outside, and
 * follows from the first touch. LVGL otherwise waits for 10 pixels of movement, then jumps.
 */
void makeFingerFriendly(lv_obj_t* pSlider, int32_t margin);

} // namespace teensy41::lvgl
