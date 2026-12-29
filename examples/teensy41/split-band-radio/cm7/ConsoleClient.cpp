#include "ConsoleClient.h"

#include "board.h"
#include "fsl_debug_console.h"
#include "fsl_lpuart.h"
#include "teensy41/diagnostics/Diagnostics.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <cstring>

namespace
{
  constexpr uint32_t SETTLED_MS = 200;

  // Keep the wanted signal away from the FunCube's DC spike, at its centre frequency, and
  // within the flat part of its 192 kHz.
  constexpr int64_t CENTRE_OFFSET_HZ = 24000;
  constexpr int64_t MIN_OFFSET_HZ = 10000;
  constexpr int64_t MAX_OFFSET_HZ = 80000;
  constexpr int64_t MAX_DUAL_OFFSET_HZ = 88000; // for two stations far apart, near its edges

  constexpr Mode::Type MODES[] = { Mode::Type::AMN, Mode::Type::AMW, Mode::Type::LSB, Mode::Type::USB,
                                   Mode::Type::CWU, Mode::Type::FMN };
}

ConsoleClient::ConsoleClient(RadioDisplay& display) :
  m_display(display)
{
  m_display.initialise(&m_client);
  m_client.connectModesSink(&m_display);
  m_client.connectBandsSink(&m_display);
  m_client.connectSettingsListener(this);
  m_client.connectSpectrumSink(this);
  m_client.connectRxMeteringSink(this);
}

ResultCode
ConsoleClient::start()
{
  printHelp();
  const ResultCode rc = m_client.start();
  if (rc != ResultCode::OK) {
    return rc;
  }
  return m_client.requestAll(); // modes, bands and settings; the replies come through run()
}

void
ConsoleClient::run(uint32_t waitMs)
{
  m_client.waitAndDispatch(waitMs);

  if (m_bandChanged) {
    m_bandChanged = false;
    moveOffCentre();
  }
  // Not for every step of a slider: printing holds up the display
  if (m_print && TaskDispatcher::nowMs() - m_changedMs >= SETTLED_MS) {
    m_print = false;
    printSettings();
  }
  if ((LPUART_GetStatusFlags(LPUART6) & kLPUART_RxDataRegFullFlag) != 0U) {
    handleKey(static_cast<char>(LPUART_ReadByte(LPUART6)));
  }
}

// ---- From the radio ----

void
ConsoleClient::radioSettingsChanged(const RadioSettings& state, const RadioSettings& changes)
{
  m_display.handleRadioSettingsChanged<RadioSettings>(state, changes);
  if (state.receiver()->hasAf() && state.receiver()->af().hasVolume()) {
    m_volume = state.receiver()->af().volume();
  }
  // Whether changed from here or the display, and for the first band too
  const char* pBand = state.body().active_bands.band_1.band_or_request.band.name;
  if (std::strcmp(pBand, m_band) != 0) {
    std::strncpy(m_band, pBand, sizeof(m_band) - 1);
    m_bandChanged = true;
  }
  m_print = true;
  m_changedMs = TaskDispatcher::nowMs();
}

ResultCode
ConsoleClient::applyMessage(SpectrumMessage* pMessage)
{
  constexpr int32_t HALF = MONITOR_FFT_SIZE / 2;
  constexpr int32_t DC_BINS = 5;
  if (pMessage == nullptr) {
    return ResultCode::OK;
  }
  const uint8_t* pBins = pMessage->bins().bytes;
  int32_t best = 0;
  for (int32_t i = 0; i < 2 * HALF; ++i) {
    if (std::abs(i - HALF) > DC_BINS && pBins[i] > pBins[best]) {
      best = i;
    }
  }
  m_peakDb = pMessage->floor() + pBins[best] * (pMessage->ceiling() - pMessage->floor()) / 255.0f;
  m_peakOffsetHz = (best - HALF) * static_cast<int32_t>(pMessage->sampleRate()) / (2 * HALF);
  return m_display.applyMessage(pMessage);
}

ResultCode
ConsoleClient::applyMessage(RxMeteringMessage* pMessage)
{
  if (pMessage != nullptr) {
    m_signalDb = pMessage->rssiDbFs();
    m_agcGainDb = pMessage->agcGainDb();
  }
  return m_display.applyMessage(pMessage);
}

