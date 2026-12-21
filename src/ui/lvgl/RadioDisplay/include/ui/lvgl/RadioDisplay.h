#pragma once
#include <ResultCode.h>
#include <settings/model/message/MessageSinkT.h>
#include <settings/model/radio/IRadioSettingsUpdater.h>
#include <settings/model/radio/RxMeteringMessage.h>
#include <settings/model/radio/iq/SpectrumMessage.h>
#include <settings/model/radio/iq/RxPipelineSettings.h>
#include <settings/model/meta/band/BandCategoryList.h>
#include <settings/model/meta/mode/ModeList.h>

#include "lvgl/lv_types.h"

#include <stm32h745i/drivers/bsp/disco/stm32h745i_discovery.h>

#include "settings/model/radio/ReceiverSettings.h"

//*****************************************************************************
// The LVGL front end. Everything here, including the sinks, must be called on
// the task that runs lv_timer_handler(). Messages are only valid for the
// duration of the call.
//*****************************************************************************
class RadioDisplay :
  public MessageSinkT<BandCategoryList>,
  public MessageSinkT<ModeList>,
  public MessageSinkT<SpectrumMessage>,
  public MessageSinkT<RxMeteringMessage>
{
public:
  RadioDisplay();

  void initialise(IRadioSettingsUpdater* radioUpdater);

  // Storage for the waterfall pixels instead of the LVGL heap; it must stay
  // valid for the life of the display. Call before or after start().
  void setWaterfallBuffer(void* buffer, uint32_t size);

  void start();

  // 'state' is the client's accumulated settings; 'changes' says what changed
  // (gate on its has_* presence) and only lives for the duration of the call.
  template<typename RadioSettingsT>
  ResultCode handleRadioSettingsChanged(const RadioSettingsT& state, const RadioSettingsT& changes);

  ResultCode applyMessage(BandCategoryList* bandCategoriesMessage) override;
  ResultCode applyMessage(ModeList* modesMessage) override;
  ResultCode applyMessage(SpectrumMessage* spectrumMessage) override;
  ResultCode applyMessage(RxMeteringMessage* metering) override;

private:
  void setBandButtonText(const char* band);
  void setModeButtonText(const char* mode);
  void setCentreFrequency(int32_t frequency);
  void setVfoFrequency(int32_t frequency);
  void setSignalStrength(float rssi);
  void setAgcSpeed(AgcSpeed agcSpeed);
  void setMode(const Mode& mode);
  void populateBandMenu(const makesdr_BandCategoryListPb& bands, bool flat);
  void populateModeMenu(const makesdr_ModeListPb& modes);
  // void setAmplitude(float dcShift);
  // void setPhase(float dcShift);
  // void setDcShift(float dcShift);

  void handleBandSelected(const char* band);
  void handleModeSelected(const char* mode);
  void handleAgcSpeedSelected(int agcEnum);
  void handleSpectrumClicked(int64_t frequency);
  void handleVolume(int volume);
  void handleVolumeMute(bool mute);

  void applyAfSettings(const AfSettings& afSettings);

  IRadioSettingsUpdater* m_radioUpdater;
  int32_t m_currentIqSampleRate;
  int32_t m_currentNumBins;
  int32_t m_currentCentreFrequency;
  lv_obj_t * m_screen;
  lv_obj_t * m_spectrumDisplay;
  void* m_waterfallBuffer;
  uint32_t m_waterfallBufferSize;
  lv_obj_t * m_bandMenu;
  lv_obj_t * m_modeMenu;
  bool m_suppressSubjectHandling;
  // lv_obj_t * m_amplitudeDisplay;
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
  if (state.hasReceiver()) {
    ReceiverSettings* receiver = state.receiver();
    if (receiver->hasAf()) {
      const AfSettings& afSettings = receiver->af();
      applyAfSettings(afSettings);
    }
  }

  using ActiveBandSettings = typename RadioSettingsT::ActiveBandSettings;
  using BandSettings = typename RadioSettingsT::BandSettings;

  if (changes.hasActiveBands()) {
    const ActiveBandSettings* activeBandSettings = changes.activeBands();
    if (activeBandSettings != nullptr && activeBandSettings->hasFocusBand()) {
      const BandSettings* bandSettings = activeBandSettings->focusBandSettings();

      if (bandSettings != nullptr) {
        setBandButtonText(bandSettings->getBand()->name().c_str());
        if (bandSettings->hasFocusPipeline()) {
          const BandRfSettings* bandRfSettings = bandSettings->rfSettings();
          if (bandRfSettings != nullptr && bandRfSettings->hasFrequency()) {
            setCentreFrequency(bandRfSettings->frequency());
          }
          const RxPipelineSettings* rxPipelineSettings = bandSettings->focusPipeline();
          if (rxPipelineSettings != nullptr) {
            if (rxPipelineSettings->hasAgcSpeed()) {
              setAgcSpeed(rxPipelineSettings->agcSpeed());
            }
            if (rxPipelineSettings->base().isMode()) {
              setMode(rxPipelineSettings->base().mode());

            }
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
