#pragma once

#include <ResultCode.h>
#include <settings/control/PttSink.h>
#include <config/struct/IqReceiverConfig.h>
#include <iq/base/IqSink.h>
#include <iq/correction/IqCorrection.h>
#include <settings/model/radio/iq/RxPipelineSettings.h>


// #include <settings/model/radio/BandSettings.h>

template<typename RadioSettingsT>
class IqRxBaseT : public IqSink, public PttSink // It's a PttSink so that it can respond by desensitizing itself
{
public:
  IqRxBaseT()
  {
    m_iqCorrection.enableAutoDcRemoval(true);
  }
  ~IqRxBaseT() override = default;

  virtual ResultCode start() = 0;
  virtual void stop() = 0;
  virtual ResultCode configure(const Config::IqReceiver::Fields& iqReceiverConfig) = 0;
  virtual ResultCode apply(RadioSettingsT& radioSettings) = 0;
  // virtual ResultCode apply(const BandSettings& bandSettings) = 0;

  // The errors being corrected are those of the receiver's front end, so this is done once, in
  // place, before the samples go to any pipeline.
  uint32_t sinkIq(ComplexSamplesBuffer& samples, uint32_t length) override
  {
    m_iqCorrection.processSamples(samples, samples, length);
    return processIq(samples, length);
  }

protected:
  // Feed the corrected samples to the pipeline(s)
  virtual uint32_t processIq(ComplexSamplesBuffer& samples, uint32_t length) = 0;

  // TODO: Move the IQ correction settings out of the pipeline settings
  void applyIqCorrection(RxPipelineSettings& rxPipelineSettings)
  {
    PipelineSettings& pipelineSettings = rxPipelineSettings.base();
    if (pipelineSettings.hasIqCorrectionSettings()) {
      m_iqCorrection.apply(pipelineSettings.iqCorrectionSettings());
    }
  }

  IqCorrection m_iqCorrection;
};
