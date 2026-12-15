#pragma once
#include <settings/model/update/FieldDescriptor.h>

// Auto-generated pre-resolved field descriptors.
// Do not edit: regenerate with settings-model-update-all-resolved-generator.
//
// Every path is generated. Each is an inline constexpr constant, so only
// those actually used are emitted (as read-only data); the rest cost nothing.

namespace SplitBandDualIqRxTxResolved
{
// active_bands
inline constexpr FieldDescriptor active_bands{FieldPath{2}, false, false};
// active_bands.focus_band
inline constexpr FieldDescriptor active_bands_focus_band{FieldPath{2, 1}, false, true};
// active_bands.focus_band.band_request
inline constexpr FieldDescriptor active_bands_focus_band_band_request{FieldPath{2, 1, 1}, true, true};
// active_bands.focus_band.band
inline constexpr FieldDescriptor active_bands_focus_band_band{FieldPath{2, 1, 2}, false, true};
// active_bands.focus_band.band.name
inline constexpr FieldDescriptor active_bands_focus_band_band_name{FieldPath{2, 1, 2, 1}, false, true};
// active_bands.focus_band.band.label
inline constexpr FieldDescriptor active_bands_focus_band_band_label{FieldPath{2, 1, 2, 2}, false, true};
// active_bands.focus_band.band.lowest_frequency
inline constexpr FieldDescriptor active_bands_focus_band_band_lowest_frequency{FieldPath{2, 1, 2, 3}, false, true};
// active_bands.focus_band.band.highest_frequency
inline constexpr FieldDescriptor active_bands_focus_band_band_highest_frequency{FieldPath{2, 1, 2, 4}, false, true};
// active_bands.focus_band.band.landing_frequency
inline constexpr FieldDescriptor active_bands_focus_band_band_landing_frequency{FieldPath{2, 1, 2, 5}, false, true};
// active_bands.focus_band.band.default_fine_step
inline constexpr FieldDescriptor active_bands_focus_band_band_default_fine_step{FieldPath{2, 1, 2, 6}, false, true};
// active_bands.focus_band.band.default_coarse_step
inline constexpr FieldDescriptor active_bands_focus_band_band_default_coarse_step{FieldPath{2, 1, 2, 7}, false, true};
// active_bands.focus_band.band.default_mode
inline constexpr FieldDescriptor active_bands_focus_band_band_default_mode{FieldPath{2, 1, 2, 8}, false, true};
// active_bands.focus_band.band.default_mode.type
inline constexpr FieldDescriptor active_bands_focus_band_band_default_mode_type{FieldPath{2, 1, 2, 8, 1}, false, true};
// active_bands.focus_band.band.default_mode.name
inline constexpr FieldDescriptor active_bands_focus_band_band_default_mode_name{FieldPath{2, 1, 2, 8, 2}, false, true};
// active_bands.focus_band.band.default_mode.label
inline constexpr FieldDescriptor active_bands_focus_band_band_default_mode_label{FieldPath{2, 1, 2, 8, 3}, false, true};
// active_bands.focus_band.band.default_mode.lo_cut
inline constexpr FieldDescriptor active_bands_focus_band_band_default_mode_lo_cut{FieldPath{2, 1, 2, 8, 4}, false, true};
// active_bands.focus_band.band.default_mode.hi_cut
inline constexpr FieldDescriptor active_bands_focus_band_band_default_mode_hi_cut{FieldPath{2, 1, 2, 8, 5}, false, true};
// active_bands.focus_band.band.default_mode.offset
inline constexpr FieldDescriptor active_bands_focus_band_band_default_mode_offset{FieldPath{2, 1, 2, 8, 6}, false, true};
// active_bands.focus_band.rf
inline constexpr FieldDescriptor active_bands_focus_band_rf{FieldPath{2, 1, 5}, false, true};
// active_bands.focus_band.rf.frequency
inline constexpr FieldDescriptor active_bands_focus_band_rf_frequency{FieldPath{2, 1, 5, 1001}, false, true};
// active_bands.focus_band.rf.frequency.value
inline constexpr FieldDescriptor active_bands_focus_band_rf_frequency_value{FieldPath{2, 1, 5, 1001, 1}, false, true};
// active_bands.focus_band.rf.frequency.coarse_delta
inline constexpr FieldDescriptor active_bands_focus_band_rf_frequency_coarse_delta{FieldPath{2, 1, 5, 1001, 2}, false, true};
// active_bands.focus_band.rf.frequency.fine_delta
inline constexpr FieldDescriptor active_bands_focus_band_rf_frequency_fine_delta{FieldPath{2, 1, 5, 1001, 3}, false, true};
// active_bands.focus_band.rf.frequency.use_fine
inline constexpr FieldDescriptor active_bands_focus_band_rf_frequency_use_fine{FieldPath{2, 1, 5, 1001, 4}, false, true};
// active_bands.focus_band.rf.gain
inline constexpr FieldDescriptor active_bands_focus_band_rf_gain{FieldPath{2, 1, 5, 1002}, false, true};
// active_bands.focus_band.rf.gain.value
inline constexpr FieldDescriptor active_bands_focus_band_rf_gain_value{FieldPath{2, 1, 5, 1002, 1}, false, true};
// active_bands.focus_band.rf.gain.coarse_delta
inline constexpr FieldDescriptor active_bands_focus_band_rf_gain_coarse_delta{FieldPath{2, 1, 5, 1002, 2}, false, true};
// active_bands.focus_band.rf.gain.fine_delta
inline constexpr FieldDescriptor active_bands_focus_band_rf_gain_fine_delta{FieldPath{2, 1, 5, 1002, 3}, false, true};
// active_bands.focus_band.rf.gain.use_fine
inline constexpr FieldDescriptor active_bands_focus_band_rf_gain_use_fine{FieldPath{2, 1, 5, 1002, 4}, false, true};
// active_bands.focus_band.if
inline constexpr FieldDescriptor active_bands_focus_band_if{FieldPath{2, 1, 6}, false, true};
// active_bands.focus_band.if.gain
inline constexpr FieldDescriptor active_bands_focus_band_if_gain{FieldPath{2, 1, 6, 1001}, false, true};
// active_bands.focus_band.if.gain.value
inline constexpr FieldDescriptor active_bands_focus_band_if_gain_value{FieldPath{2, 1, 6, 1001, 1}, false, true};
// active_bands.focus_band.if.gain.coarse_delta
inline constexpr FieldDescriptor active_bands_focus_band_if_gain_coarse_delta{FieldPath{2, 1, 6, 1001, 2}, false, true};
// active_bands.focus_band.if.gain.fine_delta
inline constexpr FieldDescriptor active_bands_focus_band_if_gain_fine_delta{FieldPath{2, 1, 6, 1001, 3}, false, true};
// active_bands.focus_band.if.gain.use_fine
inline constexpr FieldDescriptor active_bands_focus_band_if_gain_use_fine{FieldPath{2, 1, 6, 1001, 4}, false, true};
// active_bands.focus_band.if.bandwidth
inline constexpr FieldDescriptor active_bands_focus_band_if_bandwidth{FieldPath{2, 1, 6, 2}, false, true};
// active_bands.focus_band.focus_pipeline
inline constexpr FieldDescriptor active_bands_focus_band_focus_pipeline{FieldPath{2, 1, 10}, false, true};
// active_bands.focus_band.focus_pipeline.base
inline constexpr FieldDescriptor active_bands_focus_band_focus_pipeline_base{FieldPath{2, 1, 10, 1}, false, true};
// active_bands.focus_band.focus_pipeline.base.mode_request
inline constexpr FieldDescriptor active_bands_focus_band_focus_pipeline_base_mode_request{FieldPath{2, 1, 10, 1, 1}, true, true};
// active_bands.focus_band.focus_pipeline.base.mode
inline constexpr FieldDescriptor active_bands_focus_band_focus_pipeline_base_mode{FieldPath{2, 1, 10, 1, 2}, false, true};
// active_bands.focus_band.focus_pipeline.base.mode.type
inline constexpr FieldDescriptor active_bands_focus_band_focus_pipeline_base_mode_type{FieldPath{2, 1, 10, 1, 2, 1}, false, true};
// active_bands.focus_band.focus_pipeline.base.mode.name
inline constexpr FieldDescriptor active_bands_focus_band_focus_pipeline_base_mode_name{FieldPath{2, 1, 10, 1, 2, 2}, false, true};
// active_bands.focus_band.focus_pipeline.base.mode.label
inline constexpr FieldDescriptor active_bands_focus_band_focus_pipeline_base_mode_label{FieldPath{2, 1, 10, 1, 2, 3}, false, true};
// active_bands.focus_band.focus_pipeline.base.mode.lo_cut
inline constexpr FieldDescriptor active_bands_focus_band_focus_pipeline_base_mode_lo_cut{FieldPath{2, 1, 10, 1, 2, 4}, false, true};
// active_bands.focus_band.focus_pipeline.base.mode.hi_cut
inline constexpr FieldDescriptor active_bands_focus_band_focus_pipeline_base_mode_hi_cut{FieldPath{2, 1, 10, 1, 2, 5}, false, true};
// active_bands.focus_band.focus_pipeline.base.mode.offset
inline constexpr FieldDescriptor active_bands_focus_band_focus_pipeline_base_mode_offset{FieldPath{2, 1, 10, 1, 2, 6}, false, true};
// active_bands.focus_band.focus_pipeline.base.rf
inline constexpr FieldDescriptor active_bands_focus_band_focus_pipeline_base_rf{FieldPath{2, 1, 10, 1, 3}, false, true};
// active_bands.focus_band.focus_pipeline.base.rf.frequency
inline constexpr FieldDescriptor active_bands_focus_band_focus_pipeline_base_rf_frequency{FieldPath{2, 1, 10, 1, 3, 1001}, false, true};
// active_bands.focus_band.focus_pipeline.base.rf.frequency.value
inline constexpr FieldDescriptor active_bands_focus_band_focus_pipeline_base_rf_frequency_value{FieldPath{2, 1, 10, 1, 3, 1001, 1}, false, true};
// active_bands.focus_band.focus_pipeline.base.rf.frequency.coarse_delta
inline constexpr FieldDescriptor active_bands_focus_band_focus_pipeline_base_rf_frequency_coarse_delta{FieldPath{2, 1, 10, 1, 3, 1001, 2}, false, true};
// active_bands.focus_band.focus_pipeline.base.rf.frequency.fine_delta
inline constexpr FieldDescriptor active_bands_focus_band_focus_pipeline_base_rf_frequency_fine_delta{FieldPath{2, 1, 10, 1, 3, 1001, 3}, false, true};
// active_bands.focus_band.focus_pipeline.base.rf.frequency.use_fine
inline constexpr FieldDescriptor active_bands_focus_band_focus_pipeline_base_rf_frequency_use_fine{FieldPath{2, 1, 10, 1, 3, 1001, 4}, false, true};
// active_bands.focus_band.focus_pipeline.base.rf.max_negative_offset
inline constexpr FieldDescriptor active_bands_focus_band_focus_pipeline_base_rf_max_negative_offset{FieldPath{2, 1, 10, 1, 3, 4}, false, true};
// active_bands.focus_band.focus_pipeline.base.rf.max_positive_offset
inline constexpr FieldDescriptor active_bands_focus_band_focus_pipeline_base_rf_max_positive_offset{FieldPath{2, 1, 10, 1, 3, 5}, false, true};
// active_bands.focus_band.focus_pipeline.base.iq_corrections
inline constexpr FieldDescriptor active_bands_focus_band_focus_pipeline_base_iq_corrections{FieldPath{2, 1, 10, 1, 4}, false, true};
// active_bands.focus_band.focus_pipeline.base.iq_corrections.amplitude
inline constexpr FieldDescriptor active_bands_focus_band_focus_pipeline_base_iq_corrections_amplitude{FieldPath{2, 1, 10, 1, 4, 1001}, false, true};
// active_bands.focus_band.focus_pipeline.base.iq_corrections.amplitude.value
inline constexpr FieldDescriptor active_bands_focus_band_focus_pipeline_base_iq_corrections_amplitude_value{FieldPath{2, 1, 10, 1, 4, 1001, 1}, false, true};
// active_bands.focus_band.focus_pipeline.base.iq_corrections.amplitude.coarse_delta
inline constexpr FieldDescriptor active_bands_focus_band_focus_pipeline_base_iq_corrections_amplitude_coarse_delta{FieldPath{2, 1, 10, 1, 4, 1001, 2}, false, true};
// active_bands.focus_band.focus_pipeline.base.iq_corrections.amplitude.fine_delta
inline constexpr FieldDescriptor active_bands_focus_band_focus_pipeline_base_iq_corrections_amplitude_fine_delta{FieldPath{2, 1, 10, 1, 4, 1001, 3}, false, true};
// active_bands.focus_band.focus_pipeline.base.iq_corrections.amplitude.use_fine
inline constexpr FieldDescriptor active_bands_focus_band_focus_pipeline_base_iq_corrections_amplitude_use_fine{FieldPath{2, 1, 10, 1, 4, 1001, 4}, false, true};
// active_bands.focus_band.focus_pipeline.base.iq_corrections.phase
inline constexpr FieldDescriptor active_bands_focus_band_focus_pipeline_base_iq_corrections_phase{FieldPath{2, 1, 10, 1, 4, 1002}, false, true};
// active_bands.focus_band.focus_pipeline.base.iq_corrections.phase.value
inline constexpr FieldDescriptor active_bands_focus_band_focus_pipeline_base_iq_corrections_phase_value{FieldPath{2, 1, 10, 1, 4, 1002, 1}, false, true};
// active_bands.focus_band.focus_pipeline.base.iq_corrections.phase.coarse_delta
inline constexpr FieldDescriptor active_bands_focus_band_focus_pipeline_base_iq_corrections_phase_coarse_delta{FieldPath{2, 1, 10, 1, 4, 1002, 2}, false, true};
// active_bands.focus_band.focus_pipeline.base.iq_corrections.phase.fine_delta
inline constexpr FieldDescriptor active_bands_focus_band_focus_pipeline_base_iq_corrections_phase_fine_delta{FieldPath{2, 1, 10, 1, 4, 1002, 3}, false, true};
// active_bands.focus_band.focus_pipeline.base.iq_corrections.phase.use_fine
inline constexpr FieldDescriptor active_bands_focus_band_focus_pipeline_base_iq_corrections_phase_use_fine{FieldPath{2, 1, 10, 1, 4, 1002, 4}, false, true};
// active_bands.focus_band.focus_pipeline.base.iq_corrections.dc_shift
inline constexpr FieldDescriptor active_bands_focus_band_focus_pipeline_base_iq_corrections_dc_shift{FieldPath{2, 1, 10, 1, 4, 1003}, false, true};
// active_bands.focus_band.focus_pipeline.base.iq_corrections.dc_shift.value
inline constexpr FieldDescriptor active_bands_focus_band_focus_pipeline_base_iq_corrections_dc_shift_value{FieldPath{2, 1, 10, 1, 4, 1003, 1}, false, true};
// active_bands.focus_band.focus_pipeline.base.iq_corrections.dc_shift.coarse_delta
inline constexpr FieldDescriptor active_bands_focus_band_focus_pipeline_base_iq_corrections_dc_shift_coarse_delta{FieldPath{2, 1, 10, 1, 4, 1003, 2}, false, true};
// active_bands.focus_band.focus_pipeline.base.iq_corrections.dc_shift.fine_delta
inline constexpr FieldDescriptor active_bands_focus_band_focus_pipeline_base_iq_corrections_dc_shift_fine_delta{FieldPath{2, 1, 10, 1, 4, 1003, 3}, false, true};
// active_bands.focus_band.focus_pipeline.base.iq_corrections.dc_shift.use_fine
inline constexpr FieldDescriptor active_bands_focus_band_focus_pipeline_base_iq_corrections_dc_shift_use_fine{FieldPath{2, 1, 10, 1, 4, 1003, 4}, false, true};
// active_bands.focus_band.focus_pipeline.mute
inline constexpr FieldDescriptor active_bands_focus_band_focus_pipeline_mute{FieldPath{2, 1, 10, 2}, false, true};
// active_bands.focus_band.focus_pipeline.agc_speed
inline constexpr FieldDescriptor active_bands_focus_band_focus_pipeline_agc_speed{FieldPath{2, 1, 10, 3}, false, true};
// active_bands.focus_band.pipeline_a
inline constexpr FieldDescriptor active_bands_focus_band_pipeline_a{FieldPath{2, 1, 11}, false, true};
// active_bands.focus_band.pipeline_a.base
inline constexpr FieldDescriptor active_bands_focus_band_pipeline_a_base{FieldPath{2, 1, 11, 1}, false, true};
// active_bands.focus_band.pipeline_a.base.mode_request
inline constexpr FieldDescriptor active_bands_focus_band_pipeline_a_base_mode_request{FieldPath{2, 1, 11, 1, 1}, true, true};
// active_bands.focus_band.pipeline_a.base.mode
inline constexpr FieldDescriptor active_bands_focus_band_pipeline_a_base_mode{FieldPath{2, 1, 11, 1, 2}, false, true};
// active_bands.focus_band.pipeline_a.base.mode.type
inline constexpr FieldDescriptor active_bands_focus_band_pipeline_a_base_mode_type{FieldPath{2, 1, 11, 1, 2, 1}, false, true};
// active_bands.focus_band.pipeline_a.base.mode.name
inline constexpr FieldDescriptor active_bands_focus_band_pipeline_a_base_mode_name{FieldPath{2, 1, 11, 1, 2, 2}, false, true};
// active_bands.focus_band.pipeline_a.base.mode.label
inline constexpr FieldDescriptor active_bands_focus_band_pipeline_a_base_mode_label{FieldPath{2, 1, 11, 1, 2, 3}, false, true};
// active_bands.focus_band.pipeline_a.base.mode.lo_cut
inline constexpr FieldDescriptor active_bands_focus_band_pipeline_a_base_mode_lo_cut{FieldPath{2, 1, 11, 1, 2, 4}, false, true};
// active_bands.focus_band.pipeline_a.base.mode.hi_cut
inline constexpr FieldDescriptor active_bands_focus_band_pipeline_a_base_mode_hi_cut{FieldPath{2, 1, 11, 1, 2, 5}, false, true};
// active_bands.focus_band.pipeline_a.base.mode.offset
inline constexpr FieldDescriptor active_bands_focus_band_pipeline_a_base_mode_offset{FieldPath{2, 1, 11, 1, 2, 6}, false, true};
// active_bands.focus_band.pipeline_a.base.rf
inline constexpr FieldDescriptor active_bands_focus_band_pipeline_a_base_rf{FieldPath{2, 1, 11, 1, 3}, false, true};
// active_bands.focus_band.pipeline_a.base.rf.frequency
inline constexpr FieldDescriptor active_bands_focus_band_pipeline_a_base_rf_frequency{FieldPath{2, 1, 11, 1, 3, 1001}, false, true};
// active_bands.focus_band.pipeline_a.base.rf.frequency.value
inline constexpr FieldDescriptor active_bands_focus_band_pipeline_a_base_rf_frequency_value{FieldPath{2, 1, 11, 1, 3, 1001, 1}, false, true};
// active_bands.focus_band.pipeline_a.base.rf.frequency.coarse_delta
inline constexpr FieldDescriptor active_bands_focus_band_pipeline_a_base_rf_frequency_coarse_delta{FieldPath{2, 1, 11, 1, 3, 1001, 2}, false, true};
// active_bands.focus_band.pipeline_a.base.rf.frequency.fine_delta
inline constexpr FieldDescriptor active_bands_focus_band_pipeline_a_base_rf_frequency_fine_delta{FieldPath{2, 1, 11, 1, 3, 1001, 3}, false, true};
// active_bands.focus_band.pipeline_a.base.rf.frequency.use_fine
inline constexpr FieldDescriptor active_bands_focus_band_pipeline_a_base_rf_frequency_use_fine{FieldPath{2, 1, 11, 1, 3, 1001, 4}, false, true};
// active_bands.focus_band.pipeline_a.base.rf.max_negative_offset
inline constexpr FieldDescriptor active_bands_focus_band_pipeline_a_base_rf_max_negative_offset{FieldPath{2, 1, 11, 1, 3, 4}, false, true};
// active_bands.focus_band.pipeline_a.base.rf.max_positive_offset
inline constexpr FieldDescriptor active_bands_focus_band_pipeline_a_base_rf_max_positive_offset{FieldPath{2, 1, 11, 1, 3, 5}, false, true};
// active_bands.focus_band.pipeline_a.base.iq_corrections
inline constexpr FieldDescriptor active_bands_focus_band_pipeline_a_base_iq_corrections{FieldPath{2, 1, 11, 1, 4}, false, true};
// active_bands.focus_band.pipeline_a.base.iq_corrections.amplitude
inline constexpr FieldDescriptor active_bands_focus_band_pipeline_a_base_iq_corrections_amplitude{FieldPath{2, 1, 11, 1, 4, 1001}, false, true};
// active_bands.focus_band.pipeline_a.base.iq_corrections.amplitude.value
inline constexpr FieldDescriptor active_bands_focus_band_pipeline_a_base_iq_corrections_amplitude_value{FieldPath{2, 1, 11, 1, 4, 1001, 1}, false, true};
// active_bands.focus_band.pipeline_a.base.iq_corrections.amplitude.coarse_delta
inline constexpr FieldDescriptor active_bands_focus_band_pipeline_a_base_iq_corrections_amplitude_coarse_delta{FieldPath{2, 1, 11, 1, 4, 1001, 2}, false, true};
// active_bands.focus_band.pipeline_a.base.iq_corrections.amplitude.fine_delta
inline constexpr FieldDescriptor active_bands_focus_band_pipeline_a_base_iq_corrections_amplitude_fine_delta{FieldPath{2, 1, 11, 1, 4, 1001, 3}, false, true};
// active_bands.focus_band.pipeline_a.base.iq_corrections.amplitude.use_fine
inline constexpr FieldDescriptor active_bands_focus_band_pipeline_a_base_iq_corrections_amplitude_use_fine{FieldPath{2, 1, 11, 1, 4, 1001, 4}, false, true};
// active_bands.focus_band.pipeline_a.base.iq_corrections.phase
inline constexpr FieldDescriptor active_bands_focus_band_pipeline_a_base_iq_corrections_phase{FieldPath{2, 1, 11, 1, 4, 1002}, false, true};
// active_bands.focus_band.pipeline_a.base.iq_corrections.phase.value
inline constexpr FieldDescriptor active_bands_focus_band_pipeline_a_base_iq_corrections_phase_value{FieldPath{2, 1, 11, 1, 4, 1002, 1}, false, true};
// active_bands.focus_band.pipeline_a.base.iq_corrections.phase.coarse_delta
inline constexpr FieldDescriptor active_bands_focus_band_pipeline_a_base_iq_corrections_phase_coarse_delta{FieldPath{2, 1, 11, 1, 4, 1002, 2}, false, true};
// active_bands.focus_band.pipeline_a.base.iq_corrections.phase.fine_delta
inline constexpr FieldDescriptor active_bands_focus_band_pipeline_a_base_iq_corrections_phase_fine_delta{FieldPath{2, 1, 11, 1, 4, 1002, 3}, false, true};
// active_bands.focus_band.pipeline_a.base.iq_corrections.phase.use_fine
inline constexpr FieldDescriptor active_bands_focus_band_pipeline_a_base_iq_corrections_phase_use_fine{FieldPath{2, 1, 11, 1, 4, 1002, 4}, false, true};
// active_bands.focus_band.pipeline_a.base.iq_corrections.dc_shift
inline constexpr FieldDescriptor active_bands_focus_band_pipeline_a_base_iq_corrections_dc_shift{FieldPath{2, 1, 11, 1, 4, 1003}, false, true};
// active_bands.focus_band.pipeline_a.base.iq_corrections.dc_shift.value
inline constexpr FieldDescriptor active_bands_focus_band_pipeline_a_base_iq_corrections_dc_shift_value{FieldPath{2, 1, 11, 1, 4, 1003, 1}, false, true};
// active_bands.focus_band.pipeline_a.base.iq_corrections.dc_shift.coarse_delta
inline constexpr FieldDescriptor active_bands_focus_band_pipeline_a_base_iq_corrections_dc_shift_coarse_delta{FieldPath{2, 1, 11, 1, 4, 1003, 2}, false, true};
// active_bands.focus_band.pipeline_a.base.iq_corrections.dc_shift.fine_delta
inline constexpr FieldDescriptor active_bands_focus_band_pipeline_a_base_iq_corrections_dc_shift_fine_delta{FieldPath{2, 1, 11, 1, 4, 1003, 3}, false, true};
// active_bands.focus_band.pipeline_a.base.iq_corrections.dc_shift.use_fine
inline constexpr FieldDescriptor active_bands_focus_band_pipeline_a_base_iq_corrections_dc_shift_use_fine{FieldPath{2, 1, 11, 1, 4, 1003, 4}, false, true};
// active_bands.focus_band.pipeline_a.mute
inline constexpr FieldDescriptor active_bands_focus_band_pipeline_a_mute{FieldPath{2, 1, 11, 2}, false, true};
// active_bands.focus_band.pipeline_a.agc_speed
inline constexpr FieldDescriptor active_bands_focus_band_pipeline_a_agc_speed{FieldPath{2, 1, 11, 3}, false, true};
// active_bands.focus_band.pipeline_b
inline constexpr FieldDescriptor active_bands_focus_band_pipeline_b{FieldPath{2, 1, 12}, false, true};
// active_bands.focus_band.pipeline_b.base
inline constexpr FieldDescriptor active_bands_focus_band_pipeline_b_base{FieldPath{2, 1, 12, 1}, false, true};
// active_bands.focus_band.pipeline_b.base.mode_request
inline constexpr FieldDescriptor active_bands_focus_band_pipeline_b_base_mode_request{FieldPath{2, 1, 12, 1, 1}, true, true};
// active_bands.focus_band.pipeline_b.base.mode
inline constexpr FieldDescriptor active_bands_focus_band_pipeline_b_base_mode{FieldPath{2, 1, 12, 1, 2}, false, true};
// active_bands.focus_band.pipeline_b.base.mode.type
inline constexpr FieldDescriptor active_bands_focus_band_pipeline_b_base_mode_type{FieldPath{2, 1, 12, 1, 2, 1}, false, true};
// active_bands.focus_band.pipeline_b.base.mode.name
inline constexpr FieldDescriptor active_bands_focus_band_pipeline_b_base_mode_name{FieldPath{2, 1, 12, 1, 2, 2}, false, true};
// active_bands.focus_band.pipeline_b.base.mode.label
inline constexpr FieldDescriptor active_bands_focus_band_pipeline_b_base_mode_label{FieldPath{2, 1, 12, 1, 2, 3}, false, true};
// active_bands.focus_band.pipeline_b.base.mode.lo_cut
inline constexpr FieldDescriptor active_bands_focus_band_pipeline_b_base_mode_lo_cut{FieldPath{2, 1, 12, 1, 2, 4}, false, true};
// active_bands.focus_band.pipeline_b.base.mode.hi_cut
inline constexpr FieldDescriptor active_bands_focus_band_pipeline_b_base_mode_hi_cut{FieldPath{2, 1, 12, 1, 2, 5}, false, true};
// active_bands.focus_band.pipeline_b.base.mode.offset
inline constexpr FieldDescriptor active_bands_focus_band_pipeline_b_base_mode_offset{FieldPath{2, 1, 12, 1, 2, 6}, false, true};
// active_bands.focus_band.pipeline_b.base.rf
inline constexpr FieldDescriptor active_bands_focus_band_pipeline_b_base_rf{FieldPath{2, 1, 12, 1, 3}, false, true};
// active_bands.focus_band.pipeline_b.base.rf.frequency
inline constexpr FieldDescriptor active_bands_focus_band_pipeline_b_base_rf_frequency{FieldPath{2, 1, 12, 1, 3, 1001}, false, true};
// active_bands.focus_band.pipeline_b.base.rf.frequency.value
inline constexpr FieldDescriptor active_bands_focus_band_pipeline_b_base_rf_frequency_value{FieldPath{2, 1, 12, 1, 3, 1001, 1}, false, true};
// active_bands.focus_band.pipeline_b.base.rf.frequency.coarse_delta
inline constexpr FieldDescriptor active_bands_focus_band_pipeline_b_base_rf_frequency_coarse_delta{FieldPath{2, 1, 12, 1, 3, 1001, 2}, false, true};
// active_bands.focus_band.pipeline_b.base.rf.frequency.fine_delta
inline constexpr FieldDescriptor active_bands_focus_band_pipeline_b_base_rf_frequency_fine_delta{FieldPath{2, 1, 12, 1, 3, 1001, 3}, false, true};
// active_bands.focus_band.pipeline_b.base.rf.frequency.use_fine
inline constexpr FieldDescriptor active_bands_focus_band_pipeline_b_base_rf_frequency_use_fine{FieldPath{2, 1, 12, 1, 3, 1001, 4}, false, true};
// active_bands.focus_band.pipeline_b.base.rf.max_negative_offset
inline constexpr FieldDescriptor active_bands_focus_band_pipeline_b_base_rf_max_negative_offset{FieldPath{2, 1, 12, 1, 3, 4}, false, true};
// active_bands.focus_band.pipeline_b.base.rf.max_positive_offset
inline constexpr FieldDescriptor active_bands_focus_band_pipeline_b_base_rf_max_positive_offset{FieldPath{2, 1, 12, 1, 3, 5}, false, true};
// active_bands.focus_band.pipeline_b.base.iq_corrections
inline constexpr FieldDescriptor active_bands_focus_band_pipeline_b_base_iq_corrections{FieldPath{2, 1, 12, 1, 4}, false, true};
// active_bands.focus_band.pipeline_b.base.iq_corrections.amplitude
inline constexpr FieldDescriptor active_bands_focus_band_pipeline_b_base_iq_corrections_amplitude{FieldPath{2, 1, 12, 1, 4, 1001}, false, true};
// active_bands.focus_band.pipeline_b.base.iq_corrections.amplitude.value
inline constexpr FieldDescriptor active_bands_focus_band_pipeline_b_base_iq_corrections_amplitude_value{FieldPath{2, 1, 12, 1, 4, 1001, 1}, false, true};
// active_bands.focus_band.pipeline_b.base.iq_corrections.amplitude.coarse_delta
inline constexpr FieldDescriptor active_bands_focus_band_pipeline_b_base_iq_corrections_amplitude_coarse_delta{FieldPath{2, 1, 12, 1, 4, 1001, 2}, false, true};
// active_bands.focus_band.pipeline_b.base.iq_corrections.amplitude.fine_delta
inline constexpr FieldDescriptor active_bands_focus_band_pipeline_b_base_iq_corrections_amplitude_fine_delta{FieldPath{2, 1, 12, 1, 4, 1001, 3}, false, true};
// active_bands.focus_band.pipeline_b.base.iq_corrections.amplitude.use_fine
inline constexpr FieldDescriptor active_bands_focus_band_pipeline_b_base_iq_corrections_amplitude_use_fine{FieldPath{2, 1, 12, 1, 4, 1001, 4}, false, true};
// active_bands.focus_band.pipeline_b.base.iq_corrections.phase
inline constexpr FieldDescriptor active_bands_focus_band_pipeline_b_base_iq_corrections_phase{FieldPath{2, 1, 12, 1, 4, 1002}, false, true};
// active_bands.focus_band.pipeline_b.base.iq_corrections.phase.value
inline constexpr FieldDescriptor active_bands_focus_band_pipeline_b_base_iq_corrections_phase_value{FieldPath{2, 1, 12, 1, 4, 1002, 1}, false, true};
// active_bands.focus_band.pipeline_b.base.iq_corrections.phase.coarse_delta
inline constexpr FieldDescriptor active_bands_focus_band_pipeline_b_base_iq_corrections_phase_coarse_delta{FieldPath{2, 1, 12, 1, 4, 1002, 2}, false, true};
// active_bands.focus_band.pipeline_b.base.iq_corrections.phase.fine_delta
inline constexpr FieldDescriptor active_bands_focus_band_pipeline_b_base_iq_corrections_phase_fine_delta{FieldPath{2, 1, 12, 1, 4, 1002, 3}, false, true};
// active_bands.focus_band.pipeline_b.base.iq_corrections.phase.use_fine
inline constexpr FieldDescriptor active_bands_focus_band_pipeline_b_base_iq_corrections_phase_use_fine{FieldPath{2, 1, 12, 1, 4, 1002, 4}, false, true};
// active_bands.focus_band.pipeline_b.base.iq_corrections.dc_shift
inline constexpr FieldDescriptor active_bands_focus_band_pipeline_b_base_iq_corrections_dc_shift{FieldPath{2, 1, 12, 1, 4, 1003}, false, true};
// active_bands.focus_band.pipeline_b.base.iq_corrections.dc_shift.value
inline constexpr FieldDescriptor active_bands_focus_band_pipeline_b_base_iq_corrections_dc_shift_value{FieldPath{2, 1, 12, 1, 4, 1003, 1}, false, true};
// active_bands.focus_band.pipeline_b.base.iq_corrections.dc_shift.coarse_delta
inline constexpr FieldDescriptor active_bands_focus_band_pipeline_b_base_iq_corrections_dc_shift_coarse_delta{FieldPath{2, 1, 12, 1, 4, 1003, 2}, false, true};
// active_bands.focus_band.pipeline_b.base.iq_corrections.dc_shift.fine_delta
inline constexpr FieldDescriptor active_bands_focus_band_pipeline_b_base_iq_corrections_dc_shift_fine_delta{FieldPath{2, 1, 12, 1, 4, 1003, 3}, false, true};
// active_bands.focus_band.pipeline_b.base.iq_corrections.dc_shift.use_fine
inline constexpr FieldDescriptor active_bands_focus_band_pipeline_b_base_iq_corrections_dc_shift_use_fine{FieldPath{2, 1, 12, 1, 4, 1003, 4}, false, true};
// active_bands.focus_band.pipeline_b.mute
inline constexpr FieldDescriptor active_bands_focus_band_pipeline_b_mute{FieldPath{2, 1, 12, 2}, false, true};
// active_bands.focus_band.pipeline_b.agc_speed
inline constexpr FieldDescriptor active_bands_focus_band_pipeline_b_agc_speed{FieldPath{2, 1, 12, 3}, false, true};
// active_bands.focus_band.is_multi_pipeline
inline constexpr FieldDescriptor active_bands_focus_band_is_multi_pipeline{FieldPath{2, 1, 13}, true, true};
// active_bands.focus_band.focus_pipeline_id
inline constexpr FieldDescriptor active_bands_focus_band_focus_pipeline_id{FieldPath{2, 1, 14}, false, true};
// active_bands.focus_band.tx_pipeline
inline constexpr FieldDescriptor active_bands_focus_band_tx_pipeline{FieldPath{2, 1, 15}, false, true};
// active_bands.focus_band.tx_pipeline.base
inline constexpr FieldDescriptor active_bands_focus_band_tx_pipeline_base{FieldPath{2, 1, 15, 1}, false, true};
// active_bands.focus_band.tx_pipeline.base.mode_request
inline constexpr FieldDescriptor active_bands_focus_band_tx_pipeline_base_mode_request{FieldPath{2, 1, 15, 1, 1}, true, true};
// active_bands.focus_band.tx_pipeline.base.mode
inline constexpr FieldDescriptor active_bands_focus_band_tx_pipeline_base_mode{FieldPath{2, 1, 15, 1, 2}, false, true};
// active_bands.focus_band.tx_pipeline.base.mode.type
inline constexpr FieldDescriptor active_bands_focus_band_tx_pipeline_base_mode_type{FieldPath{2, 1, 15, 1, 2, 1}, false, true};
// active_bands.focus_band.tx_pipeline.base.mode.name
inline constexpr FieldDescriptor active_bands_focus_band_tx_pipeline_base_mode_name{FieldPath{2, 1, 15, 1, 2, 2}, false, true};
// active_bands.focus_band.tx_pipeline.base.mode.label
inline constexpr FieldDescriptor active_bands_focus_band_tx_pipeline_base_mode_label{FieldPath{2, 1, 15, 1, 2, 3}, false, true};
// active_bands.focus_band.tx_pipeline.base.mode.lo_cut
inline constexpr FieldDescriptor active_bands_focus_band_tx_pipeline_base_mode_lo_cut{FieldPath{2, 1, 15, 1, 2, 4}, false, true};
// active_bands.focus_band.tx_pipeline.base.mode.hi_cut
inline constexpr FieldDescriptor active_bands_focus_band_tx_pipeline_base_mode_hi_cut{FieldPath{2, 1, 15, 1, 2, 5}, false, true};
// active_bands.focus_band.tx_pipeline.base.mode.offset
inline constexpr FieldDescriptor active_bands_focus_band_tx_pipeline_base_mode_offset{FieldPath{2, 1, 15, 1, 2, 6}, false, true};
// active_bands.focus_band.tx_pipeline.base.rf
inline constexpr FieldDescriptor active_bands_focus_band_tx_pipeline_base_rf{FieldPath{2, 1, 15, 1, 3}, false, true};
// active_bands.focus_band.tx_pipeline.base.rf.frequency
inline constexpr FieldDescriptor active_bands_focus_band_tx_pipeline_base_rf_frequency{FieldPath{2, 1, 15, 1, 3, 1001}, false, true};
// active_bands.focus_band.tx_pipeline.base.rf.frequency.value
inline constexpr FieldDescriptor active_bands_focus_band_tx_pipeline_base_rf_frequency_value{FieldPath{2, 1, 15, 1, 3, 1001, 1}, false, true};
// active_bands.focus_band.tx_pipeline.base.rf.frequency.coarse_delta
inline constexpr FieldDescriptor active_bands_focus_band_tx_pipeline_base_rf_frequency_coarse_delta{FieldPath{2, 1, 15, 1, 3, 1001, 2}, false, true};
// active_bands.focus_band.tx_pipeline.base.rf.frequency.fine_delta
inline constexpr FieldDescriptor active_bands_focus_band_tx_pipeline_base_rf_frequency_fine_delta{FieldPath{2, 1, 15, 1, 3, 1001, 3}, false, true};
// active_bands.focus_band.tx_pipeline.base.rf.frequency.use_fine
inline constexpr FieldDescriptor active_bands_focus_band_tx_pipeline_base_rf_frequency_use_fine{FieldPath{2, 1, 15, 1, 3, 1001, 4}, false, true};
// active_bands.focus_band.tx_pipeline.base.rf.max_negative_offset
inline constexpr FieldDescriptor active_bands_focus_band_tx_pipeline_base_rf_max_negative_offset{FieldPath{2, 1, 15, 1, 3, 4}, false, true};
// active_bands.focus_band.tx_pipeline.base.rf.max_positive_offset
inline constexpr FieldDescriptor active_bands_focus_band_tx_pipeline_base_rf_max_positive_offset{FieldPath{2, 1, 15, 1, 3, 5}, false, true};
// active_bands.focus_band.tx_pipeline.base.iq_corrections
inline constexpr FieldDescriptor active_bands_focus_band_tx_pipeline_base_iq_corrections{FieldPath{2, 1, 15, 1, 4}, false, true};
// active_bands.focus_band.tx_pipeline.base.iq_corrections.amplitude
inline constexpr FieldDescriptor active_bands_focus_band_tx_pipeline_base_iq_corrections_amplitude{FieldPath{2, 1, 15, 1, 4, 1001}, false, true};
// active_bands.focus_band.tx_pipeline.base.iq_corrections.amplitude.value
inline constexpr FieldDescriptor active_bands_focus_band_tx_pipeline_base_iq_corrections_amplitude_value{FieldPath{2, 1, 15, 1, 4, 1001, 1}, false, true};
// active_bands.focus_band.tx_pipeline.base.iq_corrections.amplitude.coarse_delta
inline constexpr FieldDescriptor active_bands_focus_band_tx_pipeline_base_iq_corrections_amplitude_coarse_delta{FieldPath{2, 1, 15, 1, 4, 1001, 2}, false, true};
// active_bands.focus_band.tx_pipeline.base.iq_corrections.amplitude.fine_delta
inline constexpr FieldDescriptor active_bands_focus_band_tx_pipeline_base_iq_corrections_amplitude_fine_delta{FieldPath{2, 1, 15, 1, 4, 1001, 3}, false, true};
// active_bands.focus_band.tx_pipeline.base.iq_corrections.amplitude.use_fine
inline constexpr FieldDescriptor active_bands_focus_band_tx_pipeline_base_iq_corrections_amplitude_use_fine{FieldPath{2, 1, 15, 1, 4, 1001, 4}, false, true};
// active_bands.focus_band.tx_pipeline.base.iq_corrections.phase
inline constexpr FieldDescriptor active_bands_focus_band_tx_pipeline_base_iq_corrections_phase{FieldPath{2, 1, 15, 1, 4, 1002}, false, true};
// active_bands.focus_band.tx_pipeline.base.iq_corrections.phase.value
inline constexpr FieldDescriptor active_bands_focus_band_tx_pipeline_base_iq_corrections_phase_value{FieldPath{2, 1, 15, 1, 4, 1002, 1}, false, true};
// active_bands.focus_band.tx_pipeline.base.iq_corrections.phase.coarse_delta
inline constexpr FieldDescriptor active_bands_focus_band_tx_pipeline_base_iq_corrections_phase_coarse_delta{FieldPath{2, 1, 15, 1, 4, 1002, 2}, false, true};
// active_bands.focus_band.tx_pipeline.base.iq_corrections.phase.fine_delta
inline constexpr FieldDescriptor active_bands_focus_band_tx_pipeline_base_iq_corrections_phase_fine_delta{FieldPath{2, 1, 15, 1, 4, 1002, 3}, false, true};
// active_bands.focus_band.tx_pipeline.base.iq_corrections.phase.use_fine
inline constexpr FieldDescriptor active_bands_focus_band_tx_pipeline_base_iq_corrections_phase_use_fine{FieldPath{2, 1, 15, 1, 4, 1002, 4}, false, true};
// active_bands.focus_band.tx_pipeline.base.iq_corrections.dc_shift
inline constexpr FieldDescriptor active_bands_focus_band_tx_pipeline_base_iq_corrections_dc_shift{FieldPath{2, 1, 15, 1, 4, 1003}, false, true};
// active_bands.focus_band.tx_pipeline.base.iq_corrections.dc_shift.value
inline constexpr FieldDescriptor active_bands_focus_band_tx_pipeline_base_iq_corrections_dc_shift_value{FieldPath{2, 1, 15, 1, 4, 1003, 1}, false, true};
// active_bands.focus_band.tx_pipeline.base.iq_corrections.dc_shift.coarse_delta
inline constexpr FieldDescriptor active_bands_focus_band_tx_pipeline_base_iq_corrections_dc_shift_coarse_delta{FieldPath{2, 1, 15, 1, 4, 1003, 2}, false, true};
// active_bands.focus_band.tx_pipeline.base.iq_corrections.dc_shift.fine_delta
inline constexpr FieldDescriptor active_bands_focus_band_tx_pipeline_base_iq_corrections_dc_shift_fine_delta{FieldPath{2, 1, 15, 1, 4, 1003, 3}, false, true};
// active_bands.focus_band.tx_pipeline.base.iq_corrections.dc_shift.use_fine
inline constexpr FieldDescriptor active_bands_focus_band_tx_pipeline_base_iq_corrections_dc_shift_use_fine{FieldPath{2, 1, 15, 1, 4, 1003, 4}, false, true};
// active_bands.focus_band.tx_pipeline_id
inline constexpr FieldDescriptor active_bands_focus_band_tx_pipeline_id{FieldPath{2, 1, 16}, false, true};
// active_bands.band_1
inline constexpr FieldDescriptor active_bands_band_1{FieldPath{2, 2}, false, false};
// active_bands.band_1.band_request
inline constexpr FieldDescriptor active_bands_band_1_band_request{FieldPath{2, 2, 1}, true, false};
// active_bands.band_1.band
inline constexpr FieldDescriptor active_bands_band_1_band{FieldPath{2, 2, 2}, false, false};
// active_bands.band_1.band.name
inline constexpr FieldDescriptor active_bands_band_1_band_name{FieldPath{2, 2, 2, 1}, false, false};
// active_bands.band_1.band.label
inline constexpr FieldDescriptor active_bands_band_1_band_label{FieldPath{2, 2, 2, 2}, false, false};
// active_bands.band_1.band.lowest_frequency
inline constexpr FieldDescriptor active_bands_band_1_band_lowest_frequency{FieldPath{2, 2, 2, 3}, false, false};
// active_bands.band_1.band.highest_frequency
inline constexpr FieldDescriptor active_bands_band_1_band_highest_frequency{FieldPath{2, 2, 2, 4}, false, false};
// active_bands.band_1.band.landing_frequency
inline constexpr FieldDescriptor active_bands_band_1_band_landing_frequency{FieldPath{2, 2, 2, 5}, false, false};
// active_bands.band_1.band.default_fine_step
inline constexpr FieldDescriptor active_bands_band_1_band_default_fine_step{FieldPath{2, 2, 2, 6}, false, false};
// active_bands.band_1.band.default_coarse_step
inline constexpr FieldDescriptor active_bands_band_1_band_default_coarse_step{FieldPath{2, 2, 2, 7}, false, false};
// active_bands.band_1.band.default_mode
inline constexpr FieldDescriptor active_bands_band_1_band_default_mode{FieldPath{2, 2, 2, 8}, false, false};
// active_bands.band_1.band.default_mode.type
inline constexpr FieldDescriptor active_bands_band_1_band_default_mode_type{FieldPath{2, 2, 2, 8, 1}, false, false};
// active_bands.band_1.band.default_mode.name
inline constexpr FieldDescriptor active_bands_band_1_band_default_mode_name{FieldPath{2, 2, 2, 8, 2}, false, false};
// active_bands.band_1.band.default_mode.label
inline constexpr FieldDescriptor active_bands_band_1_band_default_mode_label{FieldPath{2, 2, 2, 8, 3}, false, false};
// active_bands.band_1.band.default_mode.lo_cut
inline constexpr FieldDescriptor active_bands_band_1_band_default_mode_lo_cut{FieldPath{2, 2, 2, 8, 4}, false, false};
// active_bands.band_1.band.default_mode.hi_cut
inline constexpr FieldDescriptor active_bands_band_1_band_default_mode_hi_cut{FieldPath{2, 2, 2, 8, 5}, false, false};
// active_bands.band_1.band.default_mode.offset
inline constexpr FieldDescriptor active_bands_band_1_band_default_mode_offset{FieldPath{2, 2, 2, 8, 6}, false, false};
// active_bands.band_1.rf
inline constexpr FieldDescriptor active_bands_band_1_rf{FieldPath{2, 2, 5}, false, false};
// active_bands.band_1.rf.frequency
inline constexpr FieldDescriptor active_bands_band_1_rf_frequency{FieldPath{2, 2, 5, 1001}, false, false};
// active_bands.band_1.rf.frequency.value
inline constexpr FieldDescriptor active_bands_band_1_rf_frequency_value{FieldPath{2, 2, 5, 1001, 1}, false, false};
// active_bands.band_1.rf.frequency.coarse_delta
inline constexpr FieldDescriptor active_bands_band_1_rf_frequency_coarse_delta{FieldPath{2, 2, 5, 1001, 2}, false, false};
// active_bands.band_1.rf.frequency.fine_delta
inline constexpr FieldDescriptor active_bands_band_1_rf_frequency_fine_delta{FieldPath{2, 2, 5, 1001, 3}, false, false};
// active_bands.band_1.rf.frequency.use_fine
inline constexpr FieldDescriptor active_bands_band_1_rf_frequency_use_fine{FieldPath{2, 2, 5, 1001, 4}, false, false};
// active_bands.band_1.rf.gain
inline constexpr FieldDescriptor active_bands_band_1_rf_gain{FieldPath{2, 2, 5, 1002}, false, false};
// active_bands.band_1.rf.gain.value
inline constexpr FieldDescriptor active_bands_band_1_rf_gain_value{FieldPath{2, 2, 5, 1002, 1}, false, false};
// active_bands.band_1.rf.gain.coarse_delta
inline constexpr FieldDescriptor active_bands_band_1_rf_gain_coarse_delta{FieldPath{2, 2, 5, 1002, 2}, false, false};
// active_bands.band_1.rf.gain.fine_delta
inline constexpr FieldDescriptor active_bands_band_1_rf_gain_fine_delta{FieldPath{2, 2, 5, 1002, 3}, false, false};
// active_bands.band_1.rf.gain.use_fine
inline constexpr FieldDescriptor active_bands_band_1_rf_gain_use_fine{FieldPath{2, 2, 5, 1002, 4}, false, false};
// active_bands.band_1.if
inline constexpr FieldDescriptor active_bands_band_1_if{FieldPath{2, 2, 6}, false, false};
// active_bands.band_1.if.gain
inline constexpr FieldDescriptor active_bands_band_1_if_gain{FieldPath{2, 2, 6, 1001}, false, false};
// active_bands.band_1.if.gain.value
inline constexpr FieldDescriptor active_bands_band_1_if_gain_value{FieldPath{2, 2, 6, 1001, 1}, false, false};
// active_bands.band_1.if.gain.coarse_delta
inline constexpr FieldDescriptor active_bands_band_1_if_gain_coarse_delta{FieldPath{2, 2, 6, 1001, 2}, false, false};
// active_bands.band_1.if.gain.fine_delta
inline constexpr FieldDescriptor active_bands_band_1_if_gain_fine_delta{FieldPath{2, 2, 6, 1001, 3}, false, false};
// active_bands.band_1.if.gain.use_fine
inline constexpr FieldDescriptor active_bands_band_1_if_gain_use_fine{FieldPath{2, 2, 6, 1001, 4}, false, false};
// active_bands.band_1.if.bandwidth
inline constexpr FieldDescriptor active_bands_band_1_if_bandwidth{FieldPath{2, 2, 6, 2}, false, false};
// active_bands.band_1.focus_pipeline
inline constexpr FieldDescriptor active_bands_band_1_focus_pipeline{FieldPath{2, 2, 10}, false, true};
// active_bands.band_1.focus_pipeline.base
inline constexpr FieldDescriptor active_bands_band_1_focus_pipeline_base{FieldPath{2, 2, 10, 1}, false, true};
// active_bands.band_1.focus_pipeline.base.mode_request
inline constexpr FieldDescriptor active_bands_band_1_focus_pipeline_base_mode_request{FieldPath{2, 2, 10, 1, 1}, true, true};
// active_bands.band_1.focus_pipeline.base.mode
inline constexpr FieldDescriptor active_bands_band_1_focus_pipeline_base_mode{FieldPath{2, 2, 10, 1, 2}, false, true};
// active_bands.band_1.focus_pipeline.base.mode.type
inline constexpr FieldDescriptor active_bands_band_1_focus_pipeline_base_mode_type{FieldPath{2, 2, 10, 1, 2, 1}, false, true};
// active_bands.band_1.focus_pipeline.base.mode.name
inline constexpr FieldDescriptor active_bands_band_1_focus_pipeline_base_mode_name{FieldPath{2, 2, 10, 1, 2, 2}, false, true};
// active_bands.band_1.focus_pipeline.base.mode.label
inline constexpr FieldDescriptor active_bands_band_1_focus_pipeline_base_mode_label{FieldPath{2, 2, 10, 1, 2, 3}, false, true};
// active_bands.band_1.focus_pipeline.base.mode.lo_cut
inline constexpr FieldDescriptor active_bands_band_1_focus_pipeline_base_mode_lo_cut{FieldPath{2, 2, 10, 1, 2, 4}, false, true};
// active_bands.band_1.focus_pipeline.base.mode.hi_cut
inline constexpr FieldDescriptor active_bands_band_1_focus_pipeline_base_mode_hi_cut{FieldPath{2, 2, 10, 1, 2, 5}, false, true};
// active_bands.band_1.focus_pipeline.base.mode.offset
inline constexpr FieldDescriptor active_bands_band_1_focus_pipeline_base_mode_offset{FieldPath{2, 2, 10, 1, 2, 6}, false, true};
// active_bands.band_1.focus_pipeline.base.rf
inline constexpr FieldDescriptor active_bands_band_1_focus_pipeline_base_rf{FieldPath{2, 2, 10, 1, 3}, false, true};
// active_bands.band_1.focus_pipeline.base.rf.frequency
inline constexpr FieldDescriptor active_bands_band_1_focus_pipeline_base_rf_frequency{FieldPath{2, 2, 10, 1, 3, 1001}, false, true};
// active_bands.band_1.focus_pipeline.base.rf.frequency.value
inline constexpr FieldDescriptor active_bands_band_1_focus_pipeline_base_rf_frequency_value{FieldPath{2, 2, 10, 1, 3, 1001, 1}, false, true};
// active_bands.band_1.focus_pipeline.base.rf.frequency.coarse_delta
inline constexpr FieldDescriptor active_bands_band_1_focus_pipeline_base_rf_frequency_coarse_delta{FieldPath{2, 2, 10, 1, 3, 1001, 2}, false, true};
// active_bands.band_1.focus_pipeline.base.rf.frequency.fine_delta
inline constexpr FieldDescriptor active_bands_band_1_focus_pipeline_base_rf_frequency_fine_delta{FieldPath{2, 2, 10, 1, 3, 1001, 3}, false, true};
// active_bands.band_1.focus_pipeline.base.rf.frequency.use_fine
inline constexpr FieldDescriptor active_bands_band_1_focus_pipeline_base_rf_frequency_use_fine{FieldPath{2, 2, 10, 1, 3, 1001, 4}, false, true};
// active_bands.band_1.focus_pipeline.base.rf.max_negative_offset
inline constexpr FieldDescriptor active_bands_band_1_focus_pipeline_base_rf_max_negative_offset{FieldPath{2, 2, 10, 1, 3, 4}, false, true};
// active_bands.band_1.focus_pipeline.base.rf.max_positive_offset
inline constexpr FieldDescriptor active_bands_band_1_focus_pipeline_base_rf_max_positive_offset{FieldPath{2, 2, 10, 1, 3, 5}, false, true};
// active_bands.band_1.focus_pipeline.base.iq_corrections
inline constexpr FieldDescriptor active_bands_band_1_focus_pipeline_base_iq_corrections{FieldPath{2, 2, 10, 1, 4}, false, true};
// active_bands.band_1.focus_pipeline.base.iq_corrections.amplitude
inline constexpr FieldDescriptor active_bands_band_1_focus_pipeline_base_iq_corrections_amplitude{FieldPath{2, 2, 10, 1, 4, 1001}, false, true};
// active_bands.band_1.focus_pipeline.base.iq_corrections.amplitude.value
inline constexpr FieldDescriptor active_bands_band_1_focus_pipeline_base_iq_corrections_amplitude_value{FieldPath{2, 2, 10, 1, 4, 1001, 1}, false, true};
// active_bands.band_1.focus_pipeline.base.iq_corrections.amplitude.coarse_delta
inline constexpr FieldDescriptor active_bands_band_1_focus_pipeline_base_iq_corrections_amplitude_coarse_delta{FieldPath{2, 2, 10, 1, 4, 1001, 2}, false, true};
// active_bands.band_1.focus_pipeline.base.iq_corrections.amplitude.fine_delta
inline constexpr FieldDescriptor active_bands_band_1_focus_pipeline_base_iq_corrections_amplitude_fine_delta{FieldPath{2, 2, 10, 1, 4, 1001, 3}, false, true};
// active_bands.band_1.focus_pipeline.base.iq_corrections.amplitude.use_fine
inline constexpr FieldDescriptor active_bands_band_1_focus_pipeline_base_iq_corrections_amplitude_use_fine{FieldPath{2, 2, 10, 1, 4, 1001, 4}, false, true};
// active_bands.band_1.focus_pipeline.base.iq_corrections.phase
inline constexpr FieldDescriptor active_bands_band_1_focus_pipeline_base_iq_corrections_phase{FieldPath{2, 2, 10, 1, 4, 1002}, false, true};
// active_bands.band_1.focus_pipeline.base.iq_corrections.phase.value
inline constexpr FieldDescriptor active_bands_band_1_focus_pipeline_base_iq_corrections_phase_value{FieldPath{2, 2, 10, 1, 4, 1002, 1}, false, true};
// active_bands.band_1.focus_pipeline.base.iq_corrections.phase.coarse_delta
inline constexpr FieldDescriptor active_bands_band_1_focus_pipeline_base_iq_corrections_phase_coarse_delta{FieldPath{2, 2, 10, 1, 4, 1002, 2}, false, true};
// active_bands.band_1.focus_pipeline.base.iq_corrections.phase.fine_delta
inline constexpr FieldDescriptor active_bands_band_1_focus_pipeline_base_iq_corrections_phase_fine_delta{FieldPath{2, 2, 10, 1, 4, 1002, 3}, false, true};
// active_bands.band_1.focus_pipeline.base.iq_corrections.phase.use_fine
inline constexpr FieldDescriptor active_bands_band_1_focus_pipeline_base_iq_corrections_phase_use_fine{FieldPath{2, 2, 10, 1, 4, 1002, 4}, false, true};
// active_bands.band_1.focus_pipeline.base.iq_corrections.dc_shift
inline constexpr FieldDescriptor active_bands_band_1_focus_pipeline_base_iq_corrections_dc_shift{FieldPath{2, 2, 10, 1, 4, 1003}, false, true};
// active_bands.band_1.focus_pipeline.base.iq_corrections.dc_shift.value
inline constexpr FieldDescriptor active_bands_band_1_focus_pipeline_base_iq_corrections_dc_shift_value{FieldPath{2, 2, 10, 1, 4, 1003, 1}, false, true};
// active_bands.band_1.focus_pipeline.base.iq_corrections.dc_shift.coarse_delta
inline constexpr FieldDescriptor active_bands_band_1_focus_pipeline_base_iq_corrections_dc_shift_coarse_delta{FieldPath{2, 2, 10, 1, 4, 1003, 2}, false, true};
// active_bands.band_1.focus_pipeline.base.iq_corrections.dc_shift.fine_delta
inline constexpr FieldDescriptor active_bands_band_1_focus_pipeline_base_iq_corrections_dc_shift_fine_delta{FieldPath{2, 2, 10, 1, 4, 1003, 3}, false, true};
// active_bands.band_1.focus_pipeline.base.iq_corrections.dc_shift.use_fine
inline constexpr FieldDescriptor active_bands_band_1_focus_pipeline_base_iq_corrections_dc_shift_use_fine{FieldPath{2, 2, 10, 1, 4, 1003, 4}, false, true};
// active_bands.band_1.focus_pipeline.mute
inline constexpr FieldDescriptor active_bands_band_1_focus_pipeline_mute{FieldPath{2, 2, 10, 2}, false, true};
// active_bands.band_1.focus_pipeline.agc_speed
inline constexpr FieldDescriptor active_bands_band_1_focus_pipeline_agc_speed{FieldPath{2, 2, 10, 3}, false, true};
// active_bands.band_1.pipeline_a
inline constexpr FieldDescriptor active_bands_band_1_pipeline_a{FieldPath{2, 2, 11}, false, false};
// active_bands.band_1.pipeline_a.base
inline constexpr FieldDescriptor active_bands_band_1_pipeline_a_base{FieldPath{2, 2, 11, 1}, false, false};
// active_bands.band_1.pipeline_a.base.mode_request
inline constexpr FieldDescriptor active_bands_band_1_pipeline_a_base_mode_request{FieldPath{2, 2, 11, 1, 1}, true, false};
// active_bands.band_1.pipeline_a.base.mode
inline constexpr FieldDescriptor active_bands_band_1_pipeline_a_base_mode{FieldPath{2, 2, 11, 1, 2}, false, false};
// active_bands.band_1.pipeline_a.base.mode.type
inline constexpr FieldDescriptor active_bands_band_1_pipeline_a_base_mode_type{FieldPath{2, 2, 11, 1, 2, 1}, false, false};
// active_bands.band_1.pipeline_a.base.mode.name
inline constexpr FieldDescriptor active_bands_band_1_pipeline_a_base_mode_name{FieldPath{2, 2, 11, 1, 2, 2}, false, false};
// active_bands.band_1.pipeline_a.base.mode.label
inline constexpr FieldDescriptor active_bands_band_1_pipeline_a_base_mode_label{FieldPath{2, 2, 11, 1, 2, 3}, false, false};
// active_bands.band_1.pipeline_a.base.mode.lo_cut
inline constexpr FieldDescriptor active_bands_band_1_pipeline_a_base_mode_lo_cut{FieldPath{2, 2, 11, 1, 2, 4}, false, false};
// active_bands.band_1.pipeline_a.base.mode.hi_cut
inline constexpr FieldDescriptor active_bands_band_1_pipeline_a_base_mode_hi_cut{FieldPath{2, 2, 11, 1, 2, 5}, false, false};
// active_bands.band_1.pipeline_a.base.mode.offset
inline constexpr FieldDescriptor active_bands_band_1_pipeline_a_base_mode_offset{FieldPath{2, 2, 11, 1, 2, 6}, false, false};
// active_bands.band_1.pipeline_a.base.rf
inline constexpr FieldDescriptor active_bands_band_1_pipeline_a_base_rf{FieldPath{2, 2, 11, 1, 3}, false, false};
// active_bands.band_1.pipeline_a.base.rf.frequency
inline constexpr FieldDescriptor active_bands_band_1_pipeline_a_base_rf_frequency{FieldPath{2, 2, 11, 1, 3, 1001}, false, false};
// active_bands.band_1.pipeline_a.base.rf.frequency.value
inline constexpr FieldDescriptor active_bands_band_1_pipeline_a_base_rf_frequency_value{FieldPath{2, 2, 11, 1, 3, 1001, 1}, false, false};
// active_bands.band_1.pipeline_a.base.rf.frequency.coarse_delta
inline constexpr FieldDescriptor active_bands_band_1_pipeline_a_base_rf_frequency_coarse_delta{FieldPath{2, 2, 11, 1, 3, 1001, 2}, false, false};
// active_bands.band_1.pipeline_a.base.rf.frequency.fine_delta
inline constexpr FieldDescriptor active_bands_band_1_pipeline_a_base_rf_frequency_fine_delta{FieldPath{2, 2, 11, 1, 3, 1001, 3}, false, false};
// active_bands.band_1.pipeline_a.base.rf.frequency.use_fine
inline constexpr FieldDescriptor active_bands_band_1_pipeline_a_base_rf_frequency_use_fine{FieldPath{2, 2, 11, 1, 3, 1001, 4}, false, false};
// active_bands.band_1.pipeline_a.base.rf.max_negative_offset
inline constexpr FieldDescriptor active_bands_band_1_pipeline_a_base_rf_max_negative_offset{FieldPath{2, 2, 11, 1, 3, 4}, false, false};
// active_bands.band_1.pipeline_a.base.rf.max_positive_offset
inline constexpr FieldDescriptor active_bands_band_1_pipeline_a_base_rf_max_positive_offset{FieldPath{2, 2, 11, 1, 3, 5}, false, false};
// active_bands.band_1.pipeline_a.base.iq_corrections
inline constexpr FieldDescriptor active_bands_band_1_pipeline_a_base_iq_corrections{FieldPath{2, 2, 11, 1, 4}, false, false};
// active_bands.band_1.pipeline_a.base.iq_corrections.amplitude
inline constexpr FieldDescriptor active_bands_band_1_pipeline_a_base_iq_corrections_amplitude{FieldPath{2, 2, 11, 1, 4, 1001}, false, false};
// active_bands.band_1.pipeline_a.base.iq_corrections.amplitude.value
inline constexpr FieldDescriptor active_bands_band_1_pipeline_a_base_iq_corrections_amplitude_value{FieldPath{2, 2, 11, 1, 4, 1001, 1}, false, false};
// active_bands.band_1.pipeline_a.base.iq_corrections.amplitude.coarse_delta
inline constexpr FieldDescriptor active_bands_band_1_pipeline_a_base_iq_corrections_amplitude_coarse_delta{FieldPath{2, 2, 11, 1, 4, 1001, 2}, false, false};
// active_bands.band_1.pipeline_a.base.iq_corrections.amplitude.fine_delta
inline constexpr FieldDescriptor active_bands_band_1_pipeline_a_base_iq_corrections_amplitude_fine_delta{FieldPath{2, 2, 11, 1, 4, 1001, 3}, false, false};
// active_bands.band_1.pipeline_a.base.iq_corrections.amplitude.use_fine
inline constexpr FieldDescriptor active_bands_band_1_pipeline_a_base_iq_corrections_amplitude_use_fine{FieldPath{2, 2, 11, 1, 4, 1001, 4}, false, false};
// active_bands.band_1.pipeline_a.base.iq_corrections.phase
inline constexpr FieldDescriptor active_bands_band_1_pipeline_a_base_iq_corrections_phase{FieldPath{2, 2, 11, 1, 4, 1002}, false, false};
// active_bands.band_1.pipeline_a.base.iq_corrections.phase.value
inline constexpr FieldDescriptor active_bands_band_1_pipeline_a_base_iq_corrections_phase_value{FieldPath{2, 2, 11, 1, 4, 1002, 1}, false, false};
// active_bands.band_1.pipeline_a.base.iq_corrections.phase.coarse_delta
inline constexpr FieldDescriptor active_bands_band_1_pipeline_a_base_iq_corrections_phase_coarse_delta{FieldPath{2, 2, 11, 1, 4, 1002, 2}, false, false};
// active_bands.band_1.pipeline_a.base.iq_corrections.phase.fine_delta
inline constexpr FieldDescriptor active_bands_band_1_pipeline_a_base_iq_corrections_phase_fine_delta{FieldPath{2, 2, 11, 1, 4, 1002, 3}, false, false};
// active_bands.band_1.pipeline_a.base.iq_corrections.phase.use_fine
inline constexpr FieldDescriptor active_bands_band_1_pipeline_a_base_iq_corrections_phase_use_fine{FieldPath{2, 2, 11, 1, 4, 1002, 4}, false, false};
// active_bands.band_1.pipeline_a.base.iq_corrections.dc_shift
inline constexpr FieldDescriptor active_bands_band_1_pipeline_a_base_iq_corrections_dc_shift{FieldPath{2, 2, 11, 1, 4, 1003}, false, false};
// active_bands.band_1.pipeline_a.base.iq_corrections.dc_shift.value
inline constexpr FieldDescriptor active_bands_band_1_pipeline_a_base_iq_corrections_dc_shift_value{FieldPath{2, 2, 11, 1, 4, 1003, 1}, false, false};
// active_bands.band_1.pipeline_a.base.iq_corrections.dc_shift.coarse_delta
inline constexpr FieldDescriptor active_bands_band_1_pipeline_a_base_iq_corrections_dc_shift_coarse_delta{FieldPath{2, 2, 11, 1, 4, 1003, 2}, false, false};
// active_bands.band_1.pipeline_a.base.iq_corrections.dc_shift.fine_delta
inline constexpr FieldDescriptor active_bands_band_1_pipeline_a_base_iq_corrections_dc_shift_fine_delta{FieldPath{2, 2, 11, 1, 4, 1003, 3}, false, false};
// active_bands.band_1.pipeline_a.base.iq_corrections.dc_shift.use_fine
inline constexpr FieldDescriptor active_bands_band_1_pipeline_a_base_iq_corrections_dc_shift_use_fine{FieldPath{2, 2, 11, 1, 4, 1003, 4}, false, false};
// active_bands.band_1.pipeline_a.mute
inline constexpr FieldDescriptor active_bands_band_1_pipeline_a_mute{FieldPath{2, 2, 11, 2}, false, false};
// active_bands.band_1.pipeline_a.agc_speed
inline constexpr FieldDescriptor active_bands_band_1_pipeline_a_agc_speed{FieldPath{2, 2, 11, 3}, false, false};
// active_bands.band_1.pipeline_b
inline constexpr FieldDescriptor active_bands_band_1_pipeline_b{FieldPath{2, 2, 12}, false, false};
// active_bands.band_1.pipeline_b.base
inline constexpr FieldDescriptor active_bands_band_1_pipeline_b_base{FieldPath{2, 2, 12, 1}, false, false};
// active_bands.band_1.pipeline_b.base.mode_request
inline constexpr FieldDescriptor active_bands_band_1_pipeline_b_base_mode_request{FieldPath{2, 2, 12, 1, 1}, true, false};
// active_bands.band_1.pipeline_b.base.mode
inline constexpr FieldDescriptor active_bands_band_1_pipeline_b_base_mode{FieldPath{2, 2, 12, 1, 2}, false, false};
// active_bands.band_1.pipeline_b.base.mode.type
inline constexpr FieldDescriptor active_bands_band_1_pipeline_b_base_mode_type{FieldPath{2, 2, 12, 1, 2, 1}, false, false};
// active_bands.band_1.pipeline_b.base.mode.name
inline constexpr FieldDescriptor active_bands_band_1_pipeline_b_base_mode_name{FieldPath{2, 2, 12, 1, 2, 2}, false, false};
// active_bands.band_1.pipeline_b.base.mode.label
inline constexpr FieldDescriptor active_bands_band_1_pipeline_b_base_mode_label{FieldPath{2, 2, 12, 1, 2, 3}, false, false};
// active_bands.band_1.pipeline_b.base.mode.lo_cut
inline constexpr FieldDescriptor active_bands_band_1_pipeline_b_base_mode_lo_cut{FieldPath{2, 2, 12, 1, 2, 4}, false, false};
// active_bands.band_1.pipeline_b.base.mode.hi_cut
inline constexpr FieldDescriptor active_bands_band_1_pipeline_b_base_mode_hi_cut{FieldPath{2, 2, 12, 1, 2, 5}, false, false};
// active_bands.band_1.pipeline_b.base.mode.offset
inline constexpr FieldDescriptor active_bands_band_1_pipeline_b_base_mode_offset{FieldPath{2, 2, 12, 1, 2, 6}, false, false};
// active_bands.band_1.pipeline_b.base.rf
inline constexpr FieldDescriptor active_bands_band_1_pipeline_b_base_rf{FieldPath{2, 2, 12, 1, 3}, false, false};
// active_bands.band_1.pipeline_b.base.rf.frequency
inline constexpr FieldDescriptor active_bands_band_1_pipeline_b_base_rf_frequency{FieldPath{2, 2, 12, 1, 3, 1001}, false, false};
// active_bands.band_1.pipeline_b.base.rf.frequency.value
inline constexpr FieldDescriptor active_bands_band_1_pipeline_b_base_rf_frequency_value{FieldPath{2, 2, 12, 1, 3, 1001, 1}, false, false};
// active_bands.band_1.pipeline_b.base.rf.frequency.coarse_delta
inline constexpr FieldDescriptor active_bands_band_1_pipeline_b_base_rf_frequency_coarse_delta{FieldPath{2, 2, 12, 1, 3, 1001, 2}, false, false};
// active_bands.band_1.pipeline_b.base.rf.frequency.fine_delta
inline constexpr FieldDescriptor active_bands_band_1_pipeline_b_base_rf_frequency_fine_delta{FieldPath{2, 2, 12, 1, 3, 1001, 3}, false, false};
// active_bands.band_1.pipeline_b.base.rf.frequency.use_fine
inline constexpr FieldDescriptor active_bands_band_1_pipeline_b_base_rf_frequency_use_fine{FieldPath{2, 2, 12, 1, 3, 1001, 4}, false, false};
// active_bands.band_1.pipeline_b.base.rf.max_negative_offset
inline constexpr FieldDescriptor active_bands_band_1_pipeline_b_base_rf_max_negative_offset{FieldPath{2, 2, 12, 1, 3, 4}, false, false};
// active_bands.band_1.pipeline_b.base.rf.max_positive_offset
inline constexpr FieldDescriptor active_bands_band_1_pipeline_b_base_rf_max_positive_offset{FieldPath{2, 2, 12, 1, 3, 5}, false, false};
// active_bands.band_1.pipeline_b.base.iq_corrections
inline constexpr FieldDescriptor active_bands_band_1_pipeline_b_base_iq_corrections{FieldPath{2, 2, 12, 1, 4}, false, false};
// active_bands.band_1.pipeline_b.base.iq_corrections.amplitude
inline constexpr FieldDescriptor active_bands_band_1_pipeline_b_base_iq_corrections_amplitude{FieldPath{2, 2, 12, 1, 4, 1001}, false, false};
// active_bands.band_1.pipeline_b.base.iq_corrections.amplitude.value
inline constexpr FieldDescriptor active_bands_band_1_pipeline_b_base_iq_corrections_amplitude_value{FieldPath{2, 2, 12, 1, 4, 1001, 1}, false, false};
// active_bands.band_1.pipeline_b.base.iq_corrections.amplitude.coarse_delta
inline constexpr FieldDescriptor active_bands_band_1_pipeline_b_base_iq_corrections_amplitude_coarse_delta{FieldPath{2, 2, 12, 1, 4, 1001, 2}, false, false};
// active_bands.band_1.pipeline_b.base.iq_corrections.amplitude.fine_delta
inline constexpr FieldDescriptor active_bands_band_1_pipeline_b_base_iq_corrections_amplitude_fine_delta{FieldPath{2, 2, 12, 1, 4, 1001, 3}, false, false};
// active_bands.band_1.pipeline_b.base.iq_corrections.amplitude.use_fine
inline constexpr FieldDescriptor active_bands_band_1_pipeline_b_base_iq_corrections_amplitude_use_fine{FieldPath{2, 2, 12, 1, 4, 1001, 4}, false, false};
// active_bands.band_1.pipeline_b.base.iq_corrections.phase
inline constexpr FieldDescriptor active_bands_band_1_pipeline_b_base_iq_corrections_phase{FieldPath{2, 2, 12, 1, 4, 1002}, false, false};
// active_bands.band_1.pipeline_b.base.iq_corrections.phase.value
inline constexpr FieldDescriptor active_bands_band_1_pipeline_b_base_iq_corrections_phase_value{FieldPath{2, 2, 12, 1, 4, 1002, 1}, false, false};
// active_bands.band_1.pipeline_b.base.iq_corrections.phase.coarse_delta
inline constexpr FieldDescriptor active_bands_band_1_pipeline_b_base_iq_corrections_phase_coarse_delta{FieldPath{2, 2, 12, 1, 4, 1002, 2}, false, false};
// active_bands.band_1.pipeline_b.base.iq_corrections.phase.fine_delta
inline constexpr FieldDescriptor active_bands_band_1_pipeline_b_base_iq_corrections_phase_fine_delta{FieldPath{2, 2, 12, 1, 4, 1002, 3}, false, false};
// active_bands.band_1.pipeline_b.base.iq_corrections.phase.use_fine
inline constexpr FieldDescriptor active_bands_band_1_pipeline_b_base_iq_corrections_phase_use_fine{FieldPath{2, 2, 12, 1, 4, 1002, 4}, false, false};
// active_bands.band_1.pipeline_b.base.iq_corrections.dc_shift
inline constexpr FieldDescriptor active_bands_band_1_pipeline_b_base_iq_corrections_dc_shift{FieldPath{2, 2, 12, 1, 4, 1003}, false, false};
// active_bands.band_1.pipeline_b.base.iq_corrections.dc_shift.value
inline constexpr FieldDescriptor active_bands_band_1_pipeline_b_base_iq_corrections_dc_shift_value{FieldPath{2, 2, 12, 1, 4, 1003, 1}, false, false};
// active_bands.band_1.pipeline_b.base.iq_corrections.dc_shift.coarse_delta
inline constexpr FieldDescriptor active_bands_band_1_pipeline_b_base_iq_corrections_dc_shift_coarse_delta{FieldPath{2, 2, 12, 1, 4, 1003, 2}, false, false};
// active_bands.band_1.pipeline_b.base.iq_corrections.dc_shift.fine_delta
inline constexpr FieldDescriptor active_bands_band_1_pipeline_b_base_iq_corrections_dc_shift_fine_delta{FieldPath{2, 2, 12, 1, 4, 1003, 3}, false, false};
// active_bands.band_1.pipeline_b.base.iq_corrections.dc_shift.use_fine
inline constexpr FieldDescriptor active_bands_band_1_pipeline_b_base_iq_corrections_dc_shift_use_fine{FieldPath{2, 2, 12, 1, 4, 1003, 4}, false, false};
// active_bands.band_1.pipeline_b.mute
inline constexpr FieldDescriptor active_bands_band_1_pipeline_b_mute{FieldPath{2, 2, 12, 2}, false, false};
// active_bands.band_1.pipeline_b.agc_speed
inline constexpr FieldDescriptor active_bands_band_1_pipeline_b_agc_speed{FieldPath{2, 2, 12, 3}, false, false};
// active_bands.band_1.is_multi_pipeline
inline constexpr FieldDescriptor active_bands_band_1_is_multi_pipeline{FieldPath{2, 2, 13}, true, false};
// active_bands.band_1.focus_pipeline_id
inline constexpr FieldDescriptor active_bands_band_1_focus_pipeline_id{FieldPath{2, 2, 14}, false, false};
// active_bands.band_1.tx_pipeline
inline constexpr FieldDescriptor active_bands_band_1_tx_pipeline{FieldPath{2, 2, 15}, false, false};
// active_bands.band_1.tx_pipeline.base
inline constexpr FieldDescriptor active_bands_band_1_tx_pipeline_base{FieldPath{2, 2, 15, 1}, false, false};
// active_bands.band_1.tx_pipeline.base.mode_request
inline constexpr FieldDescriptor active_bands_band_1_tx_pipeline_base_mode_request{FieldPath{2, 2, 15, 1, 1}, true, false};
// active_bands.band_1.tx_pipeline.base.mode
inline constexpr FieldDescriptor active_bands_band_1_tx_pipeline_base_mode{FieldPath{2, 2, 15, 1, 2}, false, false};
// active_bands.band_1.tx_pipeline.base.mode.type
inline constexpr FieldDescriptor active_bands_band_1_tx_pipeline_base_mode_type{FieldPath{2, 2, 15, 1, 2, 1}, false, false};
// active_bands.band_1.tx_pipeline.base.mode.name
inline constexpr FieldDescriptor active_bands_band_1_tx_pipeline_base_mode_name{FieldPath{2, 2, 15, 1, 2, 2}, false, false};
// active_bands.band_1.tx_pipeline.base.mode.label
inline constexpr FieldDescriptor active_bands_band_1_tx_pipeline_base_mode_label{FieldPath{2, 2, 15, 1, 2, 3}, false, false};
// active_bands.band_1.tx_pipeline.base.mode.lo_cut
inline constexpr FieldDescriptor active_bands_band_1_tx_pipeline_base_mode_lo_cut{FieldPath{2, 2, 15, 1, 2, 4}, false, false};
// active_bands.band_1.tx_pipeline.base.mode.hi_cut
inline constexpr FieldDescriptor active_bands_band_1_tx_pipeline_base_mode_hi_cut{FieldPath{2, 2, 15, 1, 2, 5}, false, false};
// active_bands.band_1.tx_pipeline.base.mode.offset
inline constexpr FieldDescriptor active_bands_band_1_tx_pipeline_base_mode_offset{FieldPath{2, 2, 15, 1, 2, 6}, false, false};
// active_bands.band_1.tx_pipeline.base.rf
inline constexpr FieldDescriptor active_bands_band_1_tx_pipeline_base_rf{FieldPath{2, 2, 15, 1, 3}, false, false};
// active_bands.band_1.tx_pipeline.base.rf.frequency
inline constexpr FieldDescriptor active_bands_band_1_tx_pipeline_base_rf_frequency{FieldPath{2, 2, 15, 1, 3, 1001}, false, false};
// active_bands.band_1.tx_pipeline.base.rf.frequency.value
inline constexpr FieldDescriptor active_bands_band_1_tx_pipeline_base_rf_frequency_value{FieldPath{2, 2, 15, 1, 3, 1001, 1}, false, false};
// active_bands.band_1.tx_pipeline.base.rf.frequency.coarse_delta
inline constexpr FieldDescriptor active_bands_band_1_tx_pipeline_base_rf_frequency_coarse_delta{FieldPath{2, 2, 15, 1, 3, 1001, 2}, false, false};
// active_bands.band_1.tx_pipeline.base.rf.frequency.fine_delta
inline constexpr FieldDescriptor active_bands_band_1_tx_pipeline_base_rf_frequency_fine_delta{FieldPath{2, 2, 15, 1, 3, 1001, 3}, false, false};
// active_bands.band_1.tx_pipeline.base.rf.frequency.use_fine
inline constexpr FieldDescriptor active_bands_band_1_tx_pipeline_base_rf_frequency_use_fine{FieldPath{2, 2, 15, 1, 3, 1001, 4}, false, false};
// active_bands.band_1.tx_pipeline.base.rf.max_negative_offset
inline constexpr FieldDescriptor active_bands_band_1_tx_pipeline_base_rf_max_negative_offset{FieldPath{2, 2, 15, 1, 3, 4}, false, false};
// active_bands.band_1.tx_pipeline.base.rf.max_positive_offset
inline constexpr FieldDescriptor active_bands_band_1_tx_pipeline_base_rf_max_positive_offset{FieldPath{2, 2, 15, 1, 3, 5}, false, false};
// active_bands.band_1.tx_pipeline.base.iq_corrections
inline constexpr FieldDescriptor active_bands_band_1_tx_pipeline_base_iq_corrections{FieldPath{2, 2, 15, 1, 4}, false, false};
// active_bands.band_1.tx_pipeline.base.iq_corrections.amplitude
inline constexpr FieldDescriptor active_bands_band_1_tx_pipeline_base_iq_corrections_amplitude{FieldPath{2, 2, 15, 1, 4, 1001}, false, false};
// active_bands.band_1.tx_pipeline.base.iq_corrections.amplitude.value
inline constexpr FieldDescriptor active_bands_band_1_tx_pipeline_base_iq_corrections_amplitude_value{FieldPath{2, 2, 15, 1, 4, 1001, 1}, false, false};
// active_bands.band_1.tx_pipeline.base.iq_corrections.amplitude.coarse_delta
inline constexpr FieldDescriptor active_bands_band_1_tx_pipeline_base_iq_corrections_amplitude_coarse_delta{FieldPath{2, 2, 15, 1, 4, 1001, 2}, false, false};
// active_bands.band_1.tx_pipeline.base.iq_corrections.amplitude.fine_delta
inline constexpr FieldDescriptor active_bands_band_1_tx_pipeline_base_iq_corrections_amplitude_fine_delta{FieldPath{2, 2, 15, 1, 4, 1001, 3}, false, false};
// active_bands.band_1.tx_pipeline.base.iq_corrections.amplitude.use_fine
inline constexpr FieldDescriptor active_bands_band_1_tx_pipeline_base_iq_corrections_amplitude_use_fine{FieldPath{2, 2, 15, 1, 4, 1001, 4}, false, false};
// active_bands.band_1.tx_pipeline.base.iq_corrections.phase
inline constexpr FieldDescriptor active_bands_band_1_tx_pipeline_base_iq_corrections_phase{FieldPath{2, 2, 15, 1, 4, 1002}, false, false};
// active_bands.band_1.tx_pipeline.base.iq_corrections.phase.value
inline constexpr FieldDescriptor active_bands_band_1_tx_pipeline_base_iq_corrections_phase_value{FieldPath{2, 2, 15, 1, 4, 1002, 1}, false, false};
// active_bands.band_1.tx_pipeline.base.iq_corrections.phase.coarse_delta
inline constexpr FieldDescriptor active_bands_band_1_tx_pipeline_base_iq_corrections_phase_coarse_delta{FieldPath{2, 2, 15, 1, 4, 1002, 2}, false, false};
// active_bands.band_1.tx_pipeline.base.iq_corrections.phase.fine_delta
inline constexpr FieldDescriptor active_bands_band_1_tx_pipeline_base_iq_corrections_phase_fine_delta{FieldPath{2, 2, 15, 1, 4, 1002, 3}, false, false};
// active_bands.band_1.tx_pipeline.base.iq_corrections.phase.use_fine
inline constexpr FieldDescriptor active_bands_band_1_tx_pipeline_base_iq_corrections_phase_use_fine{FieldPath{2, 2, 15, 1, 4, 1002, 4}, false, false};
// active_bands.band_1.tx_pipeline.base.iq_corrections.dc_shift
inline constexpr FieldDescriptor active_bands_band_1_tx_pipeline_base_iq_corrections_dc_shift{FieldPath{2, 2, 15, 1, 4, 1003}, false, false};
// active_bands.band_1.tx_pipeline.base.iq_corrections.dc_shift.value
inline constexpr FieldDescriptor active_bands_band_1_tx_pipeline_base_iq_corrections_dc_shift_value{FieldPath{2, 2, 15, 1, 4, 1003, 1}, false, false};
// active_bands.band_1.tx_pipeline.base.iq_corrections.dc_shift.coarse_delta
inline constexpr FieldDescriptor active_bands_band_1_tx_pipeline_base_iq_corrections_dc_shift_coarse_delta{FieldPath{2, 2, 15, 1, 4, 1003, 2}, false, false};
// active_bands.band_1.tx_pipeline.base.iq_corrections.dc_shift.fine_delta
inline constexpr FieldDescriptor active_bands_band_1_tx_pipeline_base_iq_corrections_dc_shift_fine_delta{FieldPath{2, 2, 15, 1, 4, 1003, 3}, false, false};
// active_bands.band_1.tx_pipeline.base.iq_corrections.dc_shift.use_fine
inline constexpr FieldDescriptor active_bands_band_1_tx_pipeline_base_iq_corrections_dc_shift_use_fine{FieldPath{2, 2, 15, 1, 4, 1003, 4}, false, false};
// active_bands.band_1.tx_pipeline_id
inline constexpr FieldDescriptor active_bands_band_1_tx_pipeline_id{FieldPath{2, 2, 16}, false, false};
// active_bands.band_2
inline constexpr FieldDescriptor active_bands_band_2{FieldPath{2, 3}, false, false};
// active_bands.band_2.band_request
inline constexpr FieldDescriptor active_bands_band_2_band_request{FieldPath{2, 3, 1}, true, false};
// active_bands.band_2.band
inline constexpr FieldDescriptor active_bands_band_2_band{FieldPath{2, 3, 2}, false, false};
// active_bands.band_2.band.name
inline constexpr FieldDescriptor active_bands_band_2_band_name{FieldPath{2, 3, 2, 1}, false, false};
// active_bands.band_2.band.label
inline constexpr FieldDescriptor active_bands_band_2_band_label{FieldPath{2, 3, 2, 2}, false, false};
// active_bands.band_2.band.lowest_frequency
inline constexpr FieldDescriptor active_bands_band_2_band_lowest_frequency{FieldPath{2, 3, 2, 3}, false, false};
// active_bands.band_2.band.highest_frequency
inline constexpr FieldDescriptor active_bands_band_2_band_highest_frequency{FieldPath{2, 3, 2, 4}, false, false};
// active_bands.band_2.band.landing_frequency
inline constexpr FieldDescriptor active_bands_band_2_band_landing_frequency{FieldPath{2, 3, 2, 5}, false, false};
// active_bands.band_2.band.default_fine_step
inline constexpr FieldDescriptor active_bands_band_2_band_default_fine_step{FieldPath{2, 3, 2, 6}, false, false};
// active_bands.band_2.band.default_coarse_step
inline constexpr FieldDescriptor active_bands_band_2_band_default_coarse_step{FieldPath{2, 3, 2, 7}, false, false};
// active_bands.band_2.band.default_mode
inline constexpr FieldDescriptor active_bands_band_2_band_default_mode{FieldPath{2, 3, 2, 8}, false, false};
// active_bands.band_2.band.default_mode.type
inline constexpr FieldDescriptor active_bands_band_2_band_default_mode_type{FieldPath{2, 3, 2, 8, 1}, false, false};
// active_bands.band_2.band.default_mode.name
inline constexpr FieldDescriptor active_bands_band_2_band_default_mode_name{FieldPath{2, 3, 2, 8, 2}, false, false};
// active_bands.band_2.band.default_mode.label
inline constexpr FieldDescriptor active_bands_band_2_band_default_mode_label{FieldPath{2, 3, 2, 8, 3}, false, false};
// active_bands.band_2.band.default_mode.lo_cut
inline constexpr FieldDescriptor active_bands_band_2_band_default_mode_lo_cut{FieldPath{2, 3, 2, 8, 4}, false, false};
// active_bands.band_2.band.default_mode.hi_cut
inline constexpr FieldDescriptor active_bands_band_2_band_default_mode_hi_cut{FieldPath{2, 3, 2, 8, 5}, false, false};
// active_bands.band_2.band.default_mode.offset
inline constexpr FieldDescriptor active_bands_band_2_band_default_mode_offset{FieldPath{2, 3, 2, 8, 6}, false, false};
// active_bands.band_2.rf
inline constexpr FieldDescriptor active_bands_band_2_rf{FieldPath{2, 3, 5}, false, false};
// active_bands.band_2.rf.frequency
inline constexpr FieldDescriptor active_bands_band_2_rf_frequency{FieldPath{2, 3, 5, 1001}, false, false};
// active_bands.band_2.rf.frequency.value
inline constexpr FieldDescriptor active_bands_band_2_rf_frequency_value{FieldPath{2, 3, 5, 1001, 1}, false, false};
// active_bands.band_2.rf.frequency.coarse_delta
inline constexpr FieldDescriptor active_bands_band_2_rf_frequency_coarse_delta{FieldPath{2, 3, 5, 1001, 2}, false, false};
// active_bands.band_2.rf.frequency.fine_delta
inline constexpr FieldDescriptor active_bands_band_2_rf_frequency_fine_delta{FieldPath{2, 3, 5, 1001, 3}, false, false};
// active_bands.band_2.rf.frequency.use_fine
inline constexpr FieldDescriptor active_bands_band_2_rf_frequency_use_fine{FieldPath{2, 3, 5, 1001, 4}, false, false};
// active_bands.band_2.rf.gain
inline constexpr FieldDescriptor active_bands_band_2_rf_gain{FieldPath{2, 3, 5, 1002}, false, false};
// active_bands.band_2.rf.gain.value
inline constexpr FieldDescriptor active_bands_band_2_rf_gain_value{FieldPath{2, 3, 5, 1002, 1}, false, false};
// active_bands.band_2.rf.gain.coarse_delta
inline constexpr FieldDescriptor active_bands_band_2_rf_gain_coarse_delta{FieldPath{2, 3, 5, 1002, 2}, false, false};
// active_bands.band_2.rf.gain.fine_delta
inline constexpr FieldDescriptor active_bands_band_2_rf_gain_fine_delta{FieldPath{2, 3, 5, 1002, 3}, false, false};
// active_bands.band_2.rf.gain.use_fine
inline constexpr FieldDescriptor active_bands_band_2_rf_gain_use_fine{FieldPath{2, 3, 5, 1002, 4}, false, false};
// active_bands.band_2.if
inline constexpr FieldDescriptor active_bands_band_2_if{FieldPath{2, 3, 6}, false, false};
// active_bands.band_2.if.gain
inline constexpr FieldDescriptor active_bands_band_2_if_gain{FieldPath{2, 3, 6, 1001}, false, false};
// active_bands.band_2.if.gain.value
inline constexpr FieldDescriptor active_bands_band_2_if_gain_value{FieldPath{2, 3, 6, 1001, 1}, false, false};
// active_bands.band_2.if.gain.coarse_delta
inline constexpr FieldDescriptor active_bands_band_2_if_gain_coarse_delta{FieldPath{2, 3, 6, 1001, 2}, false, false};
// active_bands.band_2.if.gain.fine_delta
inline constexpr FieldDescriptor active_bands_band_2_if_gain_fine_delta{FieldPath{2, 3, 6, 1001, 3}, false, false};
// active_bands.band_2.if.gain.use_fine
inline constexpr FieldDescriptor active_bands_band_2_if_gain_use_fine{FieldPath{2, 3, 6, 1001, 4}, false, false};
// active_bands.band_2.if.bandwidth
inline constexpr FieldDescriptor active_bands_band_2_if_bandwidth{FieldPath{2, 3, 6, 2}, false, false};
// active_bands.band_2.focus_pipeline
inline constexpr FieldDescriptor active_bands_band_2_focus_pipeline{FieldPath{2, 3, 10}, false, true};
// active_bands.band_2.focus_pipeline.base
inline constexpr FieldDescriptor active_bands_band_2_focus_pipeline_base{FieldPath{2, 3, 10, 1}, false, true};
// active_bands.band_2.focus_pipeline.base.mode_request
inline constexpr FieldDescriptor active_bands_band_2_focus_pipeline_base_mode_request{FieldPath{2, 3, 10, 1, 1}, true, true};
// active_bands.band_2.focus_pipeline.base.mode
inline constexpr FieldDescriptor active_bands_band_2_focus_pipeline_base_mode{FieldPath{2, 3, 10, 1, 2}, false, true};
// active_bands.band_2.focus_pipeline.base.mode.type
inline constexpr FieldDescriptor active_bands_band_2_focus_pipeline_base_mode_type{FieldPath{2, 3, 10, 1, 2, 1}, false, true};
// active_bands.band_2.focus_pipeline.base.mode.name
inline constexpr FieldDescriptor active_bands_band_2_focus_pipeline_base_mode_name{FieldPath{2, 3, 10, 1, 2, 2}, false, true};
// active_bands.band_2.focus_pipeline.base.mode.label
inline constexpr FieldDescriptor active_bands_band_2_focus_pipeline_base_mode_label{FieldPath{2, 3, 10, 1, 2, 3}, false, true};
// active_bands.band_2.focus_pipeline.base.mode.lo_cut
inline constexpr FieldDescriptor active_bands_band_2_focus_pipeline_base_mode_lo_cut{FieldPath{2, 3, 10, 1, 2, 4}, false, true};
// active_bands.band_2.focus_pipeline.base.mode.hi_cut
inline constexpr FieldDescriptor active_bands_band_2_focus_pipeline_base_mode_hi_cut{FieldPath{2, 3, 10, 1, 2, 5}, false, true};
// active_bands.band_2.focus_pipeline.base.mode.offset
inline constexpr FieldDescriptor active_bands_band_2_focus_pipeline_base_mode_offset{FieldPath{2, 3, 10, 1, 2, 6}, false, true};
// active_bands.band_2.focus_pipeline.base.rf
inline constexpr FieldDescriptor active_bands_band_2_focus_pipeline_base_rf{FieldPath{2, 3, 10, 1, 3}, false, true};
// active_bands.band_2.focus_pipeline.base.rf.frequency
inline constexpr FieldDescriptor active_bands_band_2_focus_pipeline_base_rf_frequency{FieldPath{2, 3, 10, 1, 3, 1001}, false, true};
// active_bands.band_2.focus_pipeline.base.rf.frequency.value
inline constexpr FieldDescriptor active_bands_band_2_focus_pipeline_base_rf_frequency_value{FieldPath{2, 3, 10, 1, 3, 1001, 1}, false, true};
// active_bands.band_2.focus_pipeline.base.rf.frequency.coarse_delta
inline constexpr FieldDescriptor active_bands_band_2_focus_pipeline_base_rf_frequency_coarse_delta{FieldPath{2, 3, 10, 1, 3, 1001, 2}, false, true};
// active_bands.band_2.focus_pipeline.base.rf.frequency.fine_delta
inline constexpr FieldDescriptor active_bands_band_2_focus_pipeline_base_rf_frequency_fine_delta{FieldPath{2, 3, 10, 1, 3, 1001, 3}, false, true};
// active_bands.band_2.focus_pipeline.base.rf.frequency.use_fine
inline constexpr FieldDescriptor active_bands_band_2_focus_pipeline_base_rf_frequency_use_fine{FieldPath{2, 3, 10, 1, 3, 1001, 4}, false, true};
// active_bands.band_2.focus_pipeline.base.rf.max_negative_offset
inline constexpr FieldDescriptor active_bands_band_2_focus_pipeline_base_rf_max_negative_offset{FieldPath{2, 3, 10, 1, 3, 4}, false, true};
// active_bands.band_2.focus_pipeline.base.rf.max_positive_offset
inline constexpr FieldDescriptor active_bands_band_2_focus_pipeline_base_rf_max_positive_offset{FieldPath{2, 3, 10, 1, 3, 5}, false, true};
// active_bands.band_2.focus_pipeline.base.iq_corrections
inline constexpr FieldDescriptor active_bands_band_2_focus_pipeline_base_iq_corrections{FieldPath{2, 3, 10, 1, 4}, false, true};
// active_bands.band_2.focus_pipeline.base.iq_corrections.amplitude
inline constexpr FieldDescriptor active_bands_band_2_focus_pipeline_base_iq_corrections_amplitude{FieldPath{2, 3, 10, 1, 4, 1001}, false, true};
// active_bands.band_2.focus_pipeline.base.iq_corrections.amplitude.value
inline constexpr FieldDescriptor active_bands_band_2_focus_pipeline_base_iq_corrections_amplitude_value{FieldPath{2, 3, 10, 1, 4, 1001, 1}, false, true};
// active_bands.band_2.focus_pipeline.base.iq_corrections.amplitude.coarse_delta
inline constexpr FieldDescriptor active_bands_band_2_focus_pipeline_base_iq_corrections_amplitude_coarse_delta{FieldPath{2, 3, 10, 1, 4, 1001, 2}, false, true};
// active_bands.band_2.focus_pipeline.base.iq_corrections.amplitude.fine_delta
inline constexpr FieldDescriptor active_bands_band_2_focus_pipeline_base_iq_corrections_amplitude_fine_delta{FieldPath{2, 3, 10, 1, 4, 1001, 3}, false, true};
// active_bands.band_2.focus_pipeline.base.iq_corrections.amplitude.use_fine
inline constexpr FieldDescriptor active_bands_band_2_focus_pipeline_base_iq_corrections_amplitude_use_fine{FieldPath{2, 3, 10, 1, 4, 1001, 4}, false, true};
// active_bands.band_2.focus_pipeline.base.iq_corrections.phase
inline constexpr FieldDescriptor active_bands_band_2_focus_pipeline_base_iq_corrections_phase{FieldPath{2, 3, 10, 1, 4, 1002}, false, true};
// active_bands.band_2.focus_pipeline.base.iq_corrections.phase.value
inline constexpr FieldDescriptor active_bands_band_2_focus_pipeline_base_iq_corrections_phase_value{FieldPath{2, 3, 10, 1, 4, 1002, 1}, false, true};
// active_bands.band_2.focus_pipeline.base.iq_corrections.phase.coarse_delta
inline constexpr FieldDescriptor active_bands_band_2_focus_pipeline_base_iq_corrections_phase_coarse_delta{FieldPath{2, 3, 10, 1, 4, 1002, 2}, false, true};
// active_bands.band_2.focus_pipeline.base.iq_corrections.phase.fine_delta
inline constexpr FieldDescriptor active_bands_band_2_focus_pipeline_base_iq_corrections_phase_fine_delta{FieldPath{2, 3, 10, 1, 4, 1002, 3}, false, true};
// active_bands.band_2.focus_pipeline.base.iq_corrections.phase.use_fine
inline constexpr FieldDescriptor active_bands_band_2_focus_pipeline_base_iq_corrections_phase_use_fine{FieldPath{2, 3, 10, 1, 4, 1002, 4}, false, true};
// active_bands.band_2.focus_pipeline.base.iq_corrections.dc_shift
inline constexpr FieldDescriptor active_bands_band_2_focus_pipeline_base_iq_corrections_dc_shift{FieldPath{2, 3, 10, 1, 4, 1003}, false, true};
// active_bands.band_2.focus_pipeline.base.iq_corrections.dc_shift.value
inline constexpr FieldDescriptor active_bands_band_2_focus_pipeline_base_iq_corrections_dc_shift_value{FieldPath{2, 3, 10, 1, 4, 1003, 1}, false, true};
// active_bands.band_2.focus_pipeline.base.iq_corrections.dc_shift.coarse_delta
inline constexpr FieldDescriptor active_bands_band_2_focus_pipeline_base_iq_corrections_dc_shift_coarse_delta{FieldPath{2, 3, 10, 1, 4, 1003, 2}, false, true};
// active_bands.band_2.focus_pipeline.base.iq_corrections.dc_shift.fine_delta
inline constexpr FieldDescriptor active_bands_band_2_focus_pipeline_base_iq_corrections_dc_shift_fine_delta{FieldPath{2, 3, 10, 1, 4, 1003, 3}, false, true};
// active_bands.band_2.focus_pipeline.base.iq_corrections.dc_shift.use_fine
inline constexpr FieldDescriptor active_bands_band_2_focus_pipeline_base_iq_corrections_dc_shift_use_fine{FieldPath{2, 3, 10, 1, 4, 1003, 4}, false, true};
// active_bands.band_2.focus_pipeline.mute
inline constexpr FieldDescriptor active_bands_band_2_focus_pipeline_mute{FieldPath{2, 3, 10, 2}, false, true};
// active_bands.band_2.focus_pipeline.agc_speed
inline constexpr FieldDescriptor active_bands_band_2_focus_pipeline_agc_speed{FieldPath{2, 3, 10, 3}, false, true};
// active_bands.band_2.pipeline_a
inline constexpr FieldDescriptor active_bands_band_2_pipeline_a{FieldPath{2, 3, 11}, false, false};
// active_bands.band_2.pipeline_a.base
inline constexpr FieldDescriptor active_bands_band_2_pipeline_a_base{FieldPath{2, 3, 11, 1}, false, false};
// active_bands.band_2.pipeline_a.base.mode_request
inline constexpr FieldDescriptor active_bands_band_2_pipeline_a_base_mode_request{FieldPath{2, 3, 11, 1, 1}, true, false};
// active_bands.band_2.pipeline_a.base.mode
inline constexpr FieldDescriptor active_bands_band_2_pipeline_a_base_mode{FieldPath{2, 3, 11, 1, 2}, false, false};
// active_bands.band_2.pipeline_a.base.mode.type
inline constexpr FieldDescriptor active_bands_band_2_pipeline_a_base_mode_type{FieldPath{2, 3, 11, 1, 2, 1}, false, false};
// active_bands.band_2.pipeline_a.base.mode.name
inline constexpr FieldDescriptor active_bands_band_2_pipeline_a_base_mode_name{FieldPath{2, 3, 11, 1, 2, 2}, false, false};
// active_bands.band_2.pipeline_a.base.mode.label
inline constexpr FieldDescriptor active_bands_band_2_pipeline_a_base_mode_label{FieldPath{2, 3, 11, 1, 2, 3}, false, false};
// active_bands.band_2.pipeline_a.base.mode.lo_cut
inline constexpr FieldDescriptor active_bands_band_2_pipeline_a_base_mode_lo_cut{FieldPath{2, 3, 11, 1, 2, 4}, false, false};
// active_bands.band_2.pipeline_a.base.mode.hi_cut
inline constexpr FieldDescriptor active_bands_band_2_pipeline_a_base_mode_hi_cut{FieldPath{2, 3, 11, 1, 2, 5}, false, false};
// active_bands.band_2.pipeline_a.base.mode.offset
inline constexpr FieldDescriptor active_bands_band_2_pipeline_a_base_mode_offset{FieldPath{2, 3, 11, 1, 2, 6}, false, false};
// active_bands.band_2.pipeline_a.base.rf
inline constexpr FieldDescriptor active_bands_band_2_pipeline_a_base_rf{FieldPath{2, 3, 11, 1, 3}, false, false};
// active_bands.band_2.pipeline_a.base.rf.frequency
inline constexpr FieldDescriptor active_bands_band_2_pipeline_a_base_rf_frequency{FieldPath{2, 3, 11, 1, 3, 1001}, false, false};
// active_bands.band_2.pipeline_a.base.rf.frequency.value
inline constexpr FieldDescriptor active_bands_band_2_pipeline_a_base_rf_frequency_value{FieldPath{2, 3, 11, 1, 3, 1001, 1}, false, false};
// active_bands.band_2.pipeline_a.base.rf.frequency.coarse_delta
inline constexpr FieldDescriptor active_bands_band_2_pipeline_a_base_rf_frequency_coarse_delta{FieldPath{2, 3, 11, 1, 3, 1001, 2}, false, false};
// active_bands.band_2.pipeline_a.base.rf.frequency.fine_delta
inline constexpr FieldDescriptor active_bands_band_2_pipeline_a_base_rf_frequency_fine_delta{FieldPath{2, 3, 11, 1, 3, 1001, 3}, false, false};
// active_bands.band_2.pipeline_a.base.rf.frequency.use_fine
inline constexpr FieldDescriptor active_bands_band_2_pipeline_a_base_rf_frequency_use_fine{FieldPath{2, 3, 11, 1, 3, 1001, 4}, false, false};
// active_bands.band_2.pipeline_a.base.rf.max_negative_offset
inline constexpr FieldDescriptor active_bands_band_2_pipeline_a_base_rf_max_negative_offset{FieldPath{2, 3, 11, 1, 3, 4}, false, false};
// active_bands.band_2.pipeline_a.base.rf.max_positive_offset
inline constexpr FieldDescriptor active_bands_band_2_pipeline_a_base_rf_max_positive_offset{FieldPath{2, 3, 11, 1, 3, 5}, false, false};
// active_bands.band_2.pipeline_a.base.iq_corrections
inline constexpr FieldDescriptor active_bands_band_2_pipeline_a_base_iq_corrections{FieldPath{2, 3, 11, 1, 4}, false, false};
// active_bands.band_2.pipeline_a.base.iq_corrections.amplitude
inline constexpr FieldDescriptor active_bands_band_2_pipeline_a_base_iq_corrections_amplitude{FieldPath{2, 3, 11, 1, 4, 1001}, false, false};
// active_bands.band_2.pipeline_a.base.iq_corrections.amplitude.value
inline constexpr FieldDescriptor active_bands_band_2_pipeline_a_base_iq_corrections_amplitude_value{FieldPath{2, 3, 11, 1, 4, 1001, 1}, false, false};
// active_bands.band_2.pipeline_a.base.iq_corrections.amplitude.coarse_delta
inline constexpr FieldDescriptor active_bands_band_2_pipeline_a_base_iq_corrections_amplitude_coarse_delta{FieldPath{2, 3, 11, 1, 4, 1001, 2}, false, false};
// active_bands.band_2.pipeline_a.base.iq_corrections.amplitude.fine_delta
inline constexpr FieldDescriptor active_bands_band_2_pipeline_a_base_iq_corrections_amplitude_fine_delta{FieldPath{2, 3, 11, 1, 4, 1001, 3}, false, false};
// active_bands.band_2.pipeline_a.base.iq_corrections.amplitude.use_fine
inline constexpr FieldDescriptor active_bands_band_2_pipeline_a_base_iq_corrections_amplitude_use_fine{FieldPath{2, 3, 11, 1, 4, 1001, 4}, false, false};
// active_bands.band_2.pipeline_a.base.iq_corrections.phase
inline constexpr FieldDescriptor active_bands_band_2_pipeline_a_base_iq_corrections_phase{FieldPath{2, 3, 11, 1, 4, 1002}, false, false};
// active_bands.band_2.pipeline_a.base.iq_corrections.phase.value
inline constexpr FieldDescriptor active_bands_band_2_pipeline_a_base_iq_corrections_phase_value{FieldPath{2, 3, 11, 1, 4, 1002, 1}, false, false};
// active_bands.band_2.pipeline_a.base.iq_corrections.phase.coarse_delta
inline constexpr FieldDescriptor active_bands_band_2_pipeline_a_base_iq_corrections_phase_coarse_delta{FieldPath{2, 3, 11, 1, 4, 1002, 2}, false, false};
// active_bands.band_2.pipeline_a.base.iq_corrections.phase.fine_delta
inline constexpr FieldDescriptor active_bands_band_2_pipeline_a_base_iq_corrections_phase_fine_delta{FieldPath{2, 3, 11, 1, 4, 1002, 3}, false, false};
// active_bands.band_2.pipeline_a.base.iq_corrections.phase.use_fine
inline constexpr FieldDescriptor active_bands_band_2_pipeline_a_base_iq_corrections_phase_use_fine{FieldPath{2, 3, 11, 1, 4, 1002, 4}, false, false};
// active_bands.band_2.pipeline_a.base.iq_corrections.dc_shift
inline constexpr FieldDescriptor active_bands_band_2_pipeline_a_base_iq_corrections_dc_shift{FieldPath{2, 3, 11, 1, 4, 1003}, false, false};
// active_bands.band_2.pipeline_a.base.iq_corrections.dc_shift.value
inline constexpr FieldDescriptor active_bands_band_2_pipeline_a_base_iq_corrections_dc_shift_value{FieldPath{2, 3, 11, 1, 4, 1003, 1}, false, false};
// active_bands.band_2.pipeline_a.base.iq_corrections.dc_shift.coarse_delta
inline constexpr FieldDescriptor active_bands_band_2_pipeline_a_base_iq_corrections_dc_shift_coarse_delta{FieldPath{2, 3, 11, 1, 4, 1003, 2}, false, false};
// active_bands.band_2.pipeline_a.base.iq_corrections.dc_shift.fine_delta
inline constexpr FieldDescriptor active_bands_band_2_pipeline_a_base_iq_corrections_dc_shift_fine_delta{FieldPath{2, 3, 11, 1, 4, 1003, 3}, false, false};
// active_bands.band_2.pipeline_a.base.iq_corrections.dc_shift.use_fine
inline constexpr FieldDescriptor active_bands_band_2_pipeline_a_base_iq_corrections_dc_shift_use_fine{FieldPath{2, 3, 11, 1, 4, 1003, 4}, false, false};
// active_bands.band_2.pipeline_a.mute
inline constexpr FieldDescriptor active_bands_band_2_pipeline_a_mute{FieldPath{2, 3, 11, 2}, false, false};
// active_bands.band_2.pipeline_a.agc_speed
inline constexpr FieldDescriptor active_bands_band_2_pipeline_a_agc_speed{FieldPath{2, 3, 11, 3}, false, false};
// active_bands.band_2.pipeline_b
inline constexpr FieldDescriptor active_bands_band_2_pipeline_b{FieldPath{2, 3, 12}, false, false};
// active_bands.band_2.pipeline_b.base
inline constexpr FieldDescriptor active_bands_band_2_pipeline_b_base{FieldPath{2, 3, 12, 1}, false, false};
// active_bands.band_2.pipeline_b.base.mode_request
inline constexpr FieldDescriptor active_bands_band_2_pipeline_b_base_mode_request{FieldPath{2, 3, 12, 1, 1}, true, false};
// active_bands.band_2.pipeline_b.base.mode
inline constexpr FieldDescriptor active_bands_band_2_pipeline_b_base_mode{FieldPath{2, 3, 12, 1, 2}, false, false};
// active_bands.band_2.pipeline_b.base.mode.type
inline constexpr FieldDescriptor active_bands_band_2_pipeline_b_base_mode_type{FieldPath{2, 3, 12, 1, 2, 1}, false, false};
// active_bands.band_2.pipeline_b.base.mode.name
inline constexpr FieldDescriptor active_bands_band_2_pipeline_b_base_mode_name{FieldPath{2, 3, 12, 1, 2, 2}, false, false};
// active_bands.band_2.pipeline_b.base.mode.label
inline constexpr FieldDescriptor active_bands_band_2_pipeline_b_base_mode_label{FieldPath{2, 3, 12, 1, 2, 3}, false, false};
// active_bands.band_2.pipeline_b.base.mode.lo_cut
inline constexpr FieldDescriptor active_bands_band_2_pipeline_b_base_mode_lo_cut{FieldPath{2, 3, 12, 1, 2, 4}, false, false};
// active_bands.band_2.pipeline_b.base.mode.hi_cut
inline constexpr FieldDescriptor active_bands_band_2_pipeline_b_base_mode_hi_cut{FieldPath{2, 3, 12, 1, 2, 5}, false, false};
// active_bands.band_2.pipeline_b.base.mode.offset
inline constexpr FieldDescriptor active_bands_band_2_pipeline_b_base_mode_offset{FieldPath{2, 3, 12, 1, 2, 6}, false, false};
// active_bands.band_2.pipeline_b.base.rf
inline constexpr FieldDescriptor active_bands_band_2_pipeline_b_base_rf{FieldPath{2, 3, 12, 1, 3}, false, false};
// active_bands.band_2.pipeline_b.base.rf.frequency
inline constexpr FieldDescriptor active_bands_band_2_pipeline_b_base_rf_frequency{FieldPath{2, 3, 12, 1, 3, 1001}, false, false};
// active_bands.band_2.pipeline_b.base.rf.frequency.value
inline constexpr FieldDescriptor active_bands_band_2_pipeline_b_base_rf_frequency_value{FieldPath{2, 3, 12, 1, 3, 1001, 1}, false, false};
// active_bands.band_2.pipeline_b.base.rf.frequency.coarse_delta
inline constexpr FieldDescriptor active_bands_band_2_pipeline_b_base_rf_frequency_coarse_delta{FieldPath{2, 3, 12, 1, 3, 1001, 2}, false, false};
// active_bands.band_2.pipeline_b.base.rf.frequency.fine_delta
inline constexpr FieldDescriptor active_bands_band_2_pipeline_b_base_rf_frequency_fine_delta{FieldPath{2, 3, 12, 1, 3, 1001, 3}, false, false};
// active_bands.band_2.pipeline_b.base.rf.frequency.use_fine
inline constexpr FieldDescriptor active_bands_band_2_pipeline_b_base_rf_frequency_use_fine{FieldPath{2, 3, 12, 1, 3, 1001, 4}, false, false};
// active_bands.band_2.pipeline_b.base.rf.max_negative_offset
inline constexpr FieldDescriptor active_bands_band_2_pipeline_b_base_rf_max_negative_offset{FieldPath{2, 3, 12, 1, 3, 4}, false, false};
// active_bands.band_2.pipeline_b.base.rf.max_positive_offset
inline constexpr FieldDescriptor active_bands_band_2_pipeline_b_base_rf_max_positive_offset{FieldPath{2, 3, 12, 1, 3, 5}, false, false};
// active_bands.band_2.pipeline_b.base.iq_corrections
inline constexpr FieldDescriptor active_bands_band_2_pipeline_b_base_iq_corrections{FieldPath{2, 3, 12, 1, 4}, false, false};
// active_bands.band_2.pipeline_b.base.iq_corrections.amplitude
inline constexpr FieldDescriptor active_bands_band_2_pipeline_b_base_iq_corrections_amplitude{FieldPath{2, 3, 12, 1, 4, 1001}, false, false};
// active_bands.band_2.pipeline_b.base.iq_corrections.amplitude.value
inline constexpr FieldDescriptor active_bands_band_2_pipeline_b_base_iq_corrections_amplitude_value{FieldPath{2, 3, 12, 1, 4, 1001, 1}, false, false};
// active_bands.band_2.pipeline_b.base.iq_corrections.amplitude.coarse_delta
inline constexpr FieldDescriptor active_bands_band_2_pipeline_b_base_iq_corrections_amplitude_coarse_delta{FieldPath{2, 3, 12, 1, 4, 1001, 2}, false, false};
// active_bands.band_2.pipeline_b.base.iq_corrections.amplitude.fine_delta
inline constexpr FieldDescriptor active_bands_band_2_pipeline_b_base_iq_corrections_amplitude_fine_delta{FieldPath{2, 3, 12, 1, 4, 1001, 3}, false, false};
// active_bands.band_2.pipeline_b.base.iq_corrections.amplitude.use_fine
inline constexpr FieldDescriptor active_bands_band_2_pipeline_b_base_iq_corrections_amplitude_use_fine{FieldPath{2, 3, 12, 1, 4, 1001, 4}, false, false};
// active_bands.band_2.pipeline_b.base.iq_corrections.phase
inline constexpr FieldDescriptor active_bands_band_2_pipeline_b_base_iq_corrections_phase{FieldPath{2, 3, 12, 1, 4, 1002}, false, false};
// active_bands.band_2.pipeline_b.base.iq_corrections.phase.value
inline constexpr FieldDescriptor active_bands_band_2_pipeline_b_base_iq_corrections_phase_value{FieldPath{2, 3, 12, 1, 4, 1002, 1}, false, false};
// active_bands.band_2.pipeline_b.base.iq_corrections.phase.coarse_delta
inline constexpr FieldDescriptor active_bands_band_2_pipeline_b_base_iq_corrections_phase_coarse_delta{FieldPath{2, 3, 12, 1, 4, 1002, 2}, false, false};
// active_bands.band_2.pipeline_b.base.iq_corrections.phase.fine_delta
inline constexpr FieldDescriptor active_bands_band_2_pipeline_b_base_iq_corrections_phase_fine_delta{FieldPath{2, 3, 12, 1, 4, 1002, 3}, false, false};
// active_bands.band_2.pipeline_b.base.iq_corrections.phase.use_fine
inline constexpr FieldDescriptor active_bands_band_2_pipeline_b_base_iq_corrections_phase_use_fine{FieldPath{2, 3, 12, 1, 4, 1002, 4}, false, false};
// active_bands.band_2.pipeline_b.base.iq_corrections.dc_shift
inline constexpr FieldDescriptor active_bands_band_2_pipeline_b_base_iq_corrections_dc_shift{FieldPath{2, 3, 12, 1, 4, 1003}, false, false};
// active_bands.band_2.pipeline_b.base.iq_corrections.dc_shift.value
inline constexpr FieldDescriptor active_bands_band_2_pipeline_b_base_iq_corrections_dc_shift_value{FieldPath{2, 3, 12, 1, 4, 1003, 1}, false, false};
// active_bands.band_2.pipeline_b.base.iq_corrections.dc_shift.coarse_delta
inline constexpr FieldDescriptor active_bands_band_2_pipeline_b_base_iq_corrections_dc_shift_coarse_delta{FieldPath{2, 3, 12, 1, 4, 1003, 2}, false, false};
// active_bands.band_2.pipeline_b.base.iq_corrections.dc_shift.fine_delta
inline constexpr FieldDescriptor active_bands_band_2_pipeline_b_base_iq_corrections_dc_shift_fine_delta{FieldPath{2, 3, 12, 1, 4, 1003, 3}, false, false};
// active_bands.band_2.pipeline_b.base.iq_corrections.dc_shift.use_fine
inline constexpr FieldDescriptor active_bands_band_2_pipeline_b_base_iq_corrections_dc_shift_use_fine{FieldPath{2, 3, 12, 1, 4, 1003, 4}, false, false};
// active_bands.band_2.pipeline_b.mute
inline constexpr FieldDescriptor active_bands_band_2_pipeline_b_mute{FieldPath{2, 3, 12, 2}, false, false};
// active_bands.band_2.pipeline_b.agc_speed
inline constexpr FieldDescriptor active_bands_band_2_pipeline_b_agc_speed{FieldPath{2, 3, 12, 3}, false, false};
// active_bands.band_2.is_multi_pipeline
inline constexpr FieldDescriptor active_bands_band_2_is_multi_pipeline{FieldPath{2, 3, 13}, true, false};
// active_bands.band_2.focus_pipeline_id
inline constexpr FieldDescriptor active_bands_band_2_focus_pipeline_id{FieldPath{2, 3, 14}, false, false};
// active_bands.band_2.tx_pipeline
inline constexpr FieldDescriptor active_bands_band_2_tx_pipeline{FieldPath{2, 3, 15}, false, false};
// active_bands.band_2.tx_pipeline.base
inline constexpr FieldDescriptor active_bands_band_2_tx_pipeline_base{FieldPath{2, 3, 15, 1}, false, false};
// active_bands.band_2.tx_pipeline.base.mode_request
inline constexpr FieldDescriptor active_bands_band_2_tx_pipeline_base_mode_request{FieldPath{2, 3, 15, 1, 1}, true, false};
// active_bands.band_2.tx_pipeline.base.mode
inline constexpr FieldDescriptor active_bands_band_2_tx_pipeline_base_mode{FieldPath{2, 3, 15, 1, 2}, false, false};
// active_bands.band_2.tx_pipeline.base.mode.type
inline constexpr FieldDescriptor active_bands_band_2_tx_pipeline_base_mode_type{FieldPath{2, 3, 15, 1, 2, 1}, false, false};
// active_bands.band_2.tx_pipeline.base.mode.name
inline constexpr FieldDescriptor active_bands_band_2_tx_pipeline_base_mode_name{FieldPath{2, 3, 15, 1, 2, 2}, false, false};
// active_bands.band_2.tx_pipeline.base.mode.label
inline constexpr FieldDescriptor active_bands_band_2_tx_pipeline_base_mode_label{FieldPath{2, 3, 15, 1, 2, 3}, false, false};
// active_bands.band_2.tx_pipeline.base.mode.lo_cut
inline constexpr FieldDescriptor active_bands_band_2_tx_pipeline_base_mode_lo_cut{FieldPath{2, 3, 15, 1, 2, 4}, false, false};
// active_bands.band_2.tx_pipeline.base.mode.hi_cut
inline constexpr FieldDescriptor active_bands_band_2_tx_pipeline_base_mode_hi_cut{FieldPath{2, 3, 15, 1, 2, 5}, false, false};
// active_bands.band_2.tx_pipeline.base.mode.offset
inline constexpr FieldDescriptor active_bands_band_2_tx_pipeline_base_mode_offset{FieldPath{2, 3, 15, 1, 2, 6}, false, false};
// active_bands.band_2.tx_pipeline.base.rf
inline constexpr FieldDescriptor active_bands_band_2_tx_pipeline_base_rf{FieldPath{2, 3, 15, 1, 3}, false, false};
// active_bands.band_2.tx_pipeline.base.rf.frequency
inline constexpr FieldDescriptor active_bands_band_2_tx_pipeline_base_rf_frequency{FieldPath{2, 3, 15, 1, 3, 1001}, false, false};
// active_bands.band_2.tx_pipeline.base.rf.frequency.value
inline constexpr FieldDescriptor active_bands_band_2_tx_pipeline_base_rf_frequency_value{FieldPath{2, 3, 15, 1, 3, 1001, 1}, false, false};
// active_bands.band_2.tx_pipeline.base.rf.frequency.coarse_delta
inline constexpr FieldDescriptor active_bands_band_2_tx_pipeline_base_rf_frequency_coarse_delta{FieldPath{2, 3, 15, 1, 3, 1001, 2}, false, false};
// active_bands.band_2.tx_pipeline.base.rf.frequency.fine_delta
inline constexpr FieldDescriptor active_bands_band_2_tx_pipeline_base_rf_frequency_fine_delta{FieldPath{2, 3, 15, 1, 3, 1001, 3}, false, false};
// active_bands.band_2.tx_pipeline.base.rf.frequency.use_fine
inline constexpr FieldDescriptor active_bands_band_2_tx_pipeline_base_rf_frequency_use_fine{FieldPath{2, 3, 15, 1, 3, 1001, 4}, false, false};
// active_bands.band_2.tx_pipeline.base.rf.max_negative_offset
inline constexpr FieldDescriptor active_bands_band_2_tx_pipeline_base_rf_max_negative_offset{FieldPath{2, 3, 15, 1, 3, 4}, false, false};
// active_bands.band_2.tx_pipeline.base.rf.max_positive_offset
inline constexpr FieldDescriptor active_bands_band_2_tx_pipeline_base_rf_max_positive_offset{FieldPath{2, 3, 15, 1, 3, 5}, false, false};
// active_bands.band_2.tx_pipeline.base.iq_corrections
inline constexpr FieldDescriptor active_bands_band_2_tx_pipeline_base_iq_corrections{FieldPath{2, 3, 15, 1, 4}, false, false};
// active_bands.band_2.tx_pipeline.base.iq_corrections.amplitude
inline constexpr FieldDescriptor active_bands_band_2_tx_pipeline_base_iq_corrections_amplitude{FieldPath{2, 3, 15, 1, 4, 1001}, false, false};
// active_bands.band_2.tx_pipeline.base.iq_corrections.amplitude.value
inline constexpr FieldDescriptor active_bands_band_2_tx_pipeline_base_iq_corrections_amplitude_value{FieldPath{2, 3, 15, 1, 4, 1001, 1}, false, false};
// active_bands.band_2.tx_pipeline.base.iq_corrections.amplitude.coarse_delta
inline constexpr FieldDescriptor active_bands_band_2_tx_pipeline_base_iq_corrections_amplitude_coarse_delta{FieldPath{2, 3, 15, 1, 4, 1001, 2}, false, false};
// active_bands.band_2.tx_pipeline.base.iq_corrections.amplitude.fine_delta
inline constexpr FieldDescriptor active_bands_band_2_tx_pipeline_base_iq_corrections_amplitude_fine_delta{FieldPath{2, 3, 15, 1, 4, 1001, 3}, false, false};
// active_bands.band_2.tx_pipeline.base.iq_corrections.amplitude.use_fine
inline constexpr FieldDescriptor active_bands_band_2_tx_pipeline_base_iq_corrections_amplitude_use_fine{FieldPath{2, 3, 15, 1, 4, 1001, 4}, false, false};
// active_bands.band_2.tx_pipeline.base.iq_corrections.phase
inline constexpr FieldDescriptor active_bands_band_2_tx_pipeline_base_iq_corrections_phase{FieldPath{2, 3, 15, 1, 4, 1002}, false, false};
// active_bands.band_2.tx_pipeline.base.iq_corrections.phase.value
inline constexpr FieldDescriptor active_bands_band_2_tx_pipeline_base_iq_corrections_phase_value{FieldPath{2, 3, 15, 1, 4, 1002, 1}, false, false};
// active_bands.band_2.tx_pipeline.base.iq_corrections.phase.coarse_delta
inline constexpr FieldDescriptor active_bands_band_2_tx_pipeline_base_iq_corrections_phase_coarse_delta{FieldPath{2, 3, 15, 1, 4, 1002, 2}, false, false};
// active_bands.band_2.tx_pipeline.base.iq_corrections.phase.fine_delta
inline constexpr FieldDescriptor active_bands_band_2_tx_pipeline_base_iq_corrections_phase_fine_delta{FieldPath{2, 3, 15, 1, 4, 1002, 3}, false, false};
// active_bands.band_2.tx_pipeline.base.iq_corrections.phase.use_fine
inline constexpr FieldDescriptor active_bands_band_2_tx_pipeline_base_iq_corrections_phase_use_fine{FieldPath{2, 3, 15, 1, 4, 1002, 4}, false, false};
// active_bands.band_2.tx_pipeline.base.iq_corrections.dc_shift
inline constexpr FieldDescriptor active_bands_band_2_tx_pipeline_base_iq_corrections_dc_shift{FieldPath{2, 3, 15, 1, 4, 1003}, false, false};
// active_bands.band_2.tx_pipeline.base.iq_corrections.dc_shift.value
inline constexpr FieldDescriptor active_bands_band_2_tx_pipeline_base_iq_corrections_dc_shift_value{FieldPath{2, 3, 15, 1, 4, 1003, 1}, false, false};
// active_bands.band_2.tx_pipeline.base.iq_corrections.dc_shift.coarse_delta
inline constexpr FieldDescriptor active_bands_band_2_tx_pipeline_base_iq_corrections_dc_shift_coarse_delta{FieldPath{2, 3, 15, 1, 4, 1003, 2}, false, false};
// active_bands.band_2.tx_pipeline.base.iq_corrections.dc_shift.fine_delta
inline constexpr FieldDescriptor active_bands_band_2_tx_pipeline_base_iq_corrections_dc_shift_fine_delta{FieldPath{2, 3, 15, 1, 4, 1003, 3}, false, false};
// active_bands.band_2.tx_pipeline.base.iq_corrections.dc_shift.use_fine
inline constexpr FieldDescriptor active_bands_band_2_tx_pipeline_base_iq_corrections_dc_shift_use_fine{FieldPath{2, 3, 15, 1, 4, 1003, 4}, false, false};
// active_bands.band_2.tx_pipeline_id
inline constexpr FieldDescriptor active_bands_band_2_tx_pipeline_id{FieldPath{2, 3, 16}, false, false};
// active_bands.focus_band_id
inline constexpr FieldDescriptor active_bands_focus_band_id{FieldPath{2, 4}, false, false};
// active_bands.tx_band_id
inline constexpr FieldDescriptor active_bands_tx_band_id{FieldPath{2, 5}, false, false};
// active_bands.rx_band_id
inline constexpr FieldDescriptor active_bands_rx_band_id{FieldPath{2, 6}, false, false};
// active_bands.is_split
inline constexpr FieldDescriptor active_bands_is_split{FieldPath{2, 7}, true, false};
// receiver
inline constexpr FieldDescriptor receiver{FieldPath{3}, false, false};
// receiver.af
inline constexpr FieldDescriptor receiver_af{FieldPath{3, 2}, false, false};
// receiver.af.volume
inline constexpr FieldDescriptor receiver_af_volume{FieldPath{3, 2, 1001}, false, false};
// receiver.af.volume.value
inline constexpr FieldDescriptor receiver_af_volume_value{FieldPath{3, 2, 1001, 1}, false, false};
// receiver.af.volume.coarse_delta
inline constexpr FieldDescriptor receiver_af_volume_coarse_delta{FieldPath{3, 2, 1001, 2}, false, false};
// receiver.af.volume.fine_delta
inline constexpr FieldDescriptor receiver_af_volume_fine_delta{FieldPath{3, 2, 1001, 3}, false, false};
// receiver.af.volume.use_fine
inline constexpr FieldDescriptor receiver_af_volume_use_fine{FieldPath{3, 2, 1001, 4}, false, false};
// receiver.af.mute
inline constexpr FieldDescriptor receiver_af_mute{FieldPath{3, 2, 2}, false, false};
// transmitter
inline constexpr FieldDescriptor transmitter{FieldPath{4}, false, false};
// transmitter.mic
inline constexpr FieldDescriptor transmitter_mic{FieldPath{4, 2}, false, false};
// transmitter.mic.volume
inline constexpr FieldDescriptor transmitter_mic_volume{FieldPath{4, 2, 1001}, false, false};
// transmitter.mic.volume.value
inline constexpr FieldDescriptor transmitter_mic_volume_value{FieldPath{4, 2, 1001, 1}, false, false};
// transmitter.mic.volume.coarse_delta
inline constexpr FieldDescriptor transmitter_mic_volume_coarse_delta{FieldPath{4, 2, 1001, 2}, false, false};
// transmitter.mic.volume.fine_delta
inline constexpr FieldDescriptor transmitter_mic_volume_fine_delta{FieldPath{4, 2, 1001, 3}, false, false};
// transmitter.mic.volume.use_fine
inline constexpr FieldDescriptor transmitter_mic_volume_use_fine{FieldPath{4, 2, 1001, 4}, false, false};
// transmitter.mic.mute
inline constexpr FieldDescriptor transmitter_mic_mute{FieldPath{4, 2, 2}, false, false};
// ptt
inline constexpr FieldDescriptor ptt{FieldPath{10}, false, false};
}
