#pragma once

#include <gpio/input/GpioInputLines.h>
#include <gpio/input/GpioInputLinesRequest.h>

#include <config/struct/DigitalInputConfig.h>

#include <settings/model/update/FieldUpdate.h>
#include <settings/model/update/FieldUpdateSource.h>
#include <settings/control/binding/FieldBindingPair.h>

#include <atomic>

/**
 * A GPIO input (button, switch or rotary encoder) that reports to whatever field it is currently bound to.
 *
 * Binding: the owning DigitalInputsT hands each input a pointer to its FieldBindingPair whenever the
 * context changes, so events need no lookup. A null binding means the input is inert in this context.
 *
 * Encoders report DELTA ±n to the primary target, or to the alternative while their press switch is held.
 *
 * Encoder press switches (relatedEncoderIndex set) act as the encoder's modifier while held. If the
 * encoder wasn't turned during the press, the release is reported as DELTA +1 to the switch's own binding.
 *
 * Other buttons report VALUE (true on press, false on release) or DELTA +1 on press, per configuration.
 *
 * Threading: all inputs of a DigitalInputsT are serviced by the same GPIO task, so modifier state is
 * plain. The binding pointer may be changed from another thread, so it is atomic.
 */
class DigitalInput : public GpioInputLines, public FieldUpdateSource
{
public:
  using Meaning = Config::DigitalInput::Meaning;

  explicit DigitalInput();
  ~DigitalInput() override = default;

  DigitalInput(DigitalInput&& rhs)  noexcept;
  DigitalInput& operator=(DigitalInput&& rhs)  noexcept;

  ResultCode configure(const Config::DigitalInput::Fields& config);

  GpioInputLinesRequest& getLinesRequest() { return m_linesRequest; }

  void connectFieldUpdateSink(FieldUpdateSink* sink) override;

  // Called by the owner on a context switch (and after a move). nullptr = inert.
  void bind(const FieldBindingPair* binding) { m_binding.store(binding, std::memory_order_release); }

  // Encoder press switches only: index of the encoder in the owner's inputs, as configured.
  [[nodiscard]] const optional<int8_t>& getRelatedEncoderIndex() const { return m_relatedEncoderIndex; }
  // Wired by the owner once all inputs exist (and again after a move).
  void setModifierTarget(DigitalInput* encoder) { m_pModifierTarget = encoder; }

  /**
   * Called on an encoder by its press switch.
   * @return on release: whether the encoder was turned while held (i.e. the press was used as a modifier).
   */
  bool setModifier(bool held);

protected:
  void handleGpioLineEvent(GpioLineEvent* event);
  void handleEncoderEvent(int32_t delta);
  void handleButtonEvent(bool pressed);
  void sendButtonUpdate(bool pressed, Meaning meaning);

  ResultCode notifyFieldUpdate(const FieldUpdate& settingDelta) override;

  GpioLineEventCallback m_lineEventCallback;
  GpioInputLinesRequest m_linesRequest;
  FieldUpdateSink* m_pSink{nullptr};

  std::atomic<const FieldBindingPair*> m_binding{nullptr};

  Meaning m_meaning{Meaning::VALUE};
  optional<int8_t> m_relatedEncoderIndex;
  DigitalInput* m_pModifierTarget{nullptr}; // Press switch -> its encoder

  // Button state as last seen; repeated identical events (e.g. from a glitch) are ignored
  bool m_pressed{false};

  // Encoder state, driven by its press switch
  bool m_modifierHeld{false};
  bool m_turnedWhileHeld{false};
};
