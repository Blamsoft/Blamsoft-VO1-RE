-- VO-1 Oscillator Properties Script
-- Copyright 2013 Blamsoft, Inc.
format_version = "1.0"

custom_properties = jbox.property_set{
    document_owner = {
        properties = {
            pitch_range = jbox.number{
                property_tag = 200,
                default = 11,
                ui_name = jbox.ui_text("Pitch Wheel Range"),
                steps = 24,
                ui_type = jbox.ui_linear{
                    min = 1,
                    max = 24,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            pitch_bend = jbox.performance_pitchbend{
                property_tag = 201,
            },
            glide_rate = jbox.number{
                property_tag = 202,
                default = 0,
                ui_name = jbox.ui_text("Glide Rate"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=1},
                    },
                },
            },
            osc1_mode = jbox.number{
                property_tag = 203,
                default = 0,
                steps = 2,
                ui_name = jbox.ui_text("OSC1 Frequency Range"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Hi"),
                    jbox.ui_text("Lo"),
                },
            },
            osc1_freq_normal = jbox.number{
                property_tag = 204,
                default = 0.5,
                ui_name = jbox.ui_text("OSC 1 Frequency"),
                ui_type = jbox.ui_linear{
                    min = -7,
                    max = 7,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=1},
                    },
                },
            },
            osc1_freq_synced = jbox.number{
                property_tag = 205,
                default = 10,
                steps = 21,
                ui_name = jbox.ui_text("OSC 1 Frequency Synced"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("16/4"),
                    jbox.ui_text("12/4"),
                    jbox.ui_text("8/4"),
                    jbox.ui_text("7/4"),
                    jbox.ui_text("3/2"),
                    jbox.ui_text("5/4"),
                    jbox.ui_text("4/4"),
                    jbox.ui_text("3/4"),
                    jbox.ui_text("1/2"),
                    jbox.ui_text("3/8"),
                    jbox.ui_text("1/4"),
                    jbox.ui_text("3/16"),
                    jbox.ui_text("1/8T"),
                    jbox.ui_text("1/8"),
                    jbox.ui_text("1/16T"),
                    jbox.ui_text("1/16"),
                    jbox.ui_text("1/32T"),
                    jbox.ui_text("1/32"),
                    jbox.ui_text("1/64T"),
                    jbox.ui_text("1/64"),
                    jbox.ui_text("1/128"),
                },
            },
            osc1_octave = jbox.number{
                property_tag = 206,
                default = 2,
                steps = 6,
                ui_name = jbox.ui_text("OSC 1 Octave"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("32'"),
                    jbox.ui_text("16'"),
                    jbox.ui_text("8'"),
                    jbox.ui_text("4'"),
                    jbox.ui_text("2'"),
                    jbox.ui_text("1'"),
                },
            },
            osc1_wave = jbox.number{
                property_tag = 207,
                default = 0,
                ui_name = jbox.ui_text("OSC 1 Wave"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=1},
                    },
                },
            },
            osc1_volume = jbox.number{
                property_tag = 208,
                default = 0.75,
                ui_name = jbox.ui_text("OSC 1 Volume"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=1},
                    },
                },
            },
            osc1_output = jbox.number{
                property_tag = 209,
                default = 1,
                steps = 2,
                ui_name = jbox.ui_text("Oscillator 1 Output"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Off"),
                    jbox.ui_text("On"),
                },
            },
            two_one_sync = jbox.number{
                property_tag = 210,
                default = 0,
                steps = 2,
                ui_name = jbox.ui_text("OSC2-OSC1 Sync"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Off"),
                    jbox.ui_text("On"),
                },
            },
            two_one_fm = jbox.number{
                property_tag = 211,
                default = 0,
                steps = 2,
                ui_name = jbox.ui_text("OSC2-OSC1 FM"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Off"),
                    jbox.ui_text("On"),
                },
            },
            osc1_freq_fine = jbox.boolean{
                property_tag = 212,
                default = false,
                ui_name = jbox.ui_text("OSC1 Frequency Fine"),
                ui_type = jbox.ui_selector{jbox.ui_text("Off"), jbox.ui_text("On")},
            },
            osc1_freq_sync = jbox.boolean{
                property_tag = 213,
                default = false,
                ui_name = jbox.ui_text("OSC1 Frequency Synced"),
                ui_type = jbox.ui_selector{jbox.ui_text("Off"), jbox.ui_text("On")},
            },
            osc2_mode = jbox.number{
                property_tag = 214,
                default = 0,
                steps = 2,
                ui_name = jbox.ui_text("OSC2 Frequency Range"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Hi"),
                    jbox.ui_text("Lo"),
                },
            },
            osc2_freq_normal = jbox.number{
                property_tag = 215,
                default = 0.5,
                ui_name = jbox.ui_text("OSC 2 Frequency"),
                ui_type = jbox.ui_linear{
                    min = -7,
                    max = 7,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=1},
                    },
                },
            },
            osc2_freq_synced = jbox.number{
                property_tag = 216,
                default = 10,
                steps = 21,
                ui_name = jbox.ui_text("OSC 2 Frequency Synced"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("16/4"),
                    jbox.ui_text("12/4"),
                    jbox.ui_text("8/4"),
                    jbox.ui_text("7/4"),
                    jbox.ui_text("3/2"),
                    jbox.ui_text("5/4"),
                    jbox.ui_text("4/4"),
                    jbox.ui_text("3/4"),
                    jbox.ui_text("1/2"),
                    jbox.ui_text("3/8"),
                    jbox.ui_text("1/4"),
                    jbox.ui_text("3/16"),
                    jbox.ui_text("1/8T"),
                    jbox.ui_text("1/8"),
                    jbox.ui_text("1/16T"),
                    jbox.ui_text("1/16"),
                    jbox.ui_text("1/32T"),
                    jbox.ui_text("1/32"),
                    jbox.ui_text("1/64T"),
                    jbox.ui_text("1/64"),
                    jbox.ui_text("1/128"),
                },
            },
            osc2_octave = jbox.number{
                property_tag = 217,
                default = 2,
                steps = 6,
                ui_name = jbox.ui_text("OSC 2 Octave"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("32'"),
                    jbox.ui_text("16'"),
                    jbox.ui_text("8'"),
                    jbox.ui_text("4'"),
                    jbox.ui_text("2'"),
                    jbox.ui_text("1'"),
                },
            },
            osc2_wave = jbox.number{
                property_tag = 218,
                default = 0,
                ui_name = jbox.ui_text("OSC 2 Wave"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=1},
                    },
                },
            },
            osc2_volume = jbox.number{
                property_tag = 219,
                default = 0.75,
                ui_name = jbox.ui_text("OSC 2 Volume"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=1},
                    },
                },
            },
            osc2_output = jbox.number{
                property_tag = 220,
                default = 0,
                steps = 2,
                ui_name = jbox.ui_text("Oscillator 2 Output"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Off"),
                    jbox.ui_text("On"),
                },
            },
            osc2_freq_fine = jbox.boolean{
                property_tag = 221,
                default = false,
                ui_name = jbox.ui_text("OSC2 Frequency Fine"),
                ui_type = jbox.ui_selector{jbox.ui_text("Off"), jbox.ui_text("On")},
            },
            osc2_freq_sync = jbox.boolean{
                property_tag = 222,
                default = false,
                ui_name = jbox.ui_text("OSC2 Frequency Synced"),
                ui_type = jbox.ui_selector{jbox.ui_text("Off"), jbox.ui_text("On")},
            },
            noise_type = jbox.number{
                property_tag = 223,
                default = 0,
                steps = 2,
                ui_name = jbox.ui_text("Noise Type"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Classic"),
                    jbox.ui_text("White"),
                },
            },
            noise_volume = jbox.number{
                property_tag = 224,
                default = 0.75,
                ui_name = jbox.ui_text("Noise Volume"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=1},
                    },
                },
            },
            noise_output = jbox.number{
                property_tag = 225,
                default = 0,
                steps = 2,
                ui_name = jbox.ui_text("Noise Output"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Off"),
                    jbox.ui_text("On"),
                },
            },
            audio_in_fm_trim = jbox.number{
                property_tag = 226,
                default = 1,
                ui_name = jbox.ui_text("FM Trim"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 127,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            polarity = jbox.number{
                property_tag = 227,
                default = 0,
                steps = 2,
                ui_name = jbox.ui_text("CV Output Polarity"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Unipolar"),
                    jbox.ui_text("Bipolar"),
                },
            },
            osc_stretch = jbox.number{
                property_tag = 228,
                default = 0.5,
                ui_name = jbox.ui_text("OSC Stretch"),
                ui_type = jbox.ui_linear{
                    min = 0.98,
                    max = 1.02,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0 semitones"), base=1, default=true}, decimals=4},
                    },
                },
            },
            drift_amount = jbox.number{
                property_tag = 229,
                default = 0.503937007874016,
                ui_name = jbox.ui_text("Drift Amount"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 127,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            audio_out_1_tuning = jbox.number{
                property_tag = 230,
                default = 0.5,
                ui_name = jbox.ui_text("Audio Out 1 Tuning"),
                ui_type = jbox.ui_linear{
                    min = -0.5,
                    max = 0.5,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=2},
                    },
                },
            },
            audio_out_2_tuning = jbox.number{
                property_tag = 231,
                default = 0.5,
                ui_name = jbox.ui_text("Audio Out 2 Tuning"),
                ui_type = jbox.ui_linear{
                    min = -0.5,
                    max = 0.5,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=2},
                    },
                },
            },
            audio_out_3_tuning = jbox.number{
                property_tag = 232,
                default = 0.5,
                ui_name = jbox.ui_text("Audio Out 3 Tuning"),
                ui_type = jbox.ui_linear{
                    min = -0.5,
                    max = 0.5,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=2},
                    },
                },
            },
            audio_out_4_tuning = jbox.number{
                property_tag = 233,
                default = 0.5,
                ui_name = jbox.ui_text("Audio Out 4 Tuning"),
                ui_type = jbox.ui_linear{
                    min = -0.5,
                    max = 0.5,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=2},
                    },
                },
            },
            audio_out_5_tuning = jbox.number{
                property_tag = 234,
                default = 0.5,
                ui_name = jbox.ui_text("Audio Out 5 Tuning"),
                ui_type = jbox.ui_linear{
                    min = -0.5,
                    max = 0.5,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=2},
                    },
                },
            },
            audio_out_6_tuning = jbox.number{
                property_tag = 235,
                default = 0.5,
                ui_name = jbox.ui_text("Audio Out 6 Tuning"),
                ui_type = jbox.ui_linear{
                    min = -0.5,
                    max = 0.5,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=2},
                    },
                },
            },
            audio_out_7_tuning = jbox.number{
                property_tag = 236,
                default = 0.5,
                ui_name = jbox.ui_text("Audio Out 7 Tuning"),
                ui_type = jbox.ui_linear{
                    min = -0.5,
                    max = 0.5,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=2},
                    },
                },
            },
            audio_out_8_tuning = jbox.number{
                property_tag = 237,
                default = 0.5,
                ui_name = jbox.ui_text("Audio Out 8 Tuning"),
                ui_type = jbox.ui_linear{
                    min = -0.5,
                    max = 0.5,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=2},
                    },
                },
            },
        },
    },
    rtc_owner = {
        properties = {
            instance = jbox.native_object{
                property_tag = 238,
                default = {"Instance", {}}
            },
        }
    },
    rt_owner = {
        properties = {
            osc1_led = jbox.number{
                property_tag = 239,
                default = 0,
                ui_name = jbox.ui_text("OSC1 LED"),
                steps = 11,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            osc2_led = jbox.number{
                property_tag = 240,
                default = 0,
                ui_name = jbox.ui_text("OSC2 LED"),
                steps = 11,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            noise_led = jbox.number{
                property_tag = 241,
                default = 0,
                ui_name = jbox.ui_text("Noise LED"),
                steps = 11,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
        }
    }
}

midi_implementation_chart = {
    midi_cc_chart = {
        [4]  = "/custom_properties/pitch_range",
        [5]  = "/custom_properties/glide_rate",
        [7]  = "/custom_properties/osc1_mode",
        [8]  = "/custom_properties/osc1_freq_normal",
        [10]  = "/custom_properties/osc1_freq_synced",
        [12]  = "/custom_properties/osc1_octave",
        [13]  = "/custom_properties/osc1_wave",
        [14]  = "/custom_properties/osc1_volume",
        [15]  = "/custom_properties/osc1_output",
        [16]  = "/custom_properties/two_one_sync",
        [17]  = "/custom_properties/two_one_fm",
        [18]  = "/custom_properties/osc1_freq_fine",
        [19]  = "/custom_properties/osc1_freq_sync",
        [20]  = "/custom_properties/osc2_mode",
        [21]  = "/custom_properties/osc2_freq_normal",
        [22]  = "/custom_properties/osc2_freq_synced",
        [23]  = "/custom_properties/osc2_octave",
        [24]  = "/custom_properties/osc2_wave",
        [25]  = "/custom_properties/osc2_volume",
        [26]  = "/custom_properties/osc2_output",
        [27]  = "/custom_properties/osc2_freq_fine",
        [28]  = "/custom_properties/osc2_freq_sync",
        [29]  = "/custom_properties/noise_type",
        [30]  = "/custom_properties/noise_volume",
        [31]  = "/custom_properties/noise_output",
    }
}

remote_implementation_chart = {
    ["/custom_properties/pitch_range"] = { internal_name = "Pitch Wheel Range", short_ui_name = jbox.ui_text("Range"), shortest_ui_name = jbox.ui_text("PWR")},
    ["/custom_properties/glide_rate"] = { internal_name = "Glide Rate", short_ui_name = jbox.ui_text("Glide"), shortest_ui_name = jbox.ui_text("Glid")},
    ["/custom_properties/osc1_mode"] = { internal_name = "OSC1 Frequency Range", short_ui_name = jbox.ui_text("Range 1"), shortest_ui_name = jbox.ui_text("Rng1")},
    ["/custom_properties/osc1_freq_normal"] = { internal_name = "OSC 1 Frequency", short_ui_name = jbox.ui_text("OSC1 Fre"), shortest_ui_name = jbox.ui_text("Fre1")},
    ["/custom_properties/osc1_freq_synced"] = { internal_name = "OSC 1 Frequency Synced", short_ui_name = jbox.ui_text("OSC1 Frs"), shortest_ui_name = jbox.ui_text("Frs1")},
    ["/custom_properties/osc1_octave"] = { internal_name = "OSC 1 Octave", short_ui_name = jbox.ui_text("OSC1 Oct"), shortest_ui_name = jbox.ui_text("Oct1")},
    ["/custom_properties/osc1_wave"] = { internal_name = "OSC 1 Wave", short_ui_name = jbox.ui_text("OSC1 Wav"), shortest_ui_name = jbox.ui_text("Wav1")},
    ["/custom_properties/osc1_volume"] = { internal_name = "OSC 1 Volume", short_ui_name = jbox.ui_text("OSC1 Vol"), shortest_ui_name = jbox.ui_text("Vol1")},
    ["/custom_properties/osc1_output"] = { internal_name = "Oscillator 1 Output", short_ui_name = jbox.ui_text("1 Out"), shortest_ui_name = jbox.ui_text("1Out")},
    ["/custom_properties/two_one_sync"] = { internal_name = "OSC2-OSC1 Sync", short_ui_name = jbox.ui_text("Sync 2-1"), shortest_ui_name = jbox.ui_text("OSyn")},
    ["/custom_properties/two_one_fm"] = { internal_name = "OSC2-OSC1 FM", short_ui_name = jbox.ui_text("FM 2-1"), shortest_ui_name = jbox.ui_text("FM")},
    ["/custom_properties/osc1_freq_fine"] = { internal_name = "OSC1 Frequency Fine", short_ui_name = jbox.ui_text("OSC1 /10"), shortest_ui_name = jbox.ui_text("1/10")},
    ["/custom_properties/osc1_freq_sync"] = { internal_name = "OSC1 Frequency Synced", short_ui_name = jbox.ui_text("1 Synced"), shortest_ui_name = jbox.ui_text("1Syn")},
    ["/custom_properties/osc2_mode"] = { internal_name = "OSC2 Frequency Range", short_ui_name = jbox.ui_text("Range 2"), shortest_ui_name = jbox.ui_text("Rng2")},
    ["/custom_properties/osc2_freq_normal"] = { internal_name = "OSC 2 Frequency", short_ui_name = jbox.ui_text("OSC2 Fre"), shortest_ui_name = jbox.ui_text("Fre2")},
    ["/custom_properties/osc2_freq_synced"] = { internal_name = "OSC 2 Frequency Synced", short_ui_name = jbox.ui_text("OSC2 Frs"), shortest_ui_name = jbox.ui_text("Frs2")},
    ["/custom_properties/osc2_octave"] = { internal_name = "OSC 2 Octave", short_ui_name = jbox.ui_text("OSC2 Oct"), shortest_ui_name = jbox.ui_text("Oct2")},
    ["/custom_properties/osc2_wave"] = { internal_name = "OSC 2 Wave", short_ui_name = jbox.ui_text("OSC2 Wav"), shortest_ui_name = jbox.ui_text("Wav2")},
    ["/custom_properties/osc2_volume"] = { internal_name = "OSC 2 Volume", short_ui_name = jbox.ui_text("OSC2 Vol"), shortest_ui_name = jbox.ui_text("Vol2")},
    ["/custom_properties/osc2_output"] = { internal_name = "Oscillator 2 Output", short_ui_name = jbox.ui_text("2 Out"), shortest_ui_name = jbox.ui_text("2Out")},
    ["/custom_properties/osc2_freq_fine"] = { internal_name = "OSC2 Frequency Fine", short_ui_name = jbox.ui_text("OSC2 /10"), shortest_ui_name = jbox.ui_text("2/10")},
    ["/custom_properties/osc2_freq_sync"] = { internal_name = "OSC2 Frequency Synced", short_ui_name = jbox.ui_text("2 Synced"), shortest_ui_name = jbox.ui_text("2Syn")},
    ["/custom_properties/noise_type"] = { internal_name = "Noise Type", short_ui_name = jbox.ui_text("Noise"), shortest_ui_name = jbox.ui_text("NTyp")},
    ["/custom_properties/noise_volume"] = { internal_name = "Noise Volume", short_ui_name = jbox.ui_text("N Vol"), shortest_ui_name = jbox.ui_text("NVol")},
    ["/custom_properties/noise_output"] = { internal_name = "Noise Output", short_ui_name = jbox.ui_text("N Out"), shortest_ui_name = jbox.ui_text("NOut")},
}

ui_groups = {
    {
        ui_name = jbox.ui_text("Oscillator 1"),
        properties = {
            "/custom_properties/osc1_led",
            "/custom_properties/osc1_mode",
            "/custom_properties/osc1_freq_normal",
            "/custom_properties/osc1_freq_synced",
            "/custom_properties/osc1_octave",
            "/custom_properties/osc1_wave",
            "/custom_properties/osc1_volume",
            "/custom_properties/osc1_output",
            "/custom_properties/two_one_sync",
            "/custom_properties/two_one_fm",
            "/custom_properties/osc1_freq_fine",
            "/custom_properties/osc1_freq_sync",
        }
    },
    {
        ui_name = jbox.ui_text("Oscillator 2"),
        properties = {
            "/custom_properties/osc2_led",
            "/custom_properties/osc2_mode",
            "/custom_properties/osc2_freq_normal",
            "/custom_properties/osc2_freq_synced",
            "/custom_properties/osc2_octave",
            "/custom_properties/osc2_wave",
            "/custom_properties/osc2_volume",
            "/custom_properties/osc2_output",
            "/custom_properties/osc2_freq_fine",
            "/custom_properties/osc2_freq_sync",
        }
    },
    {
        ui_name = jbox.ui_text("Noise"),
        properties = {
            "/custom_properties/noise_led",
            "/custom_properties/noise_type",
            "/custom_properties/noise_volume",
            "/custom_properties/noise_output",
        }
    },
}

audio_inputs = {
    audio_in_fm = jbox.audio_input{
        ui_name = jbox.ui_text("Audio Input FM")
    },
}

audio_outputs = {
    audio_out_1 = jbox.audio_output{
        ui_name = jbox.ui_text("Audio Output 1")
    },
    audio_out_2 = jbox.audio_output{
        ui_name = jbox.ui_text("Audio Output 2")
    },
    audio_out_3 = jbox.audio_output{
        ui_name = jbox.ui_text("Audio Output 3")
    },
    audio_out_4 = jbox.audio_output{
        ui_name = jbox.ui_text("Audio Output 4")
    },
    audio_out_5 = jbox.audio_output{
        ui_name = jbox.ui_text("Audio Output 5")
    },
    audio_out_6 = jbox.audio_output{
        ui_name = jbox.ui_text("Audio Output 6")
    },
    audio_out_7 = jbox.audio_output{
        ui_name = jbox.ui_text("Audio Output 7")
    },
    audio_out_8 = jbox.audio_output{
        ui_name = jbox.ui_text("Audio Output 8")
    },
    audio_out_mono = jbox.audio_output{
        ui_name = jbox.ui_text("Audio Output Mono")
    },
}

cv_inputs = {
    cv_in_pitch_bend = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Pitch Bend")
    },
    cv_in_pitch_osc1 = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input OSC 1 Pitch")
    },
    cv_in_pitch_osc2 = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input OSC 2 Pitch")
    },
    cv_in_wave_1 = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input OSC 1 Wave")
    },
    cv_in_wave_2 = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input OSC 2 Wave")
    },
    cv_in_gate = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Gate")
    },
    cv_in_note = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Note")
    },
}

