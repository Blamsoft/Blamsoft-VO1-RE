-- VO-1 GUI Script
-- Copyright 2014 Blamsoft, Inc.
format_version = "1.0"

front = jbox.panel{
	graphics= { main_node="/root/Panel" },
	widgets = {
		-- Device Name
		jbox.device_name{
			graphics={
				main_node="/root/gui/Device_Name",
			},
		},
		-- ui_group = "none"
		-- Pitch Bend Range Display
		jbox.value_display{
			graphics={
				main_node="/root/gui/Range_Display"
			},
			value = "/custom_properties/pitch_range",
			text_style = "Bold LCD font",
			text_color = { 0, 0, 0, 255 },
			-- ui_name = "Pitch Wheel Range"
			-- short_ui_name = "Range"
			-- shortest_ui_name = "PWR"
			-- min = 1
			-- max = 24
			-- default = 12
			-- stepped = true
		},
		-- Pitch Bend Range Control
		jbox.up_down_button{
			graphics={
				main_node="/root/gui/Range_Up_Down"
			},
			value = "/custom_properties/pitch_range",
		},
		-- Pitch Bend
		--jbox.number{
			-- value="/custom_properties/pitch_bend",
			-- performance = pitchbend
			-- iir = 0.99
		--},
		-- Glide Rate
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/Glide_Rate",
				boundaries={left=-14, right=14, bottom=-17, top=14},
				hit_boundaries={left=-12, right=12, bottom=-12, top=12},
			},
			value="/custom_properties/glide_rate",
			-- ui_name = "Glide Rate"
			-- short_ui_name = "Glide"
			-- shortest_ui_name = "Glid"
			-- min = 0
			-- max = 10
			-- decimals = 1
			-- iir = 0.995
		},
		-- ui_group = "Oscillator 1"
		-- OSC 1 LED
		jbox.sequence_meter{
			graphics={
				main_node="/root/gui/Main_Panel/OSC1/LED",
			},
			value="/custom_properties/osc1_led",
			-- ui_name = "OSC1 LED"
			-- min = 0
			-- max = 10
			-- stepped = true
			-- rt_owner = true
		},
		-- OSC 1 Frequency Range
	    jbox.sequence_fader{
			graphics={
				main_node="/root/gui/Main_Panel/OSC1/Freq_Range",
				boundaries={left=-6, right=6, bottom=-12, top=12},
			},
			value = "/custom_properties/osc1_mode",
			-- ui_name = "OSC1 Frequency Range"
			-- short_ui_name = "Range 1"
			-- shortest_ui_name = "Rng1"
			-- ui_selector_text = "Hi"
			-- ui_selector_text = "Lo"
		},
		-- OSC 1 Frequency
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/Main_Panel/OSC1/Frequency",
				boundaries={left=-16, right=16, bottom=-16, top=16},
				hit_boundaries={left=-15, right=15, bottom=-15, top=15},
			},
			value_switch = "/custom_properties/osc1_freq_sync",
			values={
				"/custom_properties/osc1_freq_normal",
				-- ui_name = "OSC 1 Frequency"
				-- short_ui_name = "OSC1 Fre"
				-- shortest_ui_name = "Fre1"
				-- default = 0
				-- min = -7
				-- max = 7
				-- decimals = 1
				-- iir = 0.995
				"/custom_properties/osc1_freq_synced",
				-- ui_name = "OSC 1 Frequency Synced"
				-- short_ui_name = "OSC1 Frs"
				-- shortest_ui_name = "Frs1"
				-- ui_selector_text = "16/4"
				-- ui_selector_text = "12/4"
				-- ui_selector_text = "8/4"
				-- ui_selector_text = "7/4"
				-- ui_selector_text = "3/2"
				-- ui_selector_text = "5/4"
				-- ui_selector_text = "4/4"
				-- ui_selector_text = "3/4"
				-- ui_selector_text = "1/2"
				-- ui_selector_text = "3/8"
				-- ui_selector_text = "1/4"
				-- ui_selector_text = "3/16"
				-- ui_selector_text = "1/8T"
				-- ui_selector_text = "1/8"
				-- ui_selector_text = "1/16T"
				-- ui_selector_text = "1/16"
				-- ui_selector_text = "1/32T"
				-- ui_selector_text = "1/32"
				-- ui_selector_text = "1/64T"
				-- ui_selector_text = "1/64"
				-- ui_selector_text = "1/128"
				-- default = 10
			},
		},
		-- OSC 1 Octave
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/Main_Panel/OSC1/Octave",
				boundaries={left=-16, right=16, bottom=-16, top=16},
				hit_boundaries={left=-14, right=14, bottom=-14, top=14},
			},
			value = "/custom_properties/osc1_octave",
			-- ui_name = "OSC 1 Octave"
			-- short_ui_name = "OSC1 Oct"
			-- shortest_ui_name = "Oct1"
			-- ui_selector_text = "32'"
			-- ui_selector_text = "16'"
			-- ui_selector_text = "8'"
			-- ui_selector_text = "4'"
			-- ui_selector_text = "2'"
			-- ui_selector_text = "1'"
			-- default = 2
		},
		-- OSC 1 Wave
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/Main_Panel/OSC1/Wave",
				boundaries={left=-14, right=14, bottom=-16, top=14},
				hit_boundaries={left=-12, right=12, bottom=-12, top=12},
			},
			value="/custom_properties/osc1_wave",
			-- ui_name = "OSC 1 Wave"
			-- short_ui_name = "OSC1 Wav"
			-- shortest_ui_name = "Wav1"
			-- min = 0
			-- max = 10
			-- decimals = 1
			-- iir = 0.99
		},
		-- OSC 1 Volume
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/Main_Panel/OSC1/Volume",
				boundaries={left=-14, right=14, bottom=-16, top=14},
				hit_boundaries={left=-12, right=12, bottom=-12, top=12},
			},
			value="/custom_properties/osc1_volume",
			-- ui_name = "OSC 1 Volume"
			-- short_ui_name = "OSC1 Vol"
			-- shortest_ui_name = "Vol1"
			-- min = 0
			-- max = 10
			-- decimals = 1
			-- default = 7.5
			-- iir = 0.995
		},
		-- OSC 1 Output
	    jbox.sequence_fader{
			graphics={
				main_node="/root/gui/Main_Panel/OSC1/Output",
				boundaries={left=-6, right=6, bottom=-12, top=12},
			},
			value = "/custom_properties/osc1_output",
			-- ui_name = "Oscillator 1 Output"
			-- short_ui_name = "1 Out"
			-- shortest_ui_name = "1Out"
			-- ui_selector_text = "Off"
			-- ui_selector_text = "On"
			-- crossfade = 10 ms
			-- default = 1
		},
		-- 2-1 Sync
	    jbox.sequence_fader{
			graphics={
				main_node="/root/gui/Main_Panel/OSC1/2_1_Sync",
				boundaries={left=-6, right=6, bottom=-12, top=12},
			},
			value = "/custom_properties/two_one_sync",
			-- ui_name = "OSC2-OSC1 Sync"
			-- short_ui_name = "Sync 2-1"
			-- shortest_ui_name = "OSyn"
			-- ui_selector_text = "Off"
			-- ui_selector_text = "On"
		},
		-- 2-1 FM
	    jbox.sequence_fader{
			graphics={
				main_node="/root/gui/Main_Panel/OSC1/2_1_FM",
				boundaries={left=-6, right=6, bottom=-12, top=12},
			},
			value = "/custom_properties/two_one_fm",
			-- ui_name = "OSC2-OSC1 FM"
			-- short_ui_name = "FM 2-1"
			-- shortest_ui_name = "FM"
			-- ui_selector_text = "Off"
			-- ui_selector_text = "On"
		},
	    jbox.toggle_button{
			graphics={
				main_node="/root/gui/Main_Panel/OSC1_Fine"
			},
			value = "/custom_properties/osc1_freq_fine",
			-- ui_name = "OSC1 Frequency Fine"
			-- short_ui_name = "OSC1 /10"
			-- shortest_ui_name = "1/10"
		},
	    jbox.toggle_button{
			graphics={
				main_node="/root/gui/Main_Panel/OSC1_Synced"
			},
			value = "/custom_properties/osc1_freq_sync",
			-- ui_name = "OSC1 Frequency Synced"
			-- short_ui_name = "1 Synced"
			-- shortest_ui_name = "1Syn"
		},
		-- ui_group = "Oscillator 2"
		-- OSC 2 LED
		jbox.sequence_meter{
			graphics={
				main_node="/root/gui/Main_Panel/OSC2/LED",
			},
			value="/custom_properties/osc2_led",
			-- ui_name = "OSC2 LED"
			-- min = 0
			-- max = 10
			-- stepped = true
			-- rt_owner = true
		},
		-- OSC 2 Frequency Range
	    jbox.sequence_fader{
			graphics={
				main_node="/root/gui/Main_Panel/OSC2/Freq_Range",
				boundaries={left=-6, right=6, bottom=-12, top=12},
			},
			value = "/custom_properties/osc2_mode",
			-- ui_name = "OSC2 Frequency Range"
			-- short_ui_name = "Range 2"
			-- shortest_ui_name = "Rng2"
			-- ui_selector_text = "Hi"
			-- ui_selector_text = "Lo"
		},
		-- OSC 2 Frequency
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/Main_Panel/OSC2/Frequency",
				boundaries={left=-16, right=16, bottom=-16, top=16},
				hit_boundaries={left=-15, right=15, bottom=-15, top=15},
			},
			value_switch = "/custom_properties/osc2_freq_sync",
			values={
				"/custom_properties/osc2_freq_normal",
				-- ui_name = "OSC 2 Frequency"
				-- short_ui_name = "OSC2 Fre"
				-- shortest_ui_name = "Fre2"
				-- default = 0
				-- min = -7
				-- max = 7
				-- decimals = 1
				-- iir = 0.995
				"/custom_properties/osc2_freq_synced",
				-- ui_name = "OSC 2 Frequency Synced"
				-- short_ui_name = "OSC2 Frs"
				-- shortest_ui_name = "Frs2"
				-- ui_selector_text = "16/4"
				-- ui_selector_text = "12/4"
				-- ui_selector_text = "8/4"
				-- ui_selector_text = "7/4"
				-- ui_selector_text = "3/2"
				-- ui_selector_text = "5/4"
				-- ui_selector_text = "4/4"
				-- ui_selector_text = "3/4"
				-- ui_selector_text = "1/2"
				-- ui_selector_text = "3/8"
				-- ui_selector_text = "1/4"
				-- ui_selector_text = "3/16"
				-- ui_selector_text = "1/8T"
				-- ui_selector_text = "1/8"
				-- ui_selector_text = "1/16T"
				-- ui_selector_text = "1/16"
				-- ui_selector_text = "1/32T"
				-- ui_selector_text = "1/32"
				-- ui_selector_text = "1/64T"
				-- ui_selector_text = "1/64"
				-- ui_selector_text = "1/128"
				-- default = 10
			},
		},
		-- OSC 2 Octave
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/Main_Panel/OSC2/Octave",
				boundaries={left=-16, right=16, bottom=-16, top=16},
				hit_boundaries={left=-14, right=14, bottom=-14, top=14},
			},
			value = "/custom_properties/osc2_octave",
			-- ui_name = "OSC 2 Octave"
			-- short_ui_name = "OSC2 Oct"
			-- shortest_ui_name = "Oct2"
			-- ui_selector_text = "32'"
			-- ui_selector_text = "16'"
			-- ui_selector_text = "8'"
			-- ui_selector_text = "4'"
			-- ui_selector_text = "2'"
			-- ui_selector_text = "1'"
			-- default = 2
		},
		-- OSC 2 Wave
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/Main_Panel/OSC2/Wave",
				boundaries={left=-14, right=14, bottom=-16, top=14},
				hit_boundaries={left=-12, right=12, bottom=-12, top=12},
			},
			value="/custom_properties/osc2_wave",
			-- ui_name = "OSC 2 Wave"
			-- short_ui_name = "OSC2 Wav"
			-- shortest_ui_name = "Wav2"
			-- min = 0
			-- max = 10
			-- decimals = 1
			-- iir = 0.99
		},
		-- OSC 2 Volume
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/Main_Panel/OSC2/Volume",
				boundaries={left=-14, right=14, bottom=-16, top=14},
				hit_boundaries={left=-12, right=12, bottom=-12, top=12},
			},
			value="/custom_properties/osc2_volume",
			-- ui_name = "OSC 2 Volume"
			-- short_ui_name = "OSC2 Vol"
			-- shortest_ui_name = "Vol2"
			-- min = 0
			-- max = 10
			-- decimals = 1
			-- default = 7.5
			-- iir = 0.995
		},
		-- OSC 2 Output
	    jbox.sequence_fader{
			graphics={
				main_node="/root/gui/Main_Panel/OSC2/Output",
				boundaries={left=-6, right=6, bottom=-12, top=12},
			},
			value = "/custom_properties/osc2_output",
			-- ui_name = "Oscillator 2 Output"
			-- short_ui_name = "2 Out"
			-- shortest_ui_name = "2Out"
			-- ui_selector_text = "Off"
			-- ui_selector_text = "On"
			-- crossfade = 10 ms
		},
	    jbox.toggle_button{
			graphics={
				main_node="/root/gui/Main_Panel/OSC2_Fine"
			},
			value = "/custom_properties/osc2_freq_fine",
			-- ui_name = "OSC2 Frequency Fine"
			-- short_ui_name = "OSC2 /10"
			-- shortest_ui_name = "2/10"
		},
	    jbox.toggle_button{
			graphics={
				main_node="/root/gui/Main_Panel/OSC2_Synced"
			},
			value = "/custom_properties/osc2_freq_sync",
			-- ui_name = "OSC2 Frequency Synced"
			-- short_ui_name = "2 Synced"
			-- shortest_ui_name = "2Syn"
		},
		-- ui_group = "Noise"
		-- Noise LED
		jbox.sequence_meter{
			graphics={
				main_node="/root/gui/Main_Panel/Noise/LED",
			},
			value="/custom_properties/noise_led",
			-- ui_name = "Noise LED"
			-- min = 0
			-- max = 10
			-- stepped = true
			-- rt_owner = true
		},
		-- Noise Type
	    jbox.sequence_fader{
			graphics={
				main_node="/root/gui/Main_Panel/Noise/Type",
				boundaries={left=-6, right=6, bottom=-12, top=12},
			},
			value = "/custom_properties/noise_type",
			-- ui_name = "Noise Type"
			-- short_ui_name = "Noise"
			-- shortest_ui_name = "NTyp"
			-- ui_selector_text = "Classic"
			-- ui_selector_text = "White"
			-- crossfade = 10 ms
		},
		-- Noise Volume
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/Main_Panel/Noise/Volume",
				boundaries={left=-14, right=14, bottom=-17, top=14},
				hit_boundaries={left=-12, right=12, bottom=-12, top=12},
			},
			value="/custom_properties/noise_volume",
			-- ui_name = "Noise Volume"
			-- short_ui_name = "N Vol"
			-- shortest_ui_name = "NVol"
			-- min = 0
			-- max = 10
			-- decimals = 1
			-- default = 7.5
			-- iir = 0.995
		},
		-- Noise Output
	    jbox.sequence_fader{
			graphics={
				main_node="/root/gui/Main_Panel/Noise/Output",
				boundaries={left=-6, right=6, bottom=-12, top=12},
			},
			value = "/custom_properties/noise_output",
			-- ui_name = "Noise Output"
			-- short_ui_name = "N Out"
			-- shortest_ui_name = "NOut"
			-- ui_selector_text = "Off"
			-- ui_selector_text = "On"
			-- crossfade = 10 ms
		},
	},
}

