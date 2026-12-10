// VO-1 Oscillator Outputs
// Copyright 2013 Blamsoft, Inc.
class outputs_t {
public:
    // custom_properties
    int osc1_led;
    int osc2_led;
    int noise_led;
    // cv out values
    double cv_out_gate_thru;
    double cv_out_note_thru;
    double cv_out_1;
    double cv_out_2;
    double cv_out_3;
    double cv_out_4;
    double cv_out_5;
    double cv_out_6;
    double cv_out_7;
    double cv_out_8;
    double cv_out_mono;
    // constructor
    outputs_t(void) :
        osc1_led(0),
        osc2_led(0),
        noise_led(0),
        cv_out_gate_thru(0.0),
        cv_out_note_thru(0.0),
        cv_out_1(0.0),
        cv_out_2(0.0),
        cv_out_3(0.0),
        cv_out_4(0.0),
        cv_out_5(0.0),
        cv_out_6(0.0),
        cv_out_7(0.0),
        cv_out_8(0.0),
        cv_out_mono(0.0)
    {}
    // copy
    void copy(outputs_t *newData) {
        osc1_led = newData->osc1_led;
        osc2_led = newData->osc2_led;
        noise_led = newData->noise_led;
        cv_out_gate_thru = newData->cv_out_gate_thru;
        cv_out_note_thru = newData->cv_out_note_thru;
        cv_out_1 = newData->cv_out_1;
        cv_out_2 = newData->cv_out_2;
        cv_out_3 = newData->cv_out_3;
        cv_out_4 = newData->cv_out_4;
        cv_out_5 = newData->cv_out_5;
        cv_out_6 = newData->cv_out_6;
        cv_out_7 = newData->cv_out_7;
        cv_out_8 = newData->cv_out_8;
        cv_out_mono = newData->cv_out_mono;
    }
};


