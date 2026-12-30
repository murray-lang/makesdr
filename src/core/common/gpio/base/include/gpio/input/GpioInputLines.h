#pragma once
#include "gpio/base/GpioLines.h"
#include "config/struct/GpioInputLinesConfig.h"

class GpioInputLines : public GpioLines
{
public:
  GpioInputLines()
    : GpioLines(Direction::INPUT)
    , m_debounce(false)
    , m_activeHigh(true)
    , m_rotaryEncoder(false)
    , m_highLineFirst(false)
  {}
  GpioInputLines(GpioInputLines&&)  noexcept = default;

  ~GpioInputLines()override = default;

  GpioInputLines& operator=(GpioInputLines&&)  noexcept = default;


  [[nodiscard]] bool isDebounce() const { return m_debounce; }
  [[nodiscard]] bool isActiveHigh() const { return m_activeHigh; }
  [[nodiscard]] bool isRotaryEncoder() const { return m_rotaryEncoder; }
  // Whether a pair of lines was configured highest first, which the line mask can't tell. For an
  // encoder, the first is A: swapping them reverses its direction.
  [[nodiscard]] bool isHighLineFirst() const { return m_highLineFirst; }

  ResultCode configureLines(const Config::GpioInputLines::Fields& config);
protected:
  bool m_debounce;
  bool m_activeHigh;
  bool m_rotaryEncoder;
  bool m_highLineFirst;
};

#ifdef USE_ETL
#include <etl/vector.h>
using GpioInputLinesVector = etl::vector<GpioInputLines, MAX_DIGITAL_INPUT_HANDLERS>;
#else
#include <vector>
using GpioInputLinesVector = std::vector<GpioInputLines>;
#endif