back = jbox.panel{
	graphics={ main_node="/root/Panel" },
	widgets = {
		-- Device Name
		jbox.device_name{
			graphics={
				main_node="/root/Device_Name",
			},
		},
		-- Connections
		-- Pitch Bend
		jbox.cv_input_socket{
			graphics={
				main_node="/root/Sockets/CV_Sockets_Controls/CV_In_Pitch",
			},
			socket = "/cv_inputs/cv_in_pitch_bend",
			-- ui_name = "CV Input Pitch Bend"
			-- iir = 0.95
		},
		jbox.cv_trim_knob{
			graphics={
				main_node="/root/Sockets/CV_Sockets_Controls/CV_In_Pitch_Trim",
			},
			socket = "/cv_inputs/cv_in_pitch_bend",
		},
		-- OSC 1 Pitch
		jbox.cv_input_socket{
			graphics={
				main_node="/root/Sockets/CV_Sockets_Controls/CV_In_Pitch_1",
			},
			socket = "/cv_inputs/cv_in_pitch_osc1",
			-- ui_name = "CV Input OSC 1 Pitch"
			-- iir = 0.95
		},
		jbox.cv_trim_knob{
			graphics={
				main_node="/root/Sockets/CV_Sockets_Controls/CV_In_Pitch_1_Trim",
			},
			socket = "/cv_inputs/cv_in_pitch_osc1",
		},
		-- OSC 2 Pitch
		jbox.cv_input_socket{
			graphics={
				main_node="/root/Sockets/CV_Sockets_Controls/CV_In_Pitch_2",
			},
			socket = "/cv_inputs/cv_in_pitch_osc2",
			-- ui_name = "CV Input OSC 2 Pitch"
			-- iir = 0.95
		},
		jbox.cv_trim_knob{
			graphics={
				main_node="/root/Sockets/CV_Sockets_Controls/CV_In_Pitch_2_Trim",
			},
			socket = "/cv_inputs/cv_in_pitch_osc2",
		},
		-- FM
		jbox.audio_input_socket{
			graphics={
				main_node="/root/Sockets/CV_Sockets_Controls/Audio_In_FM",
			},
			socket = "/audio_inputs/audio_in_fm",
			-- ui_name = "Audio Input FM"
		},
		jbox.analog_knob{
			graphics={
				main_node="/root/Sockets/CV_Sockets_Controls/Audio_In_FM_Trim",
			},
			value = "/custom_properties/audio_in_fm_trim",
			-- ui_name = "FM Trim"
			-- min = 0
			-- max = 127
			-- default = 127
			-- decimals = 0
			-- midi_cc = none
		},
		-- OSC 1 Wave
		jbox.cv_input_socket{
			graphics={
				main_node="/root/Sockets/CV_Sockets_Controls/CV_In_Wave_1",
			},
			socket = "/cv_inputs/cv_in_wave_1",
			-- ui_name = "CV Input OSC 1 Wave"
			-- value = "/custom_properties/osc1_wave",
		},
		jbox.cv_trim_knob{
			graphics={
				main_node="/root/Sockets/CV_Sockets_Controls/CV_In_Wave_1_Trim",
			},
			socket = "/cv_inputs/cv_in_wave_1",
		},
		-- OSC 2 Wave
		jbox.cv_input_socket{
			graphics={
				main_node="/root/Sockets/CV_Sockets_Controls/CV_In_Wave_2",
			},
			socket = "/cv_inputs/cv_in_wave_2",
			-- ui_name = "CV Input OSC 2 Wave"
			-- value = "/custom_properties/osc2_wave",
		},
		jbox.cv_trim_knob{
			graphics={
				main_node="/root/Sockets/CV_Sockets_Controls/CV_In_Wave_2_Trim",
			},
			socket = "/cv_inputs/cv_in_wave_2",
		},
		-- Gate
		jbox.cv_input_socket{
			graphics={
				main_node="/root/Sockets/CV_Sockets_Gate/CV_In_1",
			},
			socket = "/cv_inputs/cv_in_gate",
			-- ui_name = "CV Input Gate"
			-- routing_target = gate
		},
		-- Note
		jbox.cv_input_socket{
			graphics={
				main_node="/root/Sockets/CV_Sockets_Note/CV_In_1",
			},
			socket = "/cv_inputs/cv_in_note",
			-- ui_name = "CV Input Note"
			-- routing_target = pitch
		},
		-- Gate Thru CV Outputs
		jbox.cv_output_socket{
			graphics={
				main_node="/root/Sockets/CV_Sockets_Gate_Thru/CV_Out_1",
			},
			socket = "/cv_outputs/cv_out_gate_thru",
			-- ui_name = "CV Output Gate Thru"
			-- routing_target = gate
		},
		-- Note Thru CV Outputs
		jbox.cv_output_socket{
			graphics={
				main_node="/root/Sockets/CV_Sockets_Note_Thru/CV_Out_1",
			},
			socket = "/cv_outputs/cv_out_note_thru",
			-- ui_name = "CV Output Note Thru"
			-- routing_target = pitch
		},
		-- Main CV Outputs
		jbox.cv_output_socket{
			graphics={
				main_node="/root/Sockets/CV_Sockets_Output/CV_Out_1",
			},
			socket = "/cv_outputs/cv_out_1",
			-- ui_name = "CV Output 1"
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/Sockets/CV_Sockets_Output/CV_Out_2",
			},
			socket = "/cv_outputs/cv_out_2",
			-- ui_name = "CV Output 2"
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/Sockets/CV_Sockets_Output/CV_Out_3",
			},
			socket = "/cv_outputs/cv_out_3",
			-- ui_name = "CV Output 3"
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/Sockets/CV_Sockets_Output/CV_Out_4",
			},
			socket = "/cv_outputs/cv_out_4",
			-- ui_name = "CV Output 4"
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/Sockets/CV_Sockets_Output/CV_Out_5",
			},
			socket = "/cv_outputs/cv_out_5",
			-- ui_name = "CV Output 5"
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/Sockets/CV_Sockets_Output/CV_Out_6",
			},
			socket = "/cv_outputs/cv_out_6",
			-- ui_name = "CV Output 6"
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/Sockets/CV_Sockets_Output/CV_Out_7",
			},
			socket = "/cv_outputs/cv_out_7",
			-- ui_name = "CV Output 7"
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/Sockets/CV_Sockets_Output/CV_Out_8",
			},
			socket = "/cv_outputs/cv_out_8",
			-- ui_name = "CV Output 8"
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/Sockets/CV_Sockets_Output/CV_Out_9",
			},
			socket = "/cv_outputs/cv_out_mono",
			-- ui_name = "CV Output Mono"
		},
		-- Main Audio Outputs
		jbox.audio_output_socket{
			graphics={
				main_node="/root/Sockets/Audio_Sockets_Output/Audio_Out_1",
			},
			socket = "/audio_outputs/audio_out_1",
			-- ui_name = "Audio Output 1"
		},
		jbox.audio_output_socket{
			graphics={
				main_node="/root/Sockets/Audio_Sockets_Output/Audio_Out_2",
			},
			socket = "/audio_outputs/audio_out_2",
			-- ui_name = "Audio Output 2"
		},
		jbox.audio_output_socket{
			graphics={
				main_node="/root/Sockets/Audio_Sockets_Output/Audio_Out_3",
			},
			socket = "/audio_outputs/audio_out_3",
			-- ui_name = "Audio Output 3"
		},
		jbox.audio_output_socket{
			graphics={
				main_node="/root/Sockets/Audio_Sockets_Output/Audio_Out_4",
			},
			socket = "/audio_outputs/audio_out_4",
			-- ui_name = "Audio Output 4"
		},
		jbox.audio_output_socket{
			graphics={
				main_node="/root/Sockets/Audio_Sockets_Output/Audio_Out_5",
			},
			socket = "/audio_outputs/audio_out_5",
			-- ui_name = "Audio Output 5"
		},
		jbox.audio_output_socket{
			graphics={
				main_node="/root/Sockets/Audio_Sockets_Output/Audio_Out_6",
			},
			socket = "/audio_outputs/audio_out_6",
			-- ui_name = "Audio Output 6"
		},
		jbox.audio_output_socket{
			graphics={
				main_node="/root/Sockets/Audio_Sockets_Output/Audio_Out_7",
			},
			socket = "/audio_outputs/audio_out_7",
			-- ui_name = "Audio Output 7"
		},
		jbox.audio_output_socket{
			graphics={
				main_node="/root/Sockets/Audio_Sockets_Output/Audio_Out_8",
			},
			socket = "/audio_outputs/audio_out_8",
			-- ui_name = "Audio Output 8"
		},
		jbox.audio_output_socket{
			graphics={
				main_node="/root/Sockets/Audio_Sockets_Output/Audio_Out_9",
			},
			socket = "/audio_outputs/audio_out_mono",
			-- ui_name = "Audio Output Mono"
		},
		-- Polarity
		jbox.sequence_fader{
			graphics={
				main_node="/root/Polarity",
				boundaries={left=-5, right=5, bottom=-10, top=10},
			},
			value = "/custom_properties/polarity",
			-- ui_name = "CV Output Polarity"
			-- default = 0
			-- ui_selector_text = "Unipolar"
			-- ui_selector_text = "Bipolar"
			-- midi_cc = none
		},
		-- Tuning
		jbox.zero_snap_knob{
			graphics={
				main_node="/root/Note_Stretch",
			},
			value="/custom_properties/osc_stretch",
			-- ui_name = "OSC Stretch"
			-- min = 0.98
			-- max = 1.02
			-- decimals = 4
			-- default = 1.0
			-- units = "semitones"
			-- midi_cc = none
		},
		jbox.analog_knob{
			graphics={
				main_node="/root/Drift_Amount",
			},
			value="/custom_properties/drift_amount",
			-- ui_name = "Drift Amount"
			-- min = 0
			-- max = 127
			-- default = 64
			-- midi_cc = none
		},
		-- Audio Out Tuning
		jbox.zero_snap_knob{
			graphics={
				main_node="/root/Sockets/Audio_Tuning/Audio_Out_1_Tuning",
			},
			value="/custom_properties/audio_out_1_tuning",
			-- ui_name = "Audio Out 1 Tuning"
			-- min = -0.5
			-- max = 0.5
			-- default = 0
			-- decimals = 2
			-- midi_cc = none
		},
		jbox.zero_snap_knob{
			graphics={
				main_node="/root/Sockets/Audio_Tuning/Audio_Out_2_Tuning",
			},
			value="/custom_properties/audio_out_2_tuning",
			-- ui_name = "Audio Out 2 Tuning"
			-- min = -0.5
			-- max = 0.5
			-- default = 0
			-- decimals = 2
			-- midi_cc = none
		},
		jbox.zero_snap_knob{
			graphics={
				main_node="/root/Sockets/Audio_Tuning/Audio_Out_3_Tuning",
			},
			value="/custom_properties/audio_out_3_tuning",
			-- ui_name = "Audio Out 3 Tuning"
			-- min = -0.5
			-- max = 0.5
			-- default = 0
			-- decimals = 2
			-- midi_cc = none
		},
		jbox.zero_snap_knob{
			graphics={
				main_node="/root/Sockets/Audio_Tuning/Audio_Out_4_Tuning",
			},
			value="/custom_properties/audio_out_4_tuning",
			-- ui_name = "Audio Out 4 Tuning"
			-- min = -0.5
			-- max = 0.5
			-- default = 0
			-- decimals = 2
			-- midi_cc = none
		},
		jbox.zero_snap_knob{
			graphics={
				main_node="/root/Sockets/Audio_Tuning/Audio_Out_5_Tuning",
			},
			value="/custom_properties/audio_out_5_tuning",
			-- ui_name = "Audio Out 5 Tuning"
			-- min = -0.5
			-- max = 0.5
			-- default = 0
			-- decimals = 2
			-- midi_cc = none
		},
		jbox.zero_snap_knob{
			graphics={
				main_node="/root/Sockets/Audio_Tuning/Audio_Out_6_Tuning",
			},
			value="/custom_properties/audio_out_6_tuning",
			-- ui_name = "Audio Out 6 Tuning"
			-- min = -0.5
			-- max = 0.5
			-- default = 0
			-- decimals = 2
			-- midi_cc = none
		},
		jbox.zero_snap_knob{
			graphics={
				main_node="/root/Sockets/Audio_Tuning/Audio_Out_7_Tuning",
			},
			value="/custom_properties/audio_out_7_tuning",
			-- ui_name = "Audio Out 7 Tuning"
			-- min = -0.5
			-- max = 0.5
			-- default = 0
			-- decimals = 2
			-- midi_cc = none
		},
		jbox.zero_snap_knob{
			graphics={
				main_node="/root/Sockets/Audio_Tuning/Audio_Out_8_Tuning",
			},
			value="/custom_properties/audio_out_8_tuning",
			-- ui_name = "Audio Out 8 Tuning"
			-- min = -0.5
			-- max = 0.5
			-- default = 0
			-- decimals = 2
			-- midi_cc = none
		},
		-- Placeholder
		jbox.placeholder{
			graphics={
				main_node="/root/Placeholder",
			},
		},
	}
}

folded_front = jbox.panel{
	graphics={ main_node="/root/Panel" },
	widgets = {
		-- Device Name
		jbox.device_name{
			graphics={
				main_node="/root/Device_Name",
			},
		},
	}
}

folded_back = jbox.panel{
	graphics={ main_node="/root/Panel" },
	widgets = {
		-- Device Name
		jbox.device_name{
			graphics={
				main_node="/root/Device_Name",
			},
		},
	},
	cable_origin = { main_node="/root/Cable_Origin" }
}


































































