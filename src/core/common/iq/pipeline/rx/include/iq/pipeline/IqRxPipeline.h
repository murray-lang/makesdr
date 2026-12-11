#pragma once

#include <iq/pipeline/IqPipeline.h>
#include <iq/correction/DcShift.h>
#include <iq/correction/IqCorrection.h>
#include <iq/resample/Resampler.h>
#include <iq/filter/FilterStage.h>
#include <iq/monitor/MonitorStage.h>
#include <iq/agc/AgcStage.h>
#include <iq/s-meter/SMeterStage.h>


#include <iq/modulation/Demodulator.h>
#include <iq/modulation/CwDemodulator.h>
#include <iq/modulation/AmDemodulator.h>
#include <iq/modulation/FmDemodulator.h>
#include <iq/modulation/SsbDemodulator.h>

// #include <event/EventDispatcher.h>
// #include <event/sample/RxIqEvent.h>
#include <settings/model/radio/iq/RxPipelineSettings.h>

#include <transport/IRadioPublishers.h>


class IqRxPipeline : public IqPipeline
{
public:
  IqRxPipeline(PipelineId pipelineId, const ModeList& modes, IRadioPublishers* radioPublishers);
  ~IqRxPipeline() override = default;

  void initialise(IqIo* pIo, AudioSink* pAudioSink) override;
  void setOutputSampleRate(uint32_t outputSampleRate) override;

  uint32_t processSamples(ComplexPingPongBuffers& samples, uint32_t length) override;

  ResultCode apply(const BandRfSettings* bandRfSettings, RxPipelineSettings* settings);

  [[nodiscard]] uint32_t getMaxFramesPerInputPacket() const override;
  [[nodiscard]] uint32_t getMaxFramesPerOutputPacket() const override;
  // [[nodiscard]] bool isFrequencyWithinNyquist(int64_t centreFrequency, int64_t frequency) const override;
  void calcNyquistOffsetsLimits(int32_t* maxNegative, int32_t* maxPositive) const override;

  void setMode(const Mode& mode) override;

  void enableMonitoring(bool enable) { m_monitorStage.enable(enable); }
  void setMonitorAverageBuffers(uint32_t buffers) { m_monitorStage.setAverageBuffers(buffers); }
  void enableMetering(bool enable) { m_sMeterStage.enable(enable); }

protected:

  void setDemodulator(const Mode& mode);

private:
  // Once the sample rates are known.
  void appendStages();
  [[nodiscard]] bool needsResampler() const
  {
    return m_inputSampleRate != 0 && m_outputSampleRate != m_inputSampleRate;
  }

  // DcShift m_dcShift;

  IqPublisher* m_iqPublisher;
  SpectrumPublisher* m_spectrumPublisher;
  Resampler m_resampler;
  FilterStage m_ifFilter;

  AmDemodulator m_amDemodulator;
  FmDemodulator m_fmnDemodulator;
  FmDemodulator m_fmwDemodulator;
  SsbDemodulator m_ssbDemodulator;
  CwDemodulator m_cwDemodulator;
  Demodulator* m_pDemodulator;
  MonitorStage m_monitorStage;
  AgcStage m_agcStage;
  SMeterStage m_sMeterStage;

  AudioSamplesBuffer m_audioBuffer;
  bool m_mute;
};
