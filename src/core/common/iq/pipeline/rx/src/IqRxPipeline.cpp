#include "iq/pipeline/IqRxPipeline.h"

// #include "stm32h745i/drivers/bsp/disco/stm32h745i_discovery.h"
#ifdef IS_STM32
// #define DEFAULT_SAMPLE_RATE 32000
#define DEFAULT_SAMPLE_RATE 48000
#else
#define DEFAULT_SAMPLE_RATE 48000
#endif
// #define DEFAULT_SAMPLE_RATE 31250


IqRxPipeline::IqRxPipeline(
  PipelineId pipelineId,
  const ModeList& modes,
  IRadioPublishers* radioPublishers
  )
  : IqPipeline(pipelineId, modes)
  , m_iqPublisher(radioPublishers->getIqPublisher())
  , m_spectrumPublisher(radioPublishers->getSpectrumPublisher())
  , m_amDemodulator(*modes.findModeByType(makesdr_ModeType_MODE_AMN), DEFAULT_SAMPLE_RATE)
  , m_fmnDemodulator(*modes.findModeByType(makesdr_ModeType_MODE_FMN),DEFAULT_SAMPLE_RATE)
  , m_fmwDemodulator(*modes.findModeByType(makesdr_ModeType_MODE_FMW),DEFAULT_SAMPLE_RATE)
  , m_ssbDemodulator(*modes.findModeByType(makesdr_ModeType_MODE_USB),DEFAULT_SAMPLE_RATE)
  , m_cwDemodulator(*modes.findModeByType(makesdr_ModeType_MODE_CWU),DEFAULT_SAMPLE_RATE)
  , m_pDemodulator(nullptr)
  , m_monitorStage(pipelineId, radioPublishers->getIqPublisher(), radioPublishers->getSpectrumPublisher())
  , m_agcStage()
  , m_sMeterStage(pipelineId, radioPublishers->getRxMeteringPublisher())
  , m_mute(false)
{
  // The monitor comes before the resampler, the S-meter after it. (Without a
  // resampler the two rates are the same.)
  m_monitorStage.setSampleRateProvider([this]() { return this->m_inputSampleRate; });
  m_monitorStage.setAverageBuffers(8);
  m_sMeterStage.setSampleRateProvider([this]() { return this->m_outputSampleRate; });
  m_sMeterStage.setAgcGainProvider([this]() { return this->m_agcStage.getGainDb(); });

  // The stages are appended by initialise(), once the sample rates are known.


  m_pDemodulator = &m_ssbDemodulator; // For now TODO: Get setting updates working again.

  m_agcStage.setSpeed(AgcSpeed::DEFAULT);
}

void
IqRxPipeline::initialise(IqIo* pIo, AudioSink* pAudioSink)
{
  IqPipeline::initialise(pIo, pAudioSink);
  m_inputSampleRate = pIo->getInputSampleRate();
  m_oscillatorMixer.initialise(m_inputSampleRate, 0);
  uint32_t preferredOutputRate = pIo->getOutputSampleRate();
  setOutputSampleRate(preferredOutputRate);
  appendStages();
}

void
IqRxPipeline::appendStages()
{
  LockGuard lock(m_settingsMutex);
  clearStages();
  appendStage(&m_monitorStage);
  appendStage(&m_oscillatorMixer);
  // Only where the rates differ (e.g. a 192000 FUNcube into a 48000 sound
  // card): left out where they match (the STM32), to save its workload.
  if (needsResampler()) {
    appendStage(&m_resampler); // Before the IF filter, to reduce its workload
  }
  appendStage(&m_ifFilter); // This now operates at the output sample rate
  appendStage(&m_sMeterStage);
  appendStage(&m_agcStage);
}

void
IqRxPipeline::setOutputSampleRate(uint32_t preferredOutputRate)
{
  // Without the resampler where the rates differ, the output is fed samples
  // at the input rate, and audio queues up behind the display. Where they
  // match it is left out (it was found to hang on the STM32, both at 48000).
  m_outputSampleRate = preferredOutputRate;
  if (needsResampler()) {
    m_outputSampleRate = m_resampler.configure(m_inputSampleRate, preferredOutputRate);
  }
  m_amDemodulator.setSampleRate(m_outputSampleRate);
  m_fmnDemodulator.setSampleRate(m_outputSampleRate);
  m_ssbDemodulator.setSampleRate(m_outputSampleRate);
}

