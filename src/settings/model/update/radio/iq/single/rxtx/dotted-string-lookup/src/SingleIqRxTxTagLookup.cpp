#include <settings/model/update/CommonTagLookup.h>
#include <settings/model/proto/RadioSettings.pb.h>

const FieldEntry iq_corrections_fields[] = {
  {"amplitude", 1001, steppable_fields},
  {"phase", 1002, steppable_fields},
  {"dc_shift", 1003, steppable_fields},
  {nullptr, 0,  nullptr}
};

const FieldEntry pipeline_rf_fields[] = {
  {"frequency", makesdr_PipelineRfSettingsPb_frequency_tag,  steppable_fields},
  {"max_negative_offset", makesdr_PipelineRfSettingsPb_max_negative_offset_tag,  nullptr},
  {"max_positive_offset", makesdr_PipelineRfSettingsPb_max_positive_offset_tag,  nullptr},
  {nullptr, 0,  nullptr}
};

const FieldEntry transmitter_fields[] = {
  {"mic", makesdr_TransmitterSettingsPb_mic_tag,  af_fields},
  {nullptr, 0,  nullptr}
};

const FieldEntry pipeline_fields[] = {
  {"mode_request", makesdr_PipelineSettingsPb_mode_request_tag, nullptr, false, true},
  {"mode", makesdr_PipelineSettingsPb_mode_tag,  mode_fields},
  {"rf", makesdr_PipelineSettingsPb_rf_tag,  pipeline_rf_fields},
  {"iq_corrections", makesdr_PipelineSettingsPb_iq_corrections_tag,  iq_corrections_fields},
  {nullptr, 0,  nullptr}
};

const FieldEntry rx_pipeline_fields[] = {
  {"base", makesdr_RxPipelineSettingsPb_base_tag,  pipeline_fields},
  {"mute", makesdr_RxPipelineSettingsPb_mute_tag,  nullptr},
  {"agc_speed", makesdr_RxPipelineSettingsPb_agc_speed_tag,  nullptr},
  {nullptr, 0,  nullptr}
};

const FieldEntry tx_pipeline_fields[] = {
  {"base", makesdr_TxPipelineSettingsPb_base_tag,  pipeline_fields},
  {nullptr, 0,  nullptr}
};

const FieldEntry band_settings_fields[] = {
  {"band_request", makesdr_SingleIqBandSettingsPb_band_request_tag, nullptr, false, true},
  {"band", makesdr_SingleIqBandSettingsPb_band_tag,  band_fields},
  {"rf", makesdr_SingleIqBandSettingsPb_rf_tag,  band_rf_fields},
  {"if", makesdr_SingleIqBandSettingsPb_if_tag,  if_fields},
  {"focus_pipeline", makesdr_SingleIqBandSettingsPb_focus_pipeline_tag,  rx_pipeline_fields},
  {nullptr, 0,  nullptr}
};

const FieldEntry active_bands_fields[] = {
  {"focus_band", makesdr_SingleIqActiveBandSettingsPb_focus_band_tag,  band_settings_fields},
  {nullptr, 0,  nullptr}
};

extern const FieldEntry single_iq_rxtx_radio_fields[] = {
  {"active_bands", makesdr_SingleIqRxTxSettingsPb_active_bands_tag,  active_bands_fields},
  {"receiver", makesdr_SingleIqRxTxSettingsPb_receiver_tag,  receiver_fields},
  {"transmitter", makesdr_SingleIqRxTxSettingsPb_transmitter_tag,  transmitter_fields},
  {"ptt", makesdr_SingleIqRxTxSettingsPb_ptt_tag,  nullptr},
  {nullptr, 0,  nullptr}  // Sentinel
};
