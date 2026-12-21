#pragma once
#include <ResultCode.h>

#include <settings/model/update/FieldUpdateSource.h>

class RadioCommander : public FieldUpdateSource
{
public:

  enum Requests
  {
    CMD_NONE,
    CMD_REQUEST_CAPABILITIES,
    CMD_REQUEST_SETTINGS,
    CMD_REQUEST_MODES,
    CMD_REQUEST_BANDS,
    CMD_SET_CONTROL_INPUT_CONTEXT
  };

  RadioCommander() = default;
  RadioCommander(FieldUpdateSink* sink) { RadioCommander::connectFieldUpdateSink(sink); }
  ~RadioCommander() override = default;


  ResultCode requestCapabilities()
  {
    FieldDescriptor descriptor({ 0, Requests::CMD_REQUEST_CAPABILITIES});
    return notifyFieldUpdate(FieldUpdate(descriptor, true, FieldUpdateMeaning::VALUE));
  }

  ResultCode requestSettings()
  {
    FieldDescriptor descriptor({ 0, Requests::CMD_REQUEST_SETTINGS});
    return notifyFieldUpdate(FieldUpdate(descriptor, true, FieldUpdateMeaning::VALUE));
  }

  ResultCode requestModes()
  {
    FieldDescriptor descriptor({ 0, Requests::CMD_REQUEST_MODES});
    return notifyFieldUpdate(FieldUpdate(descriptor, true, FieldUpdateMeaning::VALUE));
  }
  ResultCode requestBands()
  {
    FieldDescriptor descriptor({ 0, Requests::CMD_REQUEST_BANDS});
    return notifyFieldUpdate(FieldUpdate(descriptor, true, FieldUpdateMeaning::VALUE));
  }

  ResultCode setControlInputContext(int32_t contextIndex)
  {
    FieldDescriptor descriptor({ 0, Requests::CMD_SET_CONTROL_INPUT_CONTEXT});
    return notifyFieldUpdate(FieldUpdate(descriptor, contextIndex, FieldUpdateMeaning::VALUE));
  }

  void connectFieldUpdateSink(FieldUpdateSink* sink) override
  {
    m_pSink = sink;
  }

protected:

  ResultCode notifyFieldUpdate(const FieldUpdate& settingUpdate) override
  {
    if (m_pSink) {
      return m_pSink->applyFieldUpdate(settingUpdate);
    }
    return ResultCode::OK;
  }


  FieldUpdateSink* m_pSink{nullptr};
};
