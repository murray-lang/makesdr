#include "ui/lvgl/RadioDisplay.h"
#include <lvgl_makesdr.h>
#include <widgets/spectrum_display/spectrum_display.h>
#include <widgets/band_menu/band_menu.h>
#include <widgets/mode_menu/mode_menu.h>
#include <etl/to_string.h>
#include <etl/format.h>

static etl::string<32> str;

RadioDisplay::RadioDisplay()
  : m_radioUpdater(nullptr)
  , m_currentIqSampleRate(0)
  , m_currentNumBins(0)
  , m_currentCentreFrequency(0)
  , m_screen(nullptr)
  , m_spectrumDisplay(nullptr)
  , m_waterfallBuffer(nullptr)
  , m_waterfallBufferSize(0)
  , m_bandMenu(nullptr)
  , m_modeMenu(nullptr)
  , m_suppressSubjectHandling(false)
{

}

void
RadioDisplay::initialise(IRadioSettingsUpdater* radioUpdater)
{
  m_radioUpdater = radioUpdater;
}

void
RadioDisplay::setWaterfallBuffer(void* buffer, uint32_t size)
{
  m_waterfallBuffer = buffer;
  m_waterfallBufferSize = size;
  if (m_spectrumDisplay != nullptr) {
    spectrum_display_set_waterfall_buffer(m_spectrumDisplay, buffer, size);
  }
}

void
RadioDisplay::start()
{
  lvgl_makesdr_init("");
  m_screen = radio_screen_create();
  lv_screen_load(m_screen);
  m_spectrumDisplay = lv_obj_find_by_name(m_screen, "spectrum_display");
  if (m_spectrumDisplay != nullptr && m_waterfallBuffer != nullptr) {
    spectrum_display_set_waterfall_buffer(m_spectrumDisplay, m_waterfallBuffer, m_waterfallBufferSize);
  }
  m_bandMenu = lv_obj_find_by_name(m_screen, "band_menu");
  m_modeMenu = lv_obj_find_by_name(m_screen, "mode_menu");
  // m_amplitudeDisplay = lv_obj_find_by_name(m_screen, "amplitude");
  // m_phaseDisplay = lv_obj_find_by_name(m_screen, "phase");
  // m_dcShiftDisplay = lv_obj_find_by_name(m_screen, "dc_shift");
  // lv_subject_add_observer() calls the observer immediately with the current
  // value which must not go to the radio as a request.
  m_suppressSubjectHandling = true;
  lv_subject_add_observer(subject_band, [](lv_observer_t* o, lv_subject_t* s) {
    auto* self = static_cast<RadioDisplay*>(lv_observer_get_user_data(o));
    self->handleBandSelected(lv_subject_get_string(s));
  }, this);

  lv_subject_add_observer(subject_mode, [](lv_observer_t* o, lv_subject_t* s) {
    auto* self = static_cast<RadioDisplay*>(lv_observer_get_user_data(o));
    self->handleModeSelected(lv_subject_get_string(s));
  }, this);

  if (m_spectrumDisplay != nullptr) {
    // A click on the panadapter or the waterfall; only ever from the user
    lv_obj_add_event_cb(m_spectrumDisplay, [](lv_event_t* e) {
      auto* self = static_cast<RadioDisplay*>(lv_event_get_user_data(e));
      self->handleSpectrumClicked(spectrum_display_get_clicked_frequency(lv_event_get_current_target_obj(e)));
    }, LV_EVENT_VALUE_CHANGED, this);
  }
  lv_subject_add_observer(subject_agc_speed, [](lv_observer_t* o, lv_subject_t* i) {
     auto* self = static_cast<RadioDisplay*>(lv_observer_get_user_data(o));
     self->handleAgcSpeedSelected(lv_subject_get_int(i));
   }, this);

  lv_subject_add_observer(subject_volume, [](lv_observer_t* o, lv_subject_t* i) {
     auto* self = static_cast<RadioDisplay*>(lv_observer_get_user_data(o));
     self->handleVolume(lv_subject_get_int(i));
   }, this);

  lv_subject_add_observer(subject_volume_mute, [](lv_observer_t* o, lv_subject_t* i) {
     auto* self = static_cast<RadioDisplay*>(lv_observer_get_user_data(o));
     self->handleVolumeMute(lv_subject_get_int(i) != 0);
   }, this);

  m_suppressSubjectHandling = false;
}

