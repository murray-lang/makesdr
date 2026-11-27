#include "ui/lvgl/RadioDisplay.h"
#include <lvgl_makesdr_project.h>
#include <widgets/panadapter/panadapter.h>
#include <widgets/frequency_display_large/frequency_display_large.h>
#include <widgets/frequency_display_small/frequency_display_small.h>
#include <etl/to_string.h>
#include <etl/format.h>

static etl::string<32> str;

RadioDisplay::RadioDisplay()
  : m_radioUpdater(nullptr)
  , m_currentIqSampleRate(0)
  , m_currentNumBins(0)
  , m_currentCentreFrequency(0)
  , m_currentVfoFrequency(0)
  , m_screen(nullptr)
  , m_panadapter(nullptr)
  , m_vfoDisplay(nullptr)
  , m_centreFrequencyDisplay(nullptr)
{

}

void
RadioDisplay::initialise(IRadioSettingsUpdater* radioUpdater)
{
  m_radioUpdater = radioUpdater;
}

void
RadioDisplay::start()
{
  lvgl_makesdr_project_init("");
  m_screen = radio_screen_create();
  lv_screen_load(m_screen);
  m_panadapter = lv_obj_find_by_name(m_screen, "panadapter");
  m_vfoDisplay = lv_obj_find_by_name(m_screen, "vfo");
  m_centreFrequencyDisplay = lv_obj_find_by_name(m_screen, "centre_frequency");
  // m_amplitudeDisplay = lv_obj_find_by_name(m_screen, "amplitude");
  // m_phaseDisplay = lv_obj_find_by_name(m_screen, "phase");
  // m_dcShiftDisplay = lv_obj_find_by_name(m_screen, "dc_shift");
}

void
RadioDisplay::setCentreFrequency(int32_t frequency)
{
  m_currentCentreFrequency = frequency;
  if (m_centreFrequencyDisplay == nullptr) return;
  frequency_display_small_set_frequency(m_centreFrequencyDisplay, frequency);
  setPanadapterCursor();
}

void
RadioDisplay::setVfoFrequency(int32_t frequency)
{
  m_currentVfoFrequency = frequency;
  if (m_vfoDisplay == nullptr) return;
  frequency_display_large_set_frequency(m_vfoDisplay, frequency);
  setPanadapterCursor();
}

void
RadioDisplay::setPanadapterCursor()
{
  if (m_currentCentreFrequency > 0 && m_currentVfoFrequency > 0 && m_currentIqSampleRate > 0 && m_currentNumBins > 0) {
    int32_t offsetFrequency = m_currentVfoFrequency - m_currentCentreFrequency;
    int samplesPerBin = (m_currentIqSampleRate * 2) / m_currentNumBins;
    int32_t offsetBins = offsetFrequency / samplesPerBin;
    panadapter_set_cursor(m_panadapter, (m_currentNumBins / 2) + offsetBins);
  }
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
RadioDisplay::applyMessage(RxMeteringMessage* metering)
{
  (void)metering;
  return ResultCode::OK;
}

ResultCode
RadioDisplay::applyMessage(SpectrumMessage* spectrumMessage)
{
  if (spectrumMessage == nullptr) return ResultCode::OK;
  m_currentIqSampleRate = spectrumMessage->sampleRate();
  const makesdr_SpectrumPb_bins_t& bins = spectrumMessage->bins();
  m_currentNumBins = bins.size;

  if (m_panadapter == nullptr) return ResultCode::OK;

  const lv_image_dsc_t binsAsImage = { .data_size = bins.size, .data = bins.bytes };

  panadapter_set_bins(m_panadapter, &binsAsImage);
  return ResultCode::OK;
}