uint32_t
IqRxPipeline::getMaxFramesPerInputPacket() const
{
  return PIPELINE_BUFFER_LENGTH / 2; // 2 is the number of channels (I + Q)
}

uint32_t
IqRxPipeline::getMaxFramesPerOutputPacket() const
{
  uint32_t inputMaxFrames = getMaxFramesPerInputPacket();
  if (m_inputSampleRate == 0) {
    return 0;
  }
  return inputMaxFrames * m_outputSampleRate / m_inputSampleRate;
}

ResultCode
IqRxPipeline::apply(const BandRfSettings* bandRfSettings, RxPipelineSettings* settings)
{
  ResultCode rc = IqPipeline::apply(bandRfSettings, &settings->base());
  if (rc != ResultCode::OK) return rc;
  if (settings->hasMute()) {
    m_mute = settings->mute();
  }
  if (settings->hasAgcSpeed()) {
    const AgcSpeed agcSpeed = settings->agcSpeed();
    LockGuard lock(m_settingsMutex);
    m_agcStage.setSpeed(agcSpeed);
  }
  return ResultCode::OK;
}

void
IqRxPipeline::calcNyquistOffsetsLimits(int32_t* maxNegative, int32_t* maxPositive) const
{
  int32_t nyquist = static_cast<int32_t>(m_inputSampleRate) / 2;
  *maxNegative = -nyquist - m_mode.hi_cut;
  *maxPositive = nyquist - m_mode.lo_cut;
}

void
IqRxPipeline::setMode(const Mode& mode)
{

  IqPipeline::setMode(mode);
  // const uint32_t decimatorOutputRate = m_decimator.getOutputSampleRate();
  // m_ifFilter.configure(mode.loCut(), mode.hiCut(), mode.offset(), m_inputSampleRate); // If filter before resample
  m_ifFilter.configure(mode.loCut(), mode.hiCut(), mode.offset(), m_outputSampleRate); // If filter after resample
  setDemodulator(mode);
}

void
IqRxPipeline::setDemodulator(const Mode& mode)
{
  switch (mode.type()) {
  case Mode::Type::AMN:
  case Mode::Type::AMW:
    m_pDemodulator = &m_amDemodulator;
    break;
  case Mode::Type::FMN:
    m_pDemodulator = &m_fmnDemodulator;
    break;
  case Mode::Type::FMW:
    m_pDemodulator = &m_fmwDemodulator;
    break;
  case Mode::Type::USB:
  case Mode::Type::LSB:
    m_pDemodulator = &m_ssbDemodulator;
    break;
  case Mode::Type::CWU:
  case Mode::Type::CWL:
    m_pDemodulator = &m_cwDemodulator;
    break;
  default:
    m_pDemodulator = nullptr;
    // throw SettingsException("Unknown mode type");
    break;
  }
  if (m_pDemodulator != nullptr) {
    m_pDemodulator->setMode(mode.raw());
  }
}

uint32_t
IqRxPipeline::processSamples(ComplexPingPongBuffers& samples, uint32_t length)
{
  // static uint32_t counter = 0;
  // counter++;
  // if (counter > 10) {
  //   BSP_LED_Toggle(LED_RED);
  //   counter = 0;
  // }
  uint32_t outputLength = length;

  LockGuard lock(m_settingsMutex);
  for (auto stage : m_stages) {
    outputLength = stage->processSamples(samples, outputLength);
    samples.flip();
  }
  if (m_pDemodulator != nullptr) {
    // outputLength = 0;
    outputLength = m_pDemodulator->processSamples(samples.input(), m_audioBuffer, outputLength);
    m_audioBuffer.resize(outputLength);
  } else {
    outputLength = 0;
  }
  if (outputLength > 0 && m_pAudioOutSink != nullptr && !m_mute) {
    m_pAudioOutSink->sinkAudio(m_audioBuffer, outputLength, m_pDemodulator->getNumOutputChannels());
  }
  return outputLength;
}