void
RadioDisplay::handleBandSelected(const char* band)
{
  if (m_radioUpdater != nullptr && !m_suppressSubjectHandling) {
    m_radioUpdater->selectBand(band, true);
  }
}

void
RadioDisplay::handleModeSelected(const char* mode)
{
  if (m_radioUpdater != nullptr && !m_suppressSubjectHandling) {
    Mode::Type modeType = Mode::typeFromString(mode);
    m_radioUpdater->setFocusMode(modeType, true);
  }
}

void
RadioDisplay::handleAgcSpeedSelected(int agcEnum)
{
  if (m_radioUpdater != nullptr && !m_suppressSubjectHandling) {
    m_radioUpdater->setFocusAgc(static_cast<AgcSpeed>(agcEnum), true);
  }
}


void
RadioDisplay::handleSpectrumClicked(int64_t frequency)
{
  // Until the centre frequency is known the display's frequencies are relative
  if (m_radioUpdater != nullptr && m_currentCentreFrequency > 0 && frequency > 0) {
    m_radioUpdater->setFocusPipelineFrequency(frequency, true);
  }
}

void
RadioDisplay::handleVolume(int volume)
{
  if (m_radioUpdater != nullptr && !m_suppressSubjectHandling) {
    m_radioUpdater->setRxVolume(static_cast<float>(volume) / 100.0f, true);
  }
}

void
RadioDisplay::handleVolumeMute(bool mute)
{
  if (m_radioUpdater != nullptr && !m_suppressSubjectHandling) {
    m_radioUpdater->muteRxVolume(mute, true);
  }
}


void
RadioDisplay::setBandButtonText(const char* band)
{
  // Reported by the radio: display it, don't echo it back as a request.
  m_suppressSubjectHandling = true;
  lv_subject_set_string(subject_band, band);
  m_suppressSubjectHandling = false;
}

void
RadioDisplay::setModeButtonText(const char* mode)
{
  // Reported by the radio: display it, don't echo it back as a request.
  m_suppressSubjectHandling = true;
  lv_subject_set_string(subject_mode, mode);
  m_suppressSubjectHandling = false;
}

void
RadioDisplay::setAgcSpeed(AgcSpeed agcSpeed)
{
  m_suppressSubjectHandling = true;
  lv_subject_set_int(subject_agc_speed, static_cast<int>(agcSpeed));
  m_suppressSubjectHandling = false;
}

void
RadioDisplay::setCentreFrequency(int32_t frequency)
{
  m_currentCentreFrequency = frequency;
  lv_subject_set_int(subject_centre_frequency, static_cast<int>(frequency));
}

void
RadioDisplay::setVfoFrequency(int32_t frequency)
{
  lv_subject_set_int(subject_frequency, static_cast<int>(frequency));
}

void
RadioDisplay::setSignalStrength(float rssi)
{
  lv_subject_set_int(subject_rssi, static_cast<int>(rssi));
}

void
RadioDisplay::setMode(const Mode& mode)
{
  setModeButtonText(mode.name().c_str());
  spectrum_display_set_passband(m_spectrumDisplay, mode.loCut(), mode.hiCut());
}