// ---- To the radio ----

ConsoleClient::Tuning
ConsoleClient::tuning() const
{
  const auto& band = m_client.settings().body().active_bands.band_1;
  return {
    .centreHz = band.rf.frequency.value,
    .vfoHz = { band.pipeline_a.base.rf.frequency.value, band.pipeline_b.base.rf.frequency.value },
    .dual = band.is_multi_pipeline,
    .focus = (band.focus_pipeline_id == makesdr_PipelineId_PIPELINE_B) ? 1U : 0U
  };
}

void
ConsoleClient::check(ResultCode rc)
{
  if (rc != ResultCode::OK) {
    PRINTF("request failed (code %d)\r\n", static_cast<int>(rc));
  }
}

/** Tunes the pipeline in focus, moving the FunCube only if it must: that interrupts both. */
void
ConsoleClient::tuneTo(int64_t hz)
{
  const Tuning now = tuning();
  const int64_t other = now.vfoHz[1U - now.focus];
  const auto suits = [&](int64_t centre, int64_t maxOffset) {
    const auto inRange = [&](int64_t f) {
      const int64_t offset = std::llabs(f - centre);
      return offset >= MIN_OFFSET_HZ && offset <= maxOffset;
    };
    return inRange(hz) && (!now.dual || inRange(other));
  };
  if (!suits(now.centreHz, now.dual ? MAX_DUAL_OFFSET_HZ : MAX_OFFSET_HZ)) {
    int64_t centre = hz - CENTRE_OFFSET_HZ;
    if (now.dual) {
      // Somewhere that suits both, if there is anywhere
      const int64_t candidates[] = { std::min(hz, other) - CENTRE_OFFSET_HZ, (hz + other) / 2 };
      const auto* pSuitable = std::find_if(std::begin(candidates), std::end(candidates),
                                           [&](int64_t c) { return suits(c, MAX_DUAL_OFFSET_HZ); });
      if (pSuitable != std::end(candidates)) {
        centre = *pSuitable;
      }
      else {
        PRINTF("%c is now out of reach: A and B must be within %u kHz\r\n", now.focus == 0 ? 'B' : 'A',
               (unsigned)(2 * MAX_DUAL_OFFSET_HZ / 1000));
      }
    }
    check(m_client.setCentreFrequency(centre, false));
  }
  check(m_client.setFocusPipelineFrequency(hz, true));
}

/** A band's defaults put the signal right at the centre. */
void
ConsoleClient::moveOffCentre()
{
  const Tuning now = tuning();
  if (std::llabs(now.vfoHz[now.focus] - now.centreHz) < MIN_OFFSET_HZ) {
    check(m_client.setCentreFrequency(now.vfoHz[now.focus] - CENTRE_OFFSET_HZ, true));
  }
}

void
ConsoleClient::selectBand(int32_t direction)
{
  // All categories' bands as one list, from which to take the next one along
  const makesdr_BandPb* pFirst = nullptr;
  const makesdr_BandPb* pLast = nullptr;
  const makesdr_BandPb* pBefore = nullptr;
  const makesdr_BandPb* pAfter = nullptr;
  bool found = false;
  const char* pNow = m_client.settings().body().active_bands.band_1.band_or_request.band.name;
  const auto& list = m_client.bands().body();
  for (uint32_t c = 0; c < list.categories_count; ++c) {
    for (uint32_t b = 0; b < list.categories[c].bands.bands_count; ++b) {
      const makesdr_BandPb* pBand = &list.categories[c].bands.bands[b];
      pFirst = (pFirst == nullptr) ? pBand : pFirst;
      if (found && pAfter == nullptr) {
        pAfter = pBand;
      }
      if (std::strcmp(pBand->name, pNow) == 0) {
        found = true;
        pBefore = pLast;
      }
      pLast = pBand;
    }
  }
  const makesdr_BandPb* pNew = (direction > 0) ? (pAfter != nullptr ? pAfter : pFirst) : (pBefore != nullptr ? pBefore : pLast);
  if (pNew == nullptr) {
    PRINTF("no bands\r\n");
    return;
  }
  check(m_client.selectBand(pNew->name, true));
}

// ---- Console ----

