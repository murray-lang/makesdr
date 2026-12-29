#pragma once

#include <cstdint>

namespace teensy41::display {

/**
 * A bare 4-wire resistive touch panel, on the pins of BOARD_InitTouchPins(). Two resistive
 * sheets touch where pressed: with a voltage across one of them, the other picks up how far
 * along it that is.
 */
class ResistiveTouch
{
public:
  struct Reading
  {
    uint16_t x;          ///< 0 to 4095 along each sheet
    uint16_t y;
    uint16_t pressure;   ///< 0 = not touched, to nearly 4095 = firmly, wherever it is
  };

  /** False if the ADC can't calibrate itself. */
  bool start();

  /**
   * Takes about 0.05 ms, or 0.3 to 1.5 ms if touched, the longest if lightly. False if not touched, or it has just changed.
   * held: it was touched last time. A lighter touch then still counts, as a finger that is dragged
   * presses unevenly.
   */
  bool read(Reading& reading, bool held = false);

  /** What the last read() saw, touched or not, for finding wiring faults. */
  [[nodiscard]] uint16_t lastPressure() const { return m_lastPressure; }

private:
  uint16_t measurePressure();
  static uint16_t measureX();
  static uint16_t measureY();

  uint16_t m_lastPressure = 0;
};

} // namespace teensy41::display
