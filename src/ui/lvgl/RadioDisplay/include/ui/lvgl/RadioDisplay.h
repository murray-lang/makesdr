#pragma once
#include <ResultCode.h>
#include <settings/model/message/MessageSinkT.h>
#include <settings/model/radio/IRadioSettingsUpdater.h>
#include <settings/model/radio/RxMeteringMessage.h>
#include <settings/model/radio/iq/SpectrumMessage.h>
#include <settings/model/radio/iq/RxPipelineSettings.h>

#include "lvgl/lv_types.h"

#include <stm32h745i/drivers/bsp/disco/stm32h745i_discovery.h>

//*****************************************************************************
// The LVGL front end. Everything here, including the sinks, must be called on
// the task that runs lv_timer_handler(). Messages are only valid for the
// duration of the call.
//*****************************************************************************
class RadioDisplay :
  public MessageSinkT<SpectrumMessage>,
  public MessageSinkT<RxMeteringMessage>
{
public:
  RadioDisplay();

  void initialise(IRadioSettingsUpdater* radioUpdater);

  void start();

  // 'state' is the client's accumulated settings; 'changes' says what changed
  // (gate on its has_* presence) and only lives for the duration of the call.
  template<typename RadioSettingsT>
  ResultCode handleRadioSettingsChanged(const RadioSettingsT& state, const RadioSettingsT& changes);

  ResultCode applyMessage(SpectrumMessage* spectrumMessage) override;
  ResultCode applyMessage(RxMeteringMessage* metering) override;

private:

  void setCentreFrequency(int32_t frequency);
  void setVfoFrequency(int32_t frequency);
  void setPanadapterCursor();
  // void setAmplitude(float dcShift);
  // void setPhase(float dcShift);
  // void setDcShift(float dcShift);

  IRadioSettingsUpdater* m_radioUpdater;
  int32_t m_currentIqSampleRate;
  int32_t m_currentNumBins;
  int32_t m_currentCentreFrequency;
  int32_t m_currentVfoFrequency;
  lv_obj_t * m_screen;
  lv_obj_t * m_panadapter;
  lv_obj_t * m_vfoDisplay;
  lv_obj_t * m_centreFrequencyDisplay;
  // lv_obj_t * m_amplitudeDisplay;
  // lv_obj_t * m_phaseDisplay;
  // lv_obj_t * m_dcShiftDisplay;

};

// Defined here rather than in the .cpp so it instantiates for whatever
// settings type the application uses.
template<typename RadioSettingsT>
ResultCode
RadioDisplay::handleRadioSettingsChanged(const RadioSettingsT& state, const RadioSettingsT& changes)
{
  (void)changes;
  using ActiveBandSettings = typename RadioSettingsT::ActiveBandSettings;
  using BandSettings = typename RadioSettingsT::BandSettings;

  if (changes.hasActiveBands()) {
    const ActiveBandSettings* activeBandSettings = changes.activeBands();
    if (activeBandSettings != nullptr && activeBandSettings->hasFocusBand()) {
      const BandSettings* bandSettings = activeBandSettings->focusBandSettings();

      if (bandSettings != nullptr && bandSettings->hasFocusPipeline()) {
        const BandRfSettings* bandRfSettings = bandSettings->rfSettings();
        if (bandRfSettings != nullptr && bandRfSettings->hasFrequency()) {
          setCentreFrequency(bandRfSettings->frequency());
        }
        if (bandSettings->hasFocusPipeline()) {
          const RxPipelineSettings* rxPipelineSettings = bandSettings->focusPipeline();
          if (rxPipelineSettings != nullptr) {
            const PipelineRfSettings& pipelineRfSettings = rxPipelineSettings->base().rfSettings();
            if (pipelineRfSettings.hasFrequency()) {
              setVfoFrequency(pipelineRfSettings.frequency());
            }
            // const PipelineSettings& pipelineSettings = rxPipelineSettings->base();
            // if (pipelineSettings.hasIqCorrectionSettings()) {
            //   const IqCorrectionSettings& corrections = pipelineSettings.iqCorrectionSettings();
            //
            //   if (corrections.hasDcShift()) {
            //     setDcShift(corrections.dcShift());
            //   }
            //   if (corrections.hasAmplitude()) {
            //     setAmplitude(corrections.amplitude());
            //   }
            //   if (corrections.hasPhase()) {
            //     setPhase(corrections.phase());
            //   }
            // }
          }
        }
      }
    }
  }

  return ResultCode::OK;
}
