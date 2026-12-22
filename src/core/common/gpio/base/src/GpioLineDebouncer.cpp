#include "gpio/input/GpioLineReader.h"
#include "gpio/input/handlers/GpioLineDebouncer.h"

GpioLineDebouncer::GpioLineDebouncer(
    GpioLineMask lines,
    bool activeHigh,
    GpioLineReader& reader,
    Timestamp debouncePeriod
    )
  : m_lines(lines)
  , m_activeHigh(activeHigh)
  , m_debouncePeriod(debouncePeriod)
  , m_debounceStartTicks(0)
  , m_reader(reader)
{
}

GpioLineDebouncer&
GpioLineDebouncer::operator=(const GpioLineDebouncer& other)
{
  if (this != &other) {
    m_lines = other.m_lines;
    m_activeHigh = other.m_activeHigh;
    m_debouncePeriod = other.m_debouncePeriod;
    m_debounceStartTicks = other.m_debounceStartTicks;
    m_reader = other.m_reader;
    m_settling = other.m_settling;
    m_lastEdge = other.m_lastEdge;
    m_lastReported = other.m_lastReported;
  }
  return *this;
}

GpioLineDebouncer&
GpioLineDebouncer::operator=(GpioLineDebouncer&& other) noexcept
{
  m_lines = other.m_lines;
  m_activeHigh = other.m_activeHigh;
  m_debouncePeriod = other.m_debouncePeriod;
  m_debounceStartTicks = other.m_debounceStartTicks;
  m_reader = other.m_reader;
  m_settling = other.m_settling;
  m_lastEdge = other.m_lastEdge;
  m_lastReported = other.m_lastReported;
  return *this;
}

bool
GpioLineDebouncer::handleLineTransition(GpioLineMask mask, Timestamp timestamp, GpioLineEvent* pEvent)
{
  bool result = false;
  if (mask & m_lines) {
    pEvent->mask = mask;
    pEvent->changed = true;
    pEvent->timestamp = timestamp;
    pEvent->value = getCurrentValue();

    if (m_debounceStartTicks == 0) {
      m_debounceStartTicks = timestamp;
    } else if (isDebounced(timestamp)) {
      result = true;
    }
  }
  return result;
}

void
GpioLineDebouncer::getEvent(GpioLineEvent* event)
{
  event->mask = m_lines;
  event->changed = true;
  event->timestamp = now();
  event->value = getCurrentValue();
}

bool
GpioLineDebouncer::noteEdge(Timestamp timestamp)
{
  m_lastEdge = timestamp;
  const bool started = !m_settling;
  m_settling = true;
  return started;
}

bool
GpioLineDebouncer::checkSettled(Timestamp now)
{
  if (!m_settling) return false;
  if (static_cast<Timestamp>(now - m_lastEdge) < m_debouncePeriod) return false; // wrap-safe
  m_settling = false;
  return true;
}

bool
GpioLineDebouncer::takeChangedEvent(GpioLineEvent* event)
{
  const GpioLineValue value = getCurrentValue();
  if (value == m_lastReported) return false; // Bounce burst with no net change
  m_lastReported = value;
  event->mask = m_lines;
  event->changed = true;
  event->timestamp = now();
  event->value = value;
  return true;
}

GpioLineValue
GpioLineDebouncer::getCurrentValue() const
{
  GpioLineValue rawValue;
  m_reader(m_lines, &rawValue);
  // Active level -> 1, inactive -> 0, for both polarities
  return ((rawValue != 0) == m_activeHigh) ? 1 : 0;
}
