#include "iq/s-meter/SMeterStage.h"

SMeterStage::SMeterStage(
  PipelineId pipelineId,
  RxMeteringPublisher* meteringPublisher,
  float smoothingTauSeconds,
  float uiUpdateHz
  )
  : m_enabled(false)
  , m_pipelineId(pipelineId)
  , m_meteringPublisher(meteringPublisher)
  , m_sampleRateProvider([]() { return 0; })
  , m_agcGainDbProvider([]() { return 0.0f; })
  , m_tau(std::max(0.01f, smoothingTauSeconds))
  , m_smoothingCoefficient(0.0f)
  , m_dt(static_cast<sdrreal>(PIPELINE_BUFFER_LENGTH/48000))
  , m_minUpdatePeriodSeconds(1.0 / std::max(1.0f, uiUpdateHz))
  , m_secondsSinceLastPost(m_minUpdatePeriodSeconds) // post on the first block
  {
}

uint32_t
SMeterStage::processSamples(ComplexPingPongBuffers& buffers, uint32_t inputLength)
{
  if (m_meteringPublisher == nullptr || inputLength == 0 || !m_enabled) {
    buffers.flip();
    return inputLength;
  }
  // Exponential smoothing with time-constant tau
  static uint32_t lastInputLength = 0;
  if (inputLength != lastInputLength) {
    uint32_t sampleRate = m_sampleRateProvider();
    if (sampleRate == 0) {
      buffers.flip();
      return inputLength;
    }
    m_dt = static_cast<sdrreal>(inputLength) / static_cast<sdrreal>(sampleRate);
    m_smoothingCoefficient = 1.0f - std::exp(-m_dt / static_cast<sdrreal>(m_tau));
  }

  RxMeteringMessage* metering = m_meteringPublisher->reserve();
  if (metering == nullptr) {
    buffers.flip();
    return inputLength;
  }
  const ComplexSamplesBuffer& in = buffers.input();

  // Instantaneous mean power over the block: mean(|x|^2)
  sdrreal acc = 0.0;
  for (uint32_t i = 0; i < inputLength; ++i) {
    const auto& x = in[i];
    const auto re = static_cast<sdrreal>(x.real());
    const auto im = static_cast<sdrreal>(x.imag());
    acc += re * re + im * im;
  }
  const sdrreal pInst = acc / static_cast<sdrreal>(inputLength);

  if (!m_haveAvg) {
    m_pAvg = pInst;
    m_haveAvg = true;
  } else {
    m_pAvg = (1.0f - m_smoothingCoefficient) * m_pAvg + m_smoothingCoefficient * pInst;
  }

  // Rate-limit UI events on elapsed *sample* time rather than a wall clock,
  // so this stays portable (no std::chrono / gettimeofday on bare metal).
  m_secondsSinceLastPost += m_dt;
  if (m_secondsSinceLastPost >= m_minUpdatePeriodSeconds) {
    m_secondsSinceLastPost = 0.0;

    constexpr sdrreal eps = 1e-20;
    const sdrreal p = std::max(m_pAvg, eps);
    auto rssiDbFs = static_cast<float>(10.0 * std::log10(p));

    float agcGain = m_agcGainDbProvider();

    metering->initialise(m_pipelineId, rssiDbFs, agcGain);
    m_meteringPublisher->commit(metering);
  }
  buffers.flip();
  return inputLength;
}