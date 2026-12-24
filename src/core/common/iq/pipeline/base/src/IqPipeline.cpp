#include <CrossPlatformTypes.h>
#include "iq/pipeline/IqPipeline.h"

class ModeSettings;

IqPipeline::IqPipeline(PipelineId pipelineId, const ModeList& modes)
  : m_pipelineId(pipelineId)
  , m_modes(modes)
  , m_mode{}
  , m_inputSampleRate(0)
  , m_outputSampleRate(0)
  , m_pAudioOutSink(nullptr)
{
}

ResultCode
IqPipeline::apply(const BandRfSettings* bandRfSettings, PipelineSettings* pipelineSettings)
{
  if (pipelineSettings != nullptr && bandRfSettings != nullptr) {
    LockGuard lock(m_settingsMutex);
    bool bandHasFrequency = bandRfSettings->hasFrequency();
    if (pipelineSettings->hasRfSettings() || bandHasFrequency) {
      PipelineRfSettings& rfSettings = pipelineSettings->rfSettings();
      if (rfSettings.hasFrequency() || bandHasFrequency) {
        applyNyquistLimits(bandRfSettings, &rfSettings);
        setOscillatorMixerFrequency(bandRfSettings, &rfSettings);
      }
    }
    // isMode() says that the settings hold a mode, not that it has changed, so
    // this is reached for every settings change, e.g. each step of the VFO
    // encoder. Applying a mode designs the IF filter, which takes about 10 ms
    // on the CM4 with the I/Q thread locked out.
    if (pipelineSettings->isMode() && needsMode(pipelineSettings->mode())) {
      setMode(pipelineSettings->mode());
    }
  }
  return ResultCode::OK;
}

bool
IqPipeline::needsMode(const Mode& mode) const
{
  return static_cast<Mode::Type>(m_mode.type) != mode.type()
    || m_mode.lo_cut != mode.loCut()
    || m_mode.hi_cut != mode.hiCut()
    || m_mode.offset != mode.offset()
    || m_modeInputSampleRate != m_inputSampleRate
    || m_modeOutputSampleRate != m_outputSampleRate;
}

void
IqPipeline::setOscillatorMixerFrequency(const BandRfSettings* bandRfSettings, const PipelineRfSettings* rfSettings)
{
  int64_t centreFreq = bandRfSettings->frequency();
  int64_t vfo = rfSettings->frequency();
  auto offset = static_cast<int32_t>(centreFreq - vfo);
  m_oscillatorMixer.setFrequency(offset);
}

