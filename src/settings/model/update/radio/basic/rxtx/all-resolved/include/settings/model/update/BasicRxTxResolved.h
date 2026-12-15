#pragma once
#include <settings/model/update/FieldDescriptor.h>

// Auto-generated pre-resolved field descriptors.
// Do not edit: regenerate with settings-model-update-all-resolved-generator.
//
// Every path is generated. Each is an inline constexpr constant, so only
// those actually used are emitted (as read-only data); the rest cost nothing.

namespace BasicRxTxResolved
{
// active_bands
inline constexpr FieldDescriptor active_bands{FieldPath{2}, false, false};
// active_bands.focus_band
inline constexpr FieldDescriptor active_bands_focus_band{FieldPath{2, 1}, false, false};
// active_bands.focus_band.band_request
inline constexpr FieldDescriptor active_bands_focus_band_band_request{FieldPath{2, 1, 1}, true, false};
// active_bands.focus_band.band
inline constexpr FieldDescriptor active_bands_focus_band_band{FieldPath{2, 1, 2}, false, false};
// active_bands.focus_band.band.name
inline constexpr FieldDescriptor active_bands_focus_band_band_name{FieldPath{2, 1, 2, 1}, false, false};
// active_bands.focus_band.band.label
inline constexpr FieldDescriptor active_bands_focus_band_band_label{FieldPath{2, 1, 2, 2}, false, false};
// active_bands.focus_band.band.lowest_frequency
inline constexpr FieldDescriptor active_bands_focus_band_band_lowest_frequency{FieldPath{2, 1, 2, 3}, false, false};
// active_bands.focus_band.band.highest_frequency
inline constexpr FieldDescriptor active_bands_focus_band_band_highest_frequency{FieldPath{2, 1, 2, 4}, false, false};
// active_bands.focus_band.band.landing_frequency
inline constexpr FieldDescriptor active_bands_focus_band_band_landing_frequency{FieldPath{2, 1, 2, 5}, false, false};
// active_bands.focus_band.band.default_fine_step
inline constexpr FieldDescriptor active_bands_focus_band_band_default_fine_step{FieldPath{2, 1, 2, 6}, false, false};
// active_bands.focus_band.band.default_coarse_step
inline constexpr FieldDescriptor active_bands_focus_band_band_default_coarse_step{FieldPath{2, 1, 2, 7}, false, false};
// active_bands.focus_band.band.default_mode
inline constexpr FieldDescriptor active_bands_focus_band_band_default_mode{FieldPath{2, 1, 2, 8}, false, false};
// active_bands.focus_band.band.default_mode.type
inline constexpr FieldDescriptor active_bands_focus_band_band_default_mode_type{FieldPath{2, 1, 2, 8, 1}, false, false};
// active_bands.focus_band.band.default_mode.name
inline constexpr FieldDescriptor active_bands_focus_band_band_default_mode_name{FieldPath{2, 1, 2, 8, 2}, false, false};
// active_bands.focus_band.band.default_mode.label
inline constexpr FieldDescriptor active_bands_focus_band_band_default_mode_label{FieldPath{2, 1, 2, 8, 3}, false, false};
// active_bands.focus_band.band.default_mode.lo_cut
inline constexpr FieldDescriptor active_bands_focus_band_band_default_mode_lo_cut{FieldPath{2, 1, 2, 8, 4}, false, false};
// active_bands.focus_band.band.default_mode.hi_cut
inline constexpr FieldDescriptor active_bands_focus_band_band_default_mode_hi_cut{FieldPath{2, 1, 2, 8, 5}, false, false};
// active_bands.focus_band.band.default_mode.offset
inline constexpr FieldDescriptor active_bands_focus_band_band_default_mode_offset{FieldPath{2, 1, 2, 8, 6}, false, false};
// active_bands.focus_band.mode_request
inline constexpr FieldDescriptor active_bands_focus_band_mode_request{FieldPath{2, 1, 3}, true, false};
// active_bands.focus_band.mode
inline constexpr FieldDescriptor active_bands_focus_band_mode{FieldPath{2, 1, 4}, false, false};
// active_bands.focus_band.mode.type
inline constexpr FieldDescriptor active_bands_focus_band_mode_type{FieldPath{2, 1, 4, 1}, false, false};
// active_bands.focus_band.mode.name
inline constexpr FieldDescriptor active_bands_focus_band_mode_name{FieldPath{2, 1, 4, 2}, false, false};
// active_bands.focus_band.mode.label
inline constexpr FieldDescriptor active_bands_focus_band_mode_label{FieldPath{2, 1, 4, 3}, false, false};
// active_bands.focus_band.mode.lo_cut
inline constexpr FieldDescriptor active_bands_focus_band_mode_lo_cut{FieldPath{2, 1, 4, 4}, false, false};
// active_bands.focus_band.mode.hi_cut
inline constexpr FieldDescriptor active_bands_focus_band_mode_hi_cut{FieldPath{2, 1, 4, 5}, false, false};
// active_bands.focus_band.mode.offset
inline constexpr FieldDescriptor active_bands_focus_band_mode_offset{FieldPath{2, 1, 4, 6}, false, false};
// active_bands.focus_band.rf
inline constexpr FieldDescriptor active_bands_focus_band_rf{FieldPath{2, 1, 5}, false, false};
// active_bands.focus_band.rf.frequency
inline constexpr FieldDescriptor active_bands_focus_band_rf_frequency{FieldPath{2, 1, 5, 1001}, false, false};
// active_bands.focus_band.rf.frequency.value
inline constexpr FieldDescriptor active_bands_focus_band_rf_frequency_value{FieldPath{2, 1, 5, 1001, 1}, false, false};
// active_bands.focus_band.rf.frequency.coarse_delta
inline constexpr FieldDescriptor active_bands_focus_band_rf_frequency_coarse_delta{FieldPath{2, 1, 5, 1001, 2}, false, false};
// active_bands.focus_band.rf.frequency.fine_delta
inline constexpr FieldDescriptor active_bands_focus_band_rf_frequency_fine_delta{FieldPath{2, 1, 5, 1001, 3}, false, false};
// active_bands.focus_band.rf.frequency.use_fine
inline constexpr FieldDescriptor active_bands_focus_band_rf_frequency_use_fine{FieldPath{2, 1, 5, 1001, 4}, false, false};
// active_bands.focus_band.rf.gain
inline constexpr FieldDescriptor active_bands_focus_band_rf_gain{FieldPath{2, 1, 5, 1002}, false, false};
// active_bands.focus_band.rf.gain.value
inline constexpr FieldDescriptor active_bands_focus_band_rf_gain_value{FieldPath{2, 1, 5, 1002, 1}, false, false};
// active_bands.focus_band.rf.gain.coarse_delta
inline constexpr FieldDescriptor active_bands_focus_band_rf_gain_coarse_delta{FieldPath{2, 1, 5, 1002, 2}, false, false};
// active_bands.focus_band.rf.gain.fine_delta
inline constexpr FieldDescriptor active_bands_focus_band_rf_gain_fine_delta{FieldPath{2, 1, 5, 1002, 3}, false, false};
// active_bands.focus_band.rf.gain.use_fine
inline constexpr FieldDescriptor active_bands_focus_band_rf_gain_use_fine{FieldPath{2, 1, 5, 1002, 4}, false, false};
// active_bands.focus_band.if
inline constexpr FieldDescriptor active_bands_focus_band_if{FieldPath{2, 1, 6}, false, false};
// active_bands.focus_band.if.gain
inline constexpr FieldDescriptor active_bands_focus_band_if_gain{FieldPath{2, 1, 6, 1001}, false, false};
// active_bands.focus_band.if.gain.value
inline constexpr FieldDescriptor active_bands_focus_band_if_gain_value{FieldPath{2, 1, 6, 1001, 1}, false, false};
// active_bands.focus_band.if.gain.coarse_delta
inline constexpr FieldDescriptor active_bands_focus_band_if_gain_coarse_delta{FieldPath{2, 1, 6, 1001, 2}, false, false};
// active_bands.focus_band.if.gain.fine_delta
inline constexpr FieldDescriptor active_bands_focus_band_if_gain_fine_delta{FieldPath{2, 1, 6, 1001, 3}, false, false};
// active_bands.focus_band.if.gain.use_fine
inline constexpr FieldDescriptor active_bands_focus_band_if_gain_use_fine{FieldPath{2, 1, 6, 1001, 4}, false, false};
// active_bands.focus_band.if.bandwidth
inline constexpr FieldDescriptor active_bands_focus_band_if_bandwidth{FieldPath{2, 1, 6, 2}, false, false};
// active_bands.focus_band.agc_speed
inline constexpr FieldDescriptor active_bands_focus_band_agc_speed{FieldPath{2, 1, 3}, false, false};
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
