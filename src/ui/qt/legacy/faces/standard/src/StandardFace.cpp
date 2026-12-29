//
// Created by murray on 27/1/26.
//

#include "StandardFace.h"
#include "ui_StandardFace.h"          // generated from StandardFace.ui
// #include "../factory/RegisterFace.h"
#include <ui/qt/widgets/QtChartTheme.h>
#include <ui/qt/widgets/QtPanadapter.h>
#include <ui/qt/widgets/QtWaterfall.h>
#include <ui/qt/widgets/QtFrequencyPanel.h>
#include <ui/qt/widgets/QtSMeter.h>
#include <ui/qt/faces/RegisterFace.h>
#include <QStyle>



StandardFace::StandardFace(QWidget* parent)
  : FaceBase(parent)
  , ui(std::make_unique<Ui::StandardFace>())
  , m_pRadioSettingsUpdater(nullptr)
  , m_pPanadapter(nullptr)
  , m_pWaterfall(nullptr)
  , m_reportedIqSampleRate(0)
  , m_pSmeter(nullptr)
  , m_rssiMinDbFs(-114.0f)
  , m_rssiMaxDbFs(-20.0f)
{
  ui->setupUi(this);
  setAttribute(Qt::WA_StyledBackground, true);
  // qDebug() << "StandardFace objectName:" << this->objectName()
  //          << "class:" << this->metaObject()->className();
}

StandardFace::~StandardFace()
{
  delete m_pPanadapter;
}

void StandardFace::initialise(const IRadioSettingsView* pRadioSettings, IRadioSettingsUpdater* updater)
{
  m_pRadioSettingsUpdater = updater;

  FaceBase::initialise(pRadioSettings, updater);
  auto* chartTheme = new QtChartTheme(this);
  chartTheme->setObjectName("chartTheme");
  chartTheme->setFixedSize(0, 0); // User can't see it, but Style Engine will style it

  m_pPanadapter = new QtPanadapter(this, "panadapterView", "chartTheme");
  m_pPanadapter->initialise();

  connect(m_pPanadapter, &QtPanadapter::frequencySelected, this, &StandardFace::frequencySelected);

  if (ui->waterfallSlot != nullptr) {
    auto* l = new QVBoxLayout(ui->waterfallSlot);
    l->setContentsMargins(0, 0, 0, 0);
    l->setSpacing(0);
    m_pWaterfall = new QtWaterfall(ui->waterfallSlot);
    m_pWaterfall->setObjectName("waterfall");
    m_pWaterfall->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    l->addWidget(m_pWaterfall);

    connect(m_pWaterfall, &QtWaterfall::frequencySelected, this, &StandardFace::frequencySelected);
    connect(m_pPanadapter, &QtPanadapter::plotAreaMarginsChanged, m_pWaterfall, &QtWaterfall::setPlotMargins);
  }

  if (ui->sMeterSlot != nullptr && m_pSmeter == nullptr) {

    if (ui->sMeterSlot->layout() == nullptr) {
      auto* l = new QVBoxLayout(ui->sMeterSlot);
      l->setContentsMargins(0, 0, 0, 0);
      l->setSpacing(0);
    }
    m_pSmeter = new QtSMeter(ui->sMeterSlot);
    m_pSmeter->setObjectName("sMeter");

    m_pSmeter->setReferenceDbFs(-60.0f);
    m_pSmeter->setOrientation(Qt::Horizontal);

    m_pSmeter->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    // m_pSmeter->style()->polish(m_pSmeter);
    // m_pSmeter->update();
    // m_pSmeter->setMinimumHeight(18);
    // m_pSmeter->setMaximumHeight(24);

    ui->sMeterSlot->layout()->addWidget(m_pSmeter);
  }

  // ui->volumeSlider->setRange(0, 100);
  // ui->volumeSlider->setValue(100);

  // The frequency panel's layout depends on the radio's traits, which aren't known
  // until it has reported its settings.
  if (pRadioSettings != nullptr) {
    createFrequencyPanel(pRadioSettings->traits());
    if (m_pFrequencyPanel != nullptr) {
      m_pFrequencyPanel->initialise(pRadioSettings->state());
    }
  }
}

