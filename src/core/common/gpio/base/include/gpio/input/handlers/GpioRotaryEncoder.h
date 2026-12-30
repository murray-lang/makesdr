#pragma once
#include "gpio/input/GpioLineEvent.h"
#include "gpio/input/GpioLineReader.h"
#include "gpio/input/handlers/GpioLineTransitionHandler.h"

class GpioRotaryEncoder : public GpioLineTransitionHandler
{
public:
  // activeHigh: whether both lines are low at a detent (true) or high, e.g. with pull-ups (false).
  GpioRotaryEncoder(GpioLineMask lineA, GpioLineMask lineB, bool activeHigh, GpioLineReader& reader);
  bool handleLineTransition(GpioLineMask mask, Timestamp timestamp, GpioLineEvent* pEvent) override;

  GpioRotaryEncoder(const GpioRotaryEncoder& other) = default;
  GpioRotaryEncoder(GpioRotaryEncoder&& other) noexcept = default;
  GpioRotaryEncoder& operator=(const GpioRotaryEncoder& other) ;
  GpioRotaryEncoder& operator=(GpioRotaryEncoder&& other) noexcept;

protected:
  [[nodiscard]] uint8_t getCurrentState() const;

private:
  GpioLineMask m_lineA;
  GpioLineMask m_lineB;
  bool m_activeHigh;
  uint8_t m_previousState;
  // Sum of the +/-1 quadrature steps since the encoder last rested at 00 (a detent).
  int8_t m_steps;
  GpioLineReader& m_reader;
};
