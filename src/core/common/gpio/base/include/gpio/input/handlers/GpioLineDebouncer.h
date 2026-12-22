#pragma once
#include "gpio/input/GpioLineEvent.h"
#include "GpioLineTransitionHandler.h"
#include "gpio/input/GpioLineReader.h"
#include <time/Timestamp.h>

class GpioLineDebouncer : public GpioLineTransitionHandler
{
public:
  GpioLineDebouncer(
    GpioLineMask lines,
    bool activeHigh,
    GpioLineReader& reader,
    Timestamp debouncePeriod = 0
    );

  GpioLineDebouncer(const GpioLineDebouncer& other) = default;
  GpioLineDebouncer(GpioLineDebouncer&& other) noexcept = default;
  GpioLineDebouncer& operator=(const GpioLineDebouncer& other) ;
  GpioLineDebouncer& operator=(GpioLineDebouncer&& other) noexcept;

  // Linux path: called per edge; returns true when an event should be dispatched now.
  bool handleLineTransition(GpioLineMask mask, Timestamp timestamp, GpioLineEvent* pEvent) override;

  /*
   * Deferred debouncing (FreeRTOS path). The ISR calls noteEdge() on every edge, which only restarts the
   * settle timer. The GPIO task calls checkSettled() (inside a critical section, as it races with the ISR)
   * and, if that returns true, takeChangedEvent(). The level is read once the line has been quiet for the
   * whole period, so exactly one event is produced per real change and it always reflects the final state.
   */
  [[nodiscard]] bool covers(GpioLineMask mask) const { return (mask & m_lines) != 0; }
  // ISR. Returns true if this edge started a new burst (i.e. the task may need waking).
  bool noteEdge(Timestamp timestamp);
  [[nodiscard]] bool isSettling() const { return m_settling; }
  // Task, in a critical section. True (and settling cleared) once quiet for the debounce period.
  bool checkSettled(Timestamp now);
  // Task. Fills the event and returns true only if the debounced level differs from the last one reported.
  bool takeChangedEvent(GpioLineEvent* event);

  [[nodiscard]] bool isDebounced(uint32_t now) const
  {
    return m_debounceStartTicks > 0 && m_debounceStartTicks + m_debouncePeriod <= now;
  }

  [[nodiscard]] bool isDebouncedNow() const
  {
    return isDebounced(now());
  }

  void resetDebouncing() { m_debounceStartTicks = 0; }

  void getEvent(GpioLineEvent* event);

protected:
  [[nodiscard]] GpioLineValue getCurrentValue() const;

private:
  GpioLineMask m_lines;
  bool m_activeHigh;
  Timestamp m_debouncePeriod;
  Timestamp m_debounceStartTicks;
  GpioLineReader& m_reader;
  // Deferred debouncing state; m_settling and m_lastEdge are written by the ISR
  volatile bool m_settling{false};
  volatile Timestamp m_lastEdge{0};
  GpioLineValue m_lastReported{0}; // Inactive is assumed at start-up
};