void StandardFace::createFrequencyPanel(const RadioSettingsTraits& traits)
{
  // Centered frequency readout in grid row 2
  if (ui->frequencyReadoutSlot != nullptr && m_pFrequencyPanel == nullptr) {
    auto* slotLayout = new QHBoxLayout(ui->frequencyReadoutSlot);
    slotLayout->setContentsMargins(0, 0, 0, 0);

    m_pFrequencyPanel = new QtFrequencyPanel(traits, m_radioUpdater, ui->frequencyReadoutSlot);
    slotLayout->addWidget(m_pFrequencyPanel);
  }
}

void StandardFace::handleRxMetering(const RxMeteringMessage* metering)
{
  if (m_pSmeter && metering) {
    m_pSmeter->setReading(metering->rssiDbFs(), metering->agcGainDb());
  }
}

void
StandardFace::frequencySelected(uint64_t frequency)
{
  if (m_pRadioSettingsUpdater != nullptr) {
    m_pRadioSettingsUpdater->setFocusPipelineFrequency(frequency, true);
  }
}

void StandardFace::handleRadioSettingsChanged(const IRadioSettingsView* pRadioSettings)
{
  if (pRadioSettings == nullptr) return;

  if (const IBandSettingsView* focusBand = pRadioSettings->focusBandSettings()) {
    const BandRfSettings* rfSettings = pRadioSettings->focusBandRf();
    if (rfSettings != nullptr && m_reportedIqSampleRate > 0) {
      auto centreFrequency = static_cast<int64_t>(rfSettings->frequency());
      int64_t xMin = centreFrequency - (m_reportedIqSampleRate / 2);
      int64_t xMax = centreFrequency + (m_reportedIqSampleRate / 2);
      m_pPanadapter->setSeriesXMinMax(xMin, xMax);
    }
    updatePanadapter(focusBand);
  }
  if (m_pFrequencyPanel == nullptr) {
    // First settings: lay the panel out for this radio from the full state.
    createFrequencyPanel(pRadioSettings->traits());
    if (m_pFrequencyPanel != nullptr) {
      m_pFrequencyPanel->initialise(pRadioSettings->state());
    }
  } else {
    m_pFrequencyPanel->applyRadioSettings(pRadioSettings);
  }
}

void StandardFace::updatePanadapter(const IBandSettingsView* bandSettings)
{
  const RxPipelineSettings* rxPipelineASettings = bandSettings->pipeline(PipelineId::A);
  updateCursor(VfoId::A, rxPipelineASettings);

  if (bandSettings->isMultiPipeline()) {
    const RxPipelineSettings* rxPipelineBSettings = bandSettings->pipeline(PipelineId::B);
    m_pPanadapter->showCursorB(true);
    updateCursor(VfoId::B, rxPipelineBSettings);
  } else {
    m_pPanadapter->showCursorB(false);
  }
}

void
StandardFace::updateCursor(VfoId vfoId, const RxPipelineSettings* rxPipelineSettings)
{
  if (rxPipelineSettings == nullptr) {
    return;
  }
  const PipelineRfSettings& rfSettings = rxPipelineSettings->base().rfSettings();
  int64_t vfo = rfSettings.frequency();
  const Mode& mode = rxPipelineSettings->base().mode();
  if (vfoId == VfoId::A) {
    m_pPanadapter->updateCursorPositionA(vfo, mode.loCut(), mode.hiCut());
  } else {
    m_pPanadapter->updateCursorPositionB(vfo, mode.loCut(), mode.hiCut());
  }
}