void
ConsoleClient::printHelp()
{
  PRINTF("keys: <kHz> Enter = tune, , . = -/+ 1 kHz, < > = -/+ 10 kHz, b B = next/last band, m = mode, - + = volume\r\n"
         "      d = dual on/off (A left, B right), f = focus A/B, p = profile the CPU, h = help\r\n");
}

void
ConsoleClient::printSettings() const
{
  const auto& band = m_client.settings().body().active_bands.band_1;
  const Tuning now = tuning();
  PRINTF("%s, FunCube at %u.%03u kHz, volume %d%%:", band.band_or_request.band.label, (unsigned)(now.centreHz / 1000),
         (unsigned)(now.centreHz % 1000), (int)std::lround(m_volume * 100.0f));
  const makesdr_RxPipelineSettingsPb* pipelines[] = { &band.pipeline_a, &band.pipeline_b };
  for (uint32_t i = 0; i < (now.dual ? 2U : 1U); ++i) {
    const uint32_t which = now.dual ? i : now.focus;
    PRINTF("  %c%s %u.%03u kHz %s", 'A' + (int)which, (now.dual && which == now.focus) ? "*" : "",
           (unsigned)(now.vfoHz[which] / 1000), (unsigned)(now.vfoHz[which] % 1000),
           pipelines[which]->base.mode_or_request.mode.label);
  }
  PRINTF("\r\n");
}

void
ConsoleClient::printSignal() const
{
  PRINTF("S %d AGC %d dB | peak %d dB at %u kHz", (int)std::lround(m_signalDb), (int)std::lround(m_agcGainDb),
         (int)std::lround(m_peakDb), (unsigned)((tuning().centreHz + m_peakOffsetHz) / 1000));
}

void
ConsoleClient::handleKey(char key)
{
  if (key >= '0' && key <= '9') {
    m_entry = std::min<uint32_t>(m_entry, 9999999U) * 10U + static_cast<uint32_t>(key - '0');
    m_entering = true;
    PUTCHAR(key);
    return;
  }
  if (m_entering) {
    const int64_t hz = static_cast<int64_t>(m_entry) * 1000;
    m_entering = false;
    m_entry = 0;
    PRINTF("\r\n");
    if (key == '\r' || key == '\n') {
      tuneTo(hz);
      return;
    }
  }
  const Tuning now = tuning();
  const int64_t vfo = now.vfoHz[now.focus];
  switch (key) {
    case ',':
      tuneTo(vfo - 1000);
      break;
    case '.':
      tuneTo(vfo + 1000);
      break;
    case '<':
      tuneTo(vfo - 10000);
      break;
    case '>':
      tuneTo(vfo + 10000);
      break;
    case 'b':
      selectBand(1);
      break;
    case 'B':
      selectBand(-1);
      break;
    case 'm': {
      const auto& band = m_client.settings().body().active_bands.band_1;
      const auto& pipeline = (now.focus == 1) ? band.pipeline_b : band.pipeline_a;
      const auto type = static_cast<Mode::Type>(pipeline.base.mode_or_request.mode.type);
      const auto* pMode = std::find(std::begin(MODES), std::end(MODES), type);
      const bool wrap = pMode == std::end(MODES) || pMode + 1 == std::end(MODES);
      check(m_client.setFocusMode(wrap ? MODES[0] : pMode[1], true));
      break;
    }
    case '-':
    case '+':
      check(m_client.setRxVolume(std::clamp(m_volume + ((key == '+') ? 0.05f : -0.05f), 0.0f, 1.0f), true));
      break;
    case 'd':
      if (now.dual) {
        check(m_client.closePipeline(SplitBandId::One, now.focus == 1 ? PipelineId::A : PipelineId::B, true));
      }
      else {
        check(m_client.setMultiPipeline(SplitBandId::One, true, true));
      }
      break;
    case 'f':
      if (now.dual) {
        check(m_client.setFocusPipeline(SplitBandId::One, now.focus == 1 ? PipelineId::A : PipelineId::B, true));
      }
      else {
        PRINTF("press d first, for two pipelines\r\n");
      }
      break;
    case 'p':
      teensy41::diagnostics::profile(3);
      break;
    case 'h':
      printHelp();
      break;
    default:
      break;
  }
}
