#include <CrossPlatformTypes.h>
#include "settings/control/digital/DigitalInput.h"

#include "settings/model/update/FieldUpdateSink.h"

DigitalInput::DigitalInput()
  : m_lineEventCallback(
    makeGpioLineEventCallback<DigitalInput, &DigitalInput::handleGpioLineEvent>(this)
    )
  , m_linesRequest(*this, m_lineEventCallback)
{
}

// Pointers to other objects (sink, binding, modifier target) are carried over or cleared here, but
// the owner must re-wire them after a move because they may point into the moved-from owner.
DigitalInput::DigitalInput(DigitalInput&& rhs)  noexcept
  : GpioInputLines(::move(static_cast<GpioInputLines&&>(rhs)))
  , m_lineEventCallback(makeGpioLineEventCallback<DigitalInput, &DigitalInput::handleGpioLineEvent>(this))
  , m_linesRequest(*this, m_lineEventCallback)
  , m_pSink(rhs.m_pSink)
  , m_binding(rhs.m_binding.load(std::memory_order_acquire))
  , m_meaning(rhs.m_meaning)
  , m_relatedEncoderIndex(rhs.m_relatedEncoderIndex)
  , m_pModifierTarget(nullptr)
{
  rhs.m_pSink = nullptr;
  rhs.m_binding.store(nullptr, std::memory_order_release);
  rhs.m_pModifierTarget = nullptr;
}

DigitalInput&
DigitalInput::operator=(DigitalInput&& rhs)  noexcept
{
  if (this != &rhs) {
    m_lineEventCallback = makeGpioLineEventCallback<DigitalInput, &DigitalInput::handleGpioLineEvent>(this);
    GpioInputLines::operator=(::move(static_cast<GpioInputLines&&>(rhs)));
    m_pSink = rhs.m_pSink;
    m_binding.store(rhs.m_binding.load(std::memory_order_acquire), std::memory_order_release);
    m_meaning = rhs.m_meaning;
    m_relatedEncoderIndex = rhs.m_relatedEncoderIndex;
    m_pModifierTarget = nullptr;
    m_pressed = false;
    m_modifierHeld = false;
    m_turnedWhileHeld = false;

    rhs.m_pSink = nullptr;
    rhs.m_binding.store(nullptr, std::memory_order_release);
    rhs.m_pModifierTarget = nullptr;
  }
  return *this;
}

ResultCode
DigitalInput::configure(const Config::DigitalInput::Fields& config)
{
  ResultCode rc = configureLines(config);
  if (rc != ResultCode::OK) return rc;
  setEdge(Edge::BOTH);

  // Copy the value, not the optional: config's Optional isn't always this optional type.
  if (config.relatedEncoderIndex.has_value()) {
    m_relatedEncoderIndex = config.relatedEncoderIndex.value();
  } else {
    m_relatedEncoderIndex.reset();
  }
  m_meaning = config.meaning.value_or(Meaning::VALUE);
  return ResultCode::OK;
}

bool
DigitalInput::setModifier(bool held)
{
  m_modifierHeld = held;
  if (held) {
    m_turnedWhileHeld = false;
    return false;
  }
  const bool used = m_turnedWhileHeld;
  m_turnedWhileHeld = false;
  return used;
}

void
DigitalInput::handleGpioLineEvent(GpioLineEvent* event)
{
  if (isRotaryEncoder()) {
    handleEncoderEvent(static_cast<int32_t>(event->value));
  } else {
    handleButtonEvent(event->value > 0);
  }
}

void
DigitalInput::handleEncoderEvent(int32_t delta)
{
  if (m_modifierHeld) {
    m_turnedWhileHeld = true;
  }
  const FieldBindingPair* binding = m_binding.load(std::memory_order_acquire);
  if (!binding) return;
  // Falls back to the primary if no alternative is bound, so the knob never goes dead while pressed
  const FieldDescriptor* target = binding->select(m_modifierHeld);
  if (!target) return;
  notifyFieldUpdate(FieldUpdate(*target, delta, FieldUpdateMeaning::DELTA));
}

void
DigitalInput::handleButtonEvent(bool pressed)
{
  if (pressed == m_pressed) return; // No change: not a press or a release
  m_pressed = pressed;

  if (m_pModifierTarget) {
    // Encoder press switch: modifier while held; a press without a turn counts as a press of its own,
    // reported on release because only then do we know it wasn't used as a modifier.
    if (pressed) {
      m_pModifierTarget->setModifier(true);
    } else if (!m_pModifierTarget->setModifier(false)) {
      sendButtonUpdate(true, Meaning::DELTA);
    }
    return;
  }
  sendButtonUpdate(pressed, m_meaning);
}

void
DigitalInput::sendButtonUpdate(bool pressed, Meaning meaning)
{
  const FieldBindingPair* binding = m_binding.load(std::memory_order_acquire);
  if (!binding) return;
  const FieldDescriptor* target = binding->primary();
  if (!target) return;

  if (meaning == Meaning::DELTA) {
    if (pressed) {
      notifyFieldUpdate(FieldUpdate(*target, static_cast<int32_t>(1), FieldUpdateMeaning::DELTA));
    }
  } else {
    notifyFieldUpdate(FieldUpdate(*target, pressed, FieldUpdateMeaning::VALUE));
  }
}

void
DigitalInput::connectFieldUpdateSink(FieldUpdateSink* pSink)
{
  m_pSink = pSink;
}

ResultCode
DigitalInput::notifyFieldUpdate(const FieldUpdate& settingUpdate)
{
  if (m_pSink) {
    m_pSink->applyFieldUpdate(settingUpdate);
  }
  return ResultCode::OK;
}