// void
// StandardFace::handleReceiverIq(
//   const RadioSettings* pRadioSettings,
//   const ComplexSamplesBuffer* data,
//   uint32_t length,
//   uint32_t sampleRate)
// {
//
//   m_reportedIqSampleRate = sampleRate;
//   const typename RadioSettings::ActiveBandSettings* activeBandSettings = pRadioSettings->activeBands();
//   if (!activeBandSettings->hasFocusBand()) {
//     return;
//   }
//   const typename RadioSettings::BandSettings* bandSettings = activeBandSettings->focusBandSettings();
//   if (bandSettings != nullptr && bandSettings->hasRfSettings()) {
//     const BandRfSettings* rfSettings = bandSettings->rfSettings();
//     if (rfSettings->hasFrequency()) {
//       int64_t centreFrequency = rfSettings->frequency();
//       uint32_t xMin = centreFrequency - (sampleRate / 2);
//       uint32_t xMax = centreFrequency + (sampleRate / 2);
//       m_pPanadapter->setSeriesXMinMax(xMin, xMax);
//
//       // One FFT, streamed to every spectrum view
//       RealSamplesBuffer spectrum(length);
//       m_pPanadapter->powerSpectrum(*data, length, spectrum);
//       m_pPanadapter->plot(spectrum.data(), length, sampleRate, centreFrequency, true);
//       if (m_pWaterfall != nullptr) {
//         m_pWaterfall->addSpectrum(&spectrum, sampleRate, centreFrequency, true);
//       }
//     }
//   }
// }

void StandardFace::handleSpectrum(const IRadioSettingsView* pRadioSettings, const SpectrumMessage* spectrumMessage)
{
  if (pRadioSettings == nullptr || spectrumMessage == nullptr) return;

  m_reportedIqSampleRate = spectrumMessage->sampleRate();
  const BandRfSettings* rfSettings = pRadioSettings->focusBandRf();
  if (rfSettings != nullptr) {
    // Not gated on hasFrequency(): these are the accumulated settings, not changes
    int64_t centreFrequency = rfSettings->frequency();
    uint32_t xMin = centreFrequency - (m_reportedIqSampleRate / 2);
    uint32_t xMax = centreFrequency + (m_reportedIqSampleRate / 2);
    m_pPanadapter->setSeriesXMinMax(xMin, xMax);

    // One FFT, streamed to every spectrum view
    m_pPanadapter->plot(spectrumMessage, centreFrequency);
    if (m_pWaterfall != nullptr) {
      m_pWaterfall->addSpectrum(spectrumMessage, centreFrequency);
      // m_pWaterfall->addSpectrum(bins.bytes, bins.size, m_reportedIqSampleRate, centreFrequency, true);
    }
  }
}

// void
// StandardFace::handleReceiverAudio(const RealSamplesMax* data, uint32_t length, uint32_t sampleRate)
// {
//   m_pTimeSeriesChart->plot(*data, length);
// }
//
// void
// StandardFace::handleTransmitterIq(
//   RadioSettings* pRadioSettings,
//   const ComplexSamplesMax* data,
//   uint32_t length,
//   uint32_t sampleRate)
// {
//   m_reportedIqSampleRate = sampleRate;
//   TxPipelineSettings* txPipelineSettings = pRadioSettings->getTxPipelineSettings();
//   if (txPipelineSettings != nullptr) {
//     const RfSettings& rfSettings = txPipelineSettings->getRfSettings();
//     uint32_t centreFrequency = rfSettings.getCentreFrequency();
//     uint32_t xMin = centreFrequency - (sampleRate / 2);
//     uint32_t xMax = centreFrequency + (sampleRate / 2);
//
//     m_pPanadapter->setSeriesXMinMax(xMin, xMax);
//     m_pPanadapter->plot(data, length, sampleRate, centreFrequency, true);
//   }
//
//   m_pTimeSeriesChart->plot(*data, length);
// }
//
// void
// StandardFace::handleTransmitterAudio(const RealSamplesMax* data, uint32_t length, uint32_t sampleRate)
// {
//   m_pTimeSeriesChart->plot(*data, length);
// }

REGISTER_FACE(StandardFace, "standard");