#pragma once

#include <settings/model/update/FieldUpdateSink.h>
#include <settings/model/update/ResolveDottedStringFunc.h>
#include <settings/control/SettingsControlSourceT.h>
#include <settings/control/binding/FieldBindingContexts.h>
#include <config/struct/DigitalInputsConfig.h>
// #include <stm32h745i/drivers/bsp/disco/stm32h745i_discovery.h>

#include <settings/control/digital/DigitalInputTypes.h>
#include "DigitalInputFactory.h"

template <typename RadioSettingsT>
class DigitalInputsT : public SettingsControlSourceT<RadioSettingsT>
{
public:
  explicit DigitalInputsT(const char* consumer = "")
    : m_internalSink(*this)
  {
  }
  ~DigitalInputsT() override = default;

  DigitalInputsT(DigitalInputsT&& rhs)  noexcept
  : SettingsControlSourceT<RadioSettingsT>(::move(rhs))
  , m_internalSink(*this) // Reference to new object
  , m_bindings(::move(rhs.m_bindings))
  , m_currentContext(rhs.m_currentContext)
  , m_inputs(::move(rhs.m_inputs))
  {
    rewireInputs();
  }
  DigitalInputsT& operator=(DigitalInputsT&& rhs)  noexcept
  {
    if (this != &rhs) {
      SettingsControlSourceT<RadioSettingsT>::operator=(move(rhs));
      m_bindings = ::move(rhs.m_bindings);
      m_currentContext = rhs.m_currentContext;
      m_inputs = ::move(rhs.m_inputs);
      rewireInputs();
    }
    return *this;
  }

  // ControlBase overrides;
  ResultCode configure(const Config::DigitalInputs::Fields& config, ResolveDottedStringFunc resolver)
  {
    ResultCode rc = createInputs(config);
    if (rc != ResultCode::OK) return rc;

    rc = m_bindings.configure(config.contexts, resolver);
    if (rc != ResultCode::OK) return rc;
    for (size_t c = 0; c < m_bindings.contextCount(); ++c) {
      if (m_bindings.slotCount(c) > m_inputs.size()) {
        return ResultCode::ERR_SETTING_CONTROL_TOO_MANY_BINDINGS;
      }
    }

    rc = validateModifierTargets();
    if (rc != ResultCode::OK) return rc;

    m_currentContext = 0;
    rewireInputs();
    return ResultCode::OK;
  }

  /**
   * Switch every input to its binding in the given context. Contexts are rare compared with input events,
   * so the lookup happens here rather than per event.
   */
  ResultCode setContext(size_t context)
  {
    if (context >= m_bindings.contextCount()) {
      return ResultCode::ERR_SETTING_CONTROL_NO_SUCH_CONTEXT;
    }
    m_currentContext = context;
    bindInputs();
    return ResultCode::OK;
  }
  [[nodiscard]] size_t getContext() const { return m_currentContext; }
  bool discover() override { return Gpio::isPresent(); }
  ResultCode open() override
  {
    // return static_cast<ResultCode>(m_inputs.at(1).getLines());
    GpioInputLinesRequestVector inputs;
    for (auto& input : m_inputs) {
      inputs.emplace_back(&input.getLinesRequest());
    }
    Gpio& gpio = Gpio::getInstance();
    ResultCode rc = gpio.requestInputs("digitalInputs", inputs);
    if (rc != ResultCode::OK) {
      return rc;
    }
    return gpio.startInputs();
  }
  void close() override {}
  void exit() override {}

  // [[nodiscard]] const ThreadRequirements* getThreadRequirements() const override;
  // void run() override;
  // void quit() override;
  // bool tick() override;

  [[nodiscard]] const DigitalInputVector& getInputs() const { return m_inputs; }

protected:
  ResultCode notifySettings(RadioSettingsT& radioSettings) override
  {
    return ResultCode::ERR_SETTING_CONTROL_NOTIFY_SETTINGS_NOT_IMPLEMENTED;
  }

  ResultCode createInputs(const Config::DigitalInputs::Fields& config)
  {
    m_inputs.clear();
    for (const auto& inputConfig : config.inputs) {
      DigitalInput digitalInput;
      ResultCode rc = DigitalInputFactory::create(inputConfig, digitalInput);
      if (rc != ResultCode::OK) return rc;
      m_inputs.emplace_back(::move(digitalInput));
    }
    return ResultCode::OK;
  }

  // An encoder press switch must name another input, which must be an encoder.
  ResultCode validateModifierTargets() const
  {
    for (size_t i = 0; i < m_inputs.size(); ++i) {
      const auto& index = m_inputs[i].getRelatedEncoderIndex();
      if (!index) continue;
      if (*index < 0 || static_cast<size_t>(*index) >= m_inputs.size() || static_cast<size_t>(*index) == i
          || !m_inputs[*index].isRotaryEncoder() || m_inputs[i].isRotaryEncoder()) {
        return ResultCode::ERR_SETTING_CONTROL_BAD_MODIFIER_TARGET;
      }
    }
    return ResultCode::OK;
  }

  void bindInputs()
  {
    for (size_t i = 0; i < m_inputs.size(); ++i) {
      m_inputs[i].bind(m_bindings.get(m_currentContext, i));
    }
  }

  // Inputs hold pointers to this object's sink, to each other and into m_bindings, all of which
  // change address when this object is moved. Re-establish them all.
  void rewireInputs()
  {
    for (auto& input : m_inputs) {
      input.connectFieldUpdateSink(&m_internalSink);
      const auto& index = input.getRelatedEncoderIndex();
      const bool valid = index && *index >= 0 && static_cast<size_t>(*index) < m_inputs.size();
      input.setModifierTarget(valid ? &m_inputs[*index] : nullptr);
    }
    bindInputs();
  }

  class InternalSink : public FieldUpdateSink
  {
  public:
    explicit InternalSink(DigitalInputsT& group) : m_group(group) {}

    ResultCode applyFieldUpdate(const FieldUpdate& settingDelta) override
    {
      return m_group.get().notifyFieldUpdate(settingDelta);
    }

  protected:
    reference_wrapper<DigitalInputsT> m_group;
  };

protected:
  InternalSink m_internalSink;
  FieldBindingContexts m_bindings;
  size_t m_currentContext{0};
  DigitalInputVector m_inputs;
};
