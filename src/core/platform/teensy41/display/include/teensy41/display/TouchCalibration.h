#pragma once

#include <cmath>
#include <cstdint>

namespace teensy41::display {

/**
 * Turns a touch panel's readings into pixels: x = xx * rawX + xy * rawY + x0, and y likewise.
 * That covers any scale, offset, mirroring, swapped axes and slight rotation.
 */
struct TouchCalibration
{
  float xx, xy, x0;
  float yx, yy, y0;

  struct Point
  {
    float x;
    float y;
  };

  [[nodiscard]] constexpr Point apply(Point raw) const
  {
    return { xx * raw.x + xy * raw.y + x0, yx * raw.x + yy * raw.y + y0 };
  }

  /** From the readings at three places on the screen. False if they are (nearly) in a line. */
  static bool fromPoints(const Point (&raw)[3], const Point (&screen)[3], TouchCalibration& result)
  {
    const float ax = raw[1].x - raw[0].x;
    const float ay = raw[1].y - raw[0].y;
    const float bx = raw[2].x - raw[0].x;
    const float by = raw[2].y - raw[0].y;
    const float det = ax * by - bx * ay;     // twice the triangle's area, in readings
    if (std::fabs(det) < 100000.0f) {
      return false;
    }
    const auto solve = [&](float s0, float s1, float s2, float& kx, float& ky, float& k0) {
      kx = ((s1 - s0) * by - (s2 - s0) * ay) / det;
      ky = ((s2 - s0) * ax - (s1 - s0) * bx) / det;
      k0 = s0 - kx * raw[0].x - ky * raw[0].y;
    };
    solve(screen[0].x, screen[1].x, screen[2].x, result.xx, result.xy, result.x0);
    solve(screen[0].y, screen[1].y, screen[2].y, result.yx, result.yy, result.y0);
    return true;
  }
};

} // namespace teensy41::display