cv_outputs = {
    cv_out_gate_thru = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output Gate Thru")
    },
    cv_out_note_thru = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output Note Thru")
    },
    cv_out_1 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output 1")
    },
    cv_out_2 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output 2")
    },
    cv_out_3 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output 3")
    },
    cv_out_4 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output 4")
    },
    cv_out_5 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output 5")
    },
    cv_out_6 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output 6")
    },
    cv_out_7 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output 7")
    },
    cv_out_8 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output 8")
    },
    cv_out_mono = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output Mono")
    },
}

jbox.add_stereo_audio_routing_pair{
    left = "/audio_outputs/audio_out_1",
    right = "/audio_outputs/audio_out_2",
}

jbox.add_stereo_audio_routing_pair{
    left = "/audio_outputs/audio_out_3",
    right = "/audio_outputs/audio_out_4",
}

jbox.add_stereo_audio_routing_pair{
    left = "/audio_outputs/audio_out_5",
    right = "/audio_outputs/audio_out_6",
}

jbox.add_stereo_audio_routing_pair{
    left = "/audio_outputs/audio_out_7",
    right = "/audio_outputs/audio_out_8",
}

jbox.add_mono_instrument_routing_hint{
    mono_output = "/audio_outputs/audio_out_mono",
}

jbox.add_stereo_audio_routing_target{
    signal_type = "normal",
    left = "/audio_outputs/audio_out_1",
    right = "/audio_outputs/audio_out_2",
    auto_route_enable = true,
}

jbox.add_stereo_audio_routing_target{
    signal_type = "normal",
    left = "/audio_outputs/audio_out_3",
    right = "/audio_outputs/audio_out_4",
    auto_route_enable = true,
}

jbox.add_stereo_audio_routing_target{
    signal_type = "normal",
    left = "/audio_outputs/audio_out_5",
    right = "/audio_outputs/audio_out_6",
    auto_route_enable = true,
}

jbox.add_stereo_audio_routing_target{
    signal_type = "normal",
    left = "/audio_outputs/audio_out_7",
    right = "/audio_outputs/audio_out_8",
    auto_route_enable = true,
}

jbox.add_cv_routing_target{
    signal_type = "gate",
    path = "/cv_inputs/cv_in_gate",
    auto_route_enable = true
}
jbox.add_cv_routing_target{
    signal_type = "pitch",
    path = "/cv_inputs/cv_in_note",
    auto_route_enable = true
}
jbox.add_cv_routing_target{
    signal_type = "gate",
    path = "/cv_outputs/cv_out_gate_thru",
    auto_route_enable = true
}
jbox.add_cv_routing_target{
    signal_type = "pitch",
    path = "/cv_outputs/cv_out_note_thru",
    auto_route_enable = true
}

