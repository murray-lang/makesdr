#include "gpio/input/GpioLineReader.h"
#include "gpio/input/handlers/GpioRotaryEncoder.h"

// #include <stm32h745i/app/support/safe_printf.h>

GpioRotaryEncoder::GpioRotaryEncoder(GpioLineMask lineA, GpioLineMask lineB, bool activeHigh, GpioLineReader& reader)
  : m_lineA(lineA)
  , m_lineB(lineB)
  , m_activeHigh(activeHigh)
  , m_previousState(0)
  , m_steps(0)
  , m_reader(reader)
{
}

GpioRotaryEncoder&
GpioRotaryEncoder::operator=(const GpioRotaryEncoder& other)
{
  if (this != &other) {
    m_lineA = other.m_lineA;
    m_lineB = other.m_lineB;
    m_activeHigh = other.m_activeHigh;
    m_previousState = 0;
    m_steps = 0;
    m_reader = other.m_reader;
  }
  return *this;
}

GpioRotaryEncoder&
GpioRotaryEncoder::operator=(GpioRotaryEncoder&& other) noexcept
{
  m_lineA = other.m_lineA;
  m_lineB = other.m_lineB;
  m_activeHigh = other.m_activeHigh;
  m_previousState = 0;
  m_steps = 0;
  m_reader = other.m_reader;
  return *this;
}

bool
GpioRotaryEncoder::handleLineTransition(GpioLineMask mask, Timestamp timestamp, GpioLineEvent* pEvent)
{
  // Quadrature step for each (previous state << 2 | current state): +1 clockwise, -1
  // counter-clockwise, 0 for no change or an invalid jump of two states (a missed edge).
  static constexpr int8_t STEP[16] = {
     0, +1, -1,  0,
    -1,  0,  0, +1,
    +1,  0,  0, -1,
     0, -1, +1,  0,
  };

  if ((mask != m_lineA) && (mask != m_lineB)) {
    return false;
  }
  const uint8_t currentState = getCurrentState();
  if (currentState == m_previousState) {
    return false;
  }
  m_steps = static_cast<int8_t>(m_steps + STEP[(m_previousState << 2) | currentState]);
  m_previousState = currentState;
  if (currentState != 0b00) {
    return false;
  }

  // Back at a detent. A full click is four steps in one direction. Contact bounce adds steps that
  // cancel out (00 -> 10 -> 00 sums to 0), and a missed edge still leaves two, so decide on the
  // sum over the whole cycle rather than on the last transition.
  const int8_t steps = m_steps;
  m_steps = 0;
  if (steps >= 2 || steps <= -2) {
    pEvent->mask = mask;
    pEvent->timestamp = timestamp;
    pEvent->value = (steps > 0) ? 1 : -1;
    return true;
  }
  return false;
}

uint8_t
GpioRotaryEncoder::getCurrentState() const
{
  GpioLineValue chA;
  GpioLineValue chB;
  m_reader(m_lineA, &chA);
  m_reader(m_lineB, &chB);

  const uint8_t state = static_cast<uint8_t>((chA << 1) | chB);
  return m_activeHigh ? state : state ^ 0b11;
}
