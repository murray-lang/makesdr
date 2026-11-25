#include "ui/lvgl/RadioDisplay.h"
#include <lvgl_stm32h745i_disco_ui_project.h>
#include <widgets/panadapter/panadapter.h>
#include <widgets/frequency_display/frequency_display.h>
#include <etl/to_string.h>
#include <etl/format.h>

static etl::string<32> str;

RadioDisplay::RadioDisplay()
  : m_radioUpdater(nullptr)
  , m_screen(nullptr)
  , m_panadapter(nullptr)
  , m_frequencyDisplay(nullptr)
  , m_dcShiftDisplay(nullptr)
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
  lvgl_stm32h745i_disco_ui_project_init("");
  m_screen = radio_screen_create();
  lv_screen_load(m_screen);
  m_panadapter = lv_obj_find_by_name(m_screen, "panadapter");
  m_frequencyDisplay = lv_obj_find_by_name(m_screen, "frequency");
  m_amplitudeDisplay = lv_obj_find_by_name(m_screen, "amplitude");
  m_phaseDisplay = lv_obj_find_by_name(m_screen, "phase");
  m_dcShiftDisplay = lv_obj_find_by_name(m_screen, "dc_shift");
}

void
RadioDisplay::setFrequency(int32_t frequency)
{
  if (m_frequencyDisplay == nullptr) return;
  frequency_display_set_frequency(m_frequencyDisplay, frequency);
}

void
RadioDisplay::setAmplitude(float dcShift)
{
  etl::format_to(str, "{:.6f}", dcShift);

  lv_label_set_text(m_amplitudeDisplay, str.c_str());
}

void
RadioDisplay::setPhase(float dcShift)
{
  etl::format_to(str, "{:.6f}", dcShift);

  lv_label_set_text(m_phaseDisplay, str.c_str());
}

void
RadioDisplay::setDcShift(float dcShift)
{
  etl::format_to(str, "{:.6f}", dcShift);

  lv_label_set_text(m_dcShiftDisplay, str.c_str());
}

ResultCode
RadioDisplay::applyMessage(RxMeteringMessage* metering)
{
  (void)metering;
  return ResultCode::OK;
}

ResultCode
RadioDisplay::applyMessage(SpectrumMessage* spectrumMessage)
{
  if (spectrumMessage == nullptr || m_panadapter == nullptr) return ResultCode::OK;

  const makesdr_SpectrumPb_bins_t& bins = spectrumMessage->bins();

  // panadapter_set_bins() copies the bins into the chart
  const lv_image_dsc_t binsAsImage = { .data_size = bins.size, .data = bins.bytes };

  panadapter_set_bins(m_panadapter, &binsAsImage);
  return ResultCode::OK;
}
