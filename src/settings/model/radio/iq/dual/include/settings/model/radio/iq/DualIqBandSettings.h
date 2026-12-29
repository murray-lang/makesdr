#pragma once

#include <settings/model/radio/PipelineId.h>
#include <settings/model/radio/WithBandT.h>
#include <settings/model/radio/BandRfSettings.h>
#include <settings/model/radio/IfSettings.h>
#include <settings/model/proto/RadioSettings.pb.h>
#include <settings/model/radio/iq/RxPipelineSettings.h>

#include <settings/model/radio/IApplyBandDefaults.h>
#include <settings/model/radio/BandSettingsDefaults.h>

#include "DualIqBandSettingsCache.h"


class DualIqBandSettings
  : public WithBandT<
    makesdr_DualIqBandSettingsPb,
    &makesdr_DualIqBandSettingsPb_msg,
    makesdr_DualIqBandSettingsPb_band_request_tag,
    makesdr_DualIqBandSettingsPb_band_tag,
    DualIqBandSettingsCache
  >
  , public IApplyBandDefaults
  , public BandSettingsDefaults
{
public:

  using Proto = makesdr_DualIqBandSettingsPb;

  DualIqBandSettings(Proto& rawSettings);

  [[nodiscard]] const Band * getBand() const { return &m_band; }
  [[nodiscard]] const Mode* getFocusMode() const;
  [[nodiscard]] bool hasRfSettings() const { return m_rawSettings.has_rf; }
  BandRfSettings* rfSettings() { return &m_rfSettings; }
  [[nodiscard]] const BandRfSettings* rfSettings() const { return &m_rfSettings; }

  [[nodiscard]] bool hasIfSettings() const { return m_rawSettings.has_if_; }
  [[nodiscard]] IfSettings* ifSettings() { return &m_ifSettings; }
  [[nodiscard]] const IfSettings* ifSettings() const { return &m_ifSettings; }

  [[nodiscard]] bool hasFocusPipelineId() const { return m_rawSettings.has_focus_pipeline_id; }
  [[nodiscard]] PipelineId focusPipelineId() const
  {
    return static_cast<PipelineId>(m_rawSettings.focus_pipeline_id);
  }
  [[nodiscard]] bool hasFocusPipeline() const;

  RxPipelineSettings* focusPipeline();
  [[nodiscard]] const RxPipelineSettings* focusPipeline() const
  {
    return const_cast<DualIqBandSettings*>(this)->focusPipeline();
  }

  [[nodiscard]] bool hasPipeline(PipelineId pipelineId) const;
  /**
   * Marks a pipeline's RF settings as changed. They are when the band's (centre) frequency is:
   * the pipeline's offset from it is different, and its frequency may have to be limited.
   */
  void setPipelineRfPresent(PipelineId pipelineId)
  {
    const bool isA = pipelineId == PipelineId::A;
    (isA ? m_rawSettings.has_pipeline_a : m_rawSettings.has_pipeline_b) = true;
    auto& pipeline = isA ? m_rawSettings.pipeline_a : m_rawSettings.pipeline_b;
    pipeline.has_base = true;
    pipeline.base.has_rf = true;
    pipeline.base.rf.has_frequency = true;
  }
  RxPipelineSettings* pipeline(PipelineId pipelineId);
  [[nodiscard]] const RxPipelineSettings* pipeline(PipelineId pipelineId) const
  {
    return const_cast<DualIqBandSettings*>(this)->pipeline(pipelineId);
  }

  [[nodiscard]] bool hasIsMultiPipeline() const { return m_rawSettings.has_is_multi_pipeline; }
  // The value whether or not it has changed: see hasIsMultiPipeline() for that
  [[nodiscard]] bool isMultiPipeline() const { return m_rawSettings.is_multi_pipeline; }

  ResultCode updateIndirectField(const FieldUpdate &settingUpdate, uint32_t startingAtIndex);

  ResultCode autoComplete(const BandCategoryList* bands, const ModeList* modes, DualIqBandSettingsCache* cache);
  ResultCode autoComplete(
    const FieldUpdate& setting,
    uint32_t startIndex,
    const BandCategoryList* bands,
    const ModeList* modes,
    DualIqBandSettingsCache* cache
    );

  ResultCode autoCompleteMultiPipeline();

  ResultCode applyBandDefaults(const Band& band, const BandCategoryList* bands, const ModeList* modes) override;

  // [[nodiscard]] bool hasPipelineA() const { return m_rawSettings.has_pipeline_a; }
  // RxPipelineSettings& pipelineA() { return m_pipeline_a; }
  // [[nodiscard]] const RxPipelineSettings& pipelineA() const { return m_pipeline_a; }
  //
  // [[nodiscard]] bool hasPipelineB() const { return m_rawSettings.has_pipeline_b; }
  // RxPipelineSettings& pipelineB() { return m_pipeline_b; }
  // [[nodiscard]] const RxPipelineSettings& pipelineB() const { return m_pipeline_b; }



protected:
  Proto& m_rawSettings;
  BandRfSettings m_rfSettings;
  IfSettings m_ifSettings;
  RxPipelineSettings m_pipeline_a;
  RxPipelineSettings m_pipeline_b;
};
