-- VO-1 Oscillator Controller
-- Copyright 2014 Blamsoft, Inc.
format_version = "1.0"

sample_rate_setup = {
	native = {
		22050,
		44100,
		48000,
		88200,
		96000,
		192000
	}
}

rt_input_setup = {
	notify = {
		"/environment/*",
		"/note_states/*",
		"/transport/play_pos",
		"/transport/tempo",
		"/transport/request_reset_audio",
		"/custom_properties/*",
        "/audio_inputs/audio_in_fm/*",
        "/audio_outputs/audio_out_1/*",
        "/audio_outputs/audio_out_2/*",
        "/audio_outputs/audio_out_3/*",
        "/audio_outputs/audio_out_4/*",
        "/audio_outputs/audio_out_5/*",
        "/audio_outputs/audio_out_6/*",
        "/audio_outputs/audio_out_7/*",
        "/audio_outputs/audio_out_8/*",
        "/audio_outputs/audio_out_mono/*",
        "/cv_inputs/cv_in_pitch_bend/*",
        "/cv_inputs/cv_in_pitch_osc1/*",
        "/cv_inputs/cv_in_pitch_osc2/*",
        "/cv_inputs/cv_in_wave_1/*",
        "/cv_inputs/cv_in_wave_2/*",
        "/cv_inputs/cv_in_gate/*",
        "/cv_inputs/cv_in_note/*",
        "/cv_outputs/cv_out_gate_thru/*",
        "/cv_outputs/cv_out_note_thru/*",
        "/cv_outputs/cv_out_1/*",
        "/cv_outputs/cv_out_2/*",
        "/cv_outputs/cv_out_3/*",
        "/cv_outputs/cv_out_4/*",
        "/cv_outputs/cv_out_5/*",
        "/cv_outputs/cv_out_6/*",
        "/cv_outputs/cv_out_7/*",
        "/cv_outputs/cv_out_8/*",
        "/cv_outputs/cv_out_mono/*",
	}
}