void
RadioDisplay::populateBandMenu(const makesdr_BandCategoryListPb& bandCategories, bool flat)
{
  // static: only ever called on the LVGL thread, and ~1.7 KB is a lot for its stack
  static band_menu_item_t bands[MAX_BAND_CATEGORIES * MAX_BANDS_PER_CATEGORY];   // sized from the .options limits
  static band_menu_item_t cats[MAX_BAND_CATEGORIES];
  uint16_t nBands = 0;

  for (pb_size_t c = 0; c < bandCategories.categories_count; ++c) {
    const auto& pc = bandCategories.categories[c];
    const uint16_t first = nBands;
    if (pc.has_bands) {
      for (pb_size_t b = 0; b < pc.bands.bands_count; ++b) {
        const auto& pbb = pc.bands.bands[b];
        bands[nBands++] = { pbb.name, pbb.label, nullptr, 0 };
      }
    }
    cats[c] = { pc.name, pc.label, &bands[first], static_cast<uint16_t>(nBands - first) };
  }

  if (flat) {
    band_menu_set_items(m_bandMenu, bands, nBands);
  } else {
    band_menu_set_items(m_bandMenu, cats, bandCategories.categories_count);
  }
}

void
RadioDisplay::populateModeMenu(const makesdr_ModeListPb& modes)
{
  if (m_modeMenu == nullptr) return;
  // The widget copies the strings, so this only has to last for the call.
  mode_menu_item_t items[sizeof(modes.modes) / sizeof(modes.modes[0])];   // sized from the .options limit
  uint16_t nModes = 0;

  for (pb_size_t m = 0; m < modes.modes_count; ++m) {
    const auto& pm = modes.modes[m];
    items[nModes++] = { pm.name, pm.label };
  }
  mode_menu_set_items(m_modeMenu, items, nModes);
}


// void
// RadioDisplay::setAmplitude(float dcShift)
// {
//   etl::format_to(str, "{:.6f}", dcShift);
//
//   lv_label_set_text(m_amplitudeDisplay, str.c_str());
// }
//
// void
// RadioDisplay::setPhase(float dcShift)
// {
//   etl::format_to(str, "{:.6f}", dcShift);
//
//   lv_label_set_text(m_phaseDisplay, str.c_str());
// }
//
// void
// RadioDisplay::setDcShift(float dcShift)
// {
//   etl::format_to(str, "{:.6f}", dcShift);
//
//   lv_label_set_text(m_dcShiftDisplay, str.c_str());
// }

ResultCode
RadioDisplay::applyMessage(BandCategoryList* bandCategories)
{
  if (bandCategories != nullptr) {
    populateBandMenu(bandCategories->body(), false);
  }
  return ResultCode::OK;
}

ResultCode
RadioDisplay::applyMessage(ModeList* modes)
{
  if (modes != nullptr) {
    populateModeMenu(modes->body());
  }
  return ResultCode::OK;
}

ResultCode
RadioDisplay::applyMessage(RxMeteringMessage* metering)
{
  if (metering != nullptr) {
    setSignalStrength(metering->rssiDbFs());
  }
  return ResultCode::OK;
}

ResultCode
RadioDisplay::applyMessage(SpectrumMessage* spectrumMessage)
{
  if (spectrumMessage == nullptr) return ResultCode::OK;
  m_currentIqSampleRate = spectrumMessage->sampleRate();
  const makesdr_SpectrumPb_bins_t& bins = spectrumMessage->bins();
  m_currentNumBins = bins.size;

  if (m_spectrumDisplay == nullptr) return ResultCode::OK;

  spectrum_display_set_spectrum(m_spectrumDisplay, bins.bytes, bins.size,
                                m_currentCentreFrequency, static_cast<uint32_t>(m_currentIqSampleRate));
  return ResultCode::OK;
}

void
RadioDisplay::applyAfSettings(const AfSettings& afSettings)
{
  if (afSettings.hasVolume()) {
    int32_t volume = std::min<int32_t>(afSettings.volume()*100.0, 100);
    m_suppressSubjectHandling = true;
    lv_subject_set_int(subject_volume, volume);
    m_suppressSubjectHandling = false;
  }
}
