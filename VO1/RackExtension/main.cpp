// VO-1 Oscillator Main
// Copyright 2013 Blamsoft, Inc.
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "Jukebox.h"
#include "debug.h"
#include "properties.h"
#include "outputs.h"
#include "dsp.h"

enum tagIndex {
    // custom_properties
    instance,
    pitch_range,
    pitch_bend,
    glide_rate,
    osc1_led,
    osc1_mode,
    osc1_freq_normal,
    osc1_freq_synced,
    osc1_octave,
    osc1_wave,
    osc1_volume,
    osc1_output,
    two_one_sync,
    two_one_fm,
    osc1_freq_fine,
    osc1_freq_sync,
    osc2_led,
    osc2_mode,
    osc2_freq_normal,
    osc2_freq_synced,
    osc2_octave,
    osc2_wave,
    osc2_volume,
    osc2_output,
    osc2_freq_fine,
    osc2_freq_sync,
    noise_led,
    noise_type,
    noise_volume,
    noise_output,
    audio_in_fm_trim,
    polarity,
    osc_stretch,
    drift_amount,
    audio_out_1_tuning,
    audio_out_2_tuning,
    audio_out_3_tuning,
    audio_out_4_tuning,
    audio_out_5_tuning,
    audio_out_6_tuning,
    audio_out_7_tuning,
    audio_out_8_tuning,
    sizeofTags,
};

static void CreateTagTable(int *tags) {
    // Custom Properties
    TJBox_ObjectRef customPropertiesRef = JBox_GetMotherboardObjectRef("/custom_properties");
    // Instance
    TJBox_PropertyRef propertyRef = JBox_MakePropertyRef(customPropertiesRef, "instance");
    TJBox_Tag propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[instance] = (int)propertyTag;
    // Pitch Wheel Range
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "pitch_range");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[pitch_range] = (int)propertyTag;
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "pitch_bend");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[pitch_bend] = (int)propertyTag;
    // Glide Rate
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "glide_rate");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[glide_rate] = (int)propertyTag;
    // OSC1 LED
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc1_led");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc1_led] = (int)propertyTag;
    // OSC1 Frequency Range
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc1_mode");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc1_mode] = (int)propertyTag;
    // OSC 1 Frequency
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc1_freq_normal");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc1_freq_normal] = (int)propertyTag;
    // OSC 1 Frequency Synced
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc1_freq_synced");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc1_freq_synced] = (int)propertyTag;
    // OSC 1 Octave
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc1_octave");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc1_octave] = (int)propertyTag;
    // OSC 1 Wave
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc1_wave");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc1_wave] = (int)propertyTag;
    // OSC 1 Volume
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc1_volume");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc1_volume] = (int)propertyTag;
    // Oscillator 1 Output
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc1_output");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc1_output] = (int)propertyTag;
    // OSC2-OSC1 Sync
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "two_one_sync");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[two_one_sync] = (int)propertyTag;
    // OSC2-OSC1 FM
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "two_one_fm");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[two_one_fm] = (int)propertyTag;
    // OSC1 Frequency Fine
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc1_freq_fine");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc1_freq_fine] = (int)propertyTag;
    // OSC1 Frequency Synced
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc1_freq_sync");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc1_freq_sync] = (int)propertyTag;
    // OSC2 LED
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc2_led");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc2_led] = (int)propertyTag;
    // OSC2 Frequency Range
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc2_mode");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc2_mode] = (int)propertyTag;
    // OSC 2 Frequency
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc2_freq_normal");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc2_freq_normal] = (int)propertyTag;
    // OSC 2 Frequency Synced
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc2_freq_synced");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc2_freq_synced] = (int)propertyTag;
    // OSC 2 Octave
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc2_octave");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc2_octave] = (int)propertyTag;
    // OSC 2 Wave
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc2_wave");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc2_wave] = (int)propertyTag;
    // OSC 2 Volume
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc2_volume");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc2_volume] = (int)propertyTag;
    // Oscillator 2 Output
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc2_output");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc2_output] = (int)propertyTag;
    // OSC2 Frequency Fine
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc2_freq_fine");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc2_freq_fine] = (int)propertyTag;
    // OSC2 Frequency Synced
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc2_freq_sync");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc2_freq_sync] = (int)propertyTag;
    // Noise LED
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "noise_led");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[noise_led] = (int)propertyTag;
    // Noise Type
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "noise_type");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[noise_type] = (int)propertyTag;
    // Noise Volume
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "noise_volume");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[noise_volume] = (int)propertyTag;
    // Noise Output
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "noise_output");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[noise_output] = (int)propertyTag;
    // FM Trim
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "audio_in_fm_trim");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[audio_in_fm_trim] = (int)propertyTag;
    // CV Output Polarity
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "polarity");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[polarity] = (int)propertyTag;
    // OSC Stretch
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "osc_stretch");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[osc_stretch] = (int)propertyTag;
    // Drift Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "drift_amount");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[drift_amount] = (int)propertyTag;
    // Audio Out 1 Tuning
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "audio_out_1_tuning");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[audio_out_1_tuning] = (int)propertyTag;
    // Audio Out 2 Tuning
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "audio_out_2_tuning");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[audio_out_2_tuning] = (int)propertyTag;
    // Audio Out 3 Tuning
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "audio_out_3_tuning");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[audio_out_3_tuning] = (int)propertyTag;
    // Audio Out 4 Tuning
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "audio_out_4_tuning");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[audio_out_4_tuning] = (int)propertyTag;
    // Audio Out 5 Tuning
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "audio_out_5_tuning");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[audio_out_5_tuning] = (int)propertyTag;
    // Audio Out 6 Tuning
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "audio_out_6_tuning");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[audio_out_6_tuning] = (int)propertyTag;
    // Audio Out 7 Tuning
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "audio_out_7_tuning");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[audio_out_7_tuning] = (int)propertyTag;
    // Audio Out 8 Tuning
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "audio_out_8_tuning");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[audio_out_8_tuning] = (int)propertyTag;
}

typedef struct buffers {
    // buffers
    TJBox_AudioSample *audio_in_fm_samples;
    TJBox_AudioSample *audio_in_fm_samples_prev;
    TJBox_AudioSample *audio_out_1_samples;
    TJBox_AudioSample *audio_out_1_samples_prev;
    TJBox_AudioSample *audio_out_2_samples;
    TJBox_AudioSample *audio_out_2_samples_prev;
    TJBox_AudioSample *audio_out_3_samples;
    TJBox_AudioSample *audio_out_3_samples_prev;
    TJBox_AudioSample *audio_out_4_samples;
    TJBox_AudioSample *audio_out_4_samples_prev;
    TJBox_AudioSample *audio_out_5_samples;
    TJBox_AudioSample *audio_out_5_samples_prev;
    TJBox_AudioSample *audio_out_6_samples;
    TJBox_AudioSample *audio_out_6_samples_prev;
    TJBox_AudioSample *audio_out_7_samples;
    TJBox_AudioSample *audio_out_7_samples_prev;
    TJBox_AudioSample *audio_out_8_samples;
    TJBox_AudioSample *audio_out_8_samples_prev;
    TJBox_AudioSample *audio_out_mono_samples;
    TJBox_AudioSample *audio_out_mono_samples_prev;
    TJBox_Value audio_in_fm_buffer;
    TJBox_Value audio_out_1_buffer;
    TJBox_Value audio_out_2_buffer;
    TJBox_Value audio_out_3_buffer;
    TJBox_Value audio_out_4_buffer;
    TJBox_Value audio_out_5_buffer;
    TJBox_Value audio_out_6_buffer;
    TJBox_Value audio_out_7_buffer;
    TJBox_Value audio_out_8_buffer;
    TJBox_Value audio_out_mono_buffer;
    int audio_in_fm_sample_count;
    int audio_out_1_sample_count;
    int audio_out_2_sample_count;
    int audio_out_3_sample_count;
    int audio_out_4_sample_count;
    int audio_out_5_sample_count;
    int audio_out_6_sample_count;
    int audio_out_7_sample_count;
    int audio_out_8_sample_count;
    int audio_out_mono_sample_count;
} buffers_t;

typedef struct instance {
    int tags[sizeofTags];
    data_t *data_cur;
    data_t *data_prev;
    outputs_t *outputs_cur;
    outputs_t *outputs_prev;
    buffers_t *buffers;
    dsp_t *dsp_cur;
    dsp_t *dsp_prev;
    bool crossfade;
    double crossfade_counter;
    double crossfade_increment;
} instance_t;

void *JBox_Export_CreateNativeObject(const char iOperation[], const TJBox_Value iParams[], TJBox_UInt32 iParamCount) {
    if (iParams) {} // unused
    SetupDebug();
    WriteDebug("CreateNativeObject: %s\n", iOperation);
    instance_t *myInstance = NULL;
    if (*iOperation == 'I' && iParamCount == 0) {
        // instance
        myInstance = new instance_t;
        CreateTagTable(myInstance->tags);
        myInstance->data_cur = new data_t();
        myInstance->data_prev = new data_t();
        myInstance->outputs_cur = new outputs_t();
        myInstance->outputs_prev = new outputs_t();
        myInstance->buffers = new buffers_t;
        #if BLAM_MALLOC
        int alignment = JBox_GetMemoryAlignment();
        #endif
        myInstance->buffers->audio_in_fm_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_fm_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_in_fm_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_fm_samples_prev, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_1_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_1_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_1_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_1_samples_prev, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_2_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_2_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_2_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_2_samples_prev, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_3_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_3_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_3_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_3_samples_prev, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_4_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_4_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_4_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_4_samples_prev, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_5_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_5_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_5_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_5_samples_prev, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_6_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_6_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_6_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_6_samples_prev, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_7_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_7_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_7_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_7_samples_prev, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_8_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_8_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_8_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_8_samples_prev, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_mono_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_mono_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_mono_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_mono_samples_prev, 0, BATCH_SIZE);
        myInstance->dsp_cur = new dsp_t(myInstance->data_cur, myInstance->outputs_cur);
        myInstance->dsp_prev = new dsp_t(myInstance->data_prev, myInstance->outputs_cur);
        myInstance->crossfade = false;
        WriteDebug("Created instance! myInstance @ %x\n", myInstance);
    }
    else {
        WriteDebug("CreateNativeObject: iOperation = %s, iParamCount = %d\n", iOperation, iParamCount);
    }
    return myInstance;
}

const char *const bool_names[] = {
    "False",
    "True",
};

const char* const osc1_mode_names[] = {
    "Hi",
    "Lo",
};

const char* const osc1_freq_synced_names[] = {
    "16/4",
    "12/4",
    "8/4",
    "7/4",
    "3/2",
    "5/4",
    "4/4",
    "3/4",
    "1/2",
    "3/8",
    "1/4",
    "3/16",
    "1/8T",
    "1/8",
    "1/16T",
    "1/16",
    "1/32T",
    "1/32",
    "1/64T",
    "1/64",
    "1/128",
};

const char* const osc1_octave_names[] = {
    "32'",
    "16'",
    "8'",
    "4'",
    "2'",
    "1'",
};

const char* const osc1_output_names[] = {
    "Off",
    "On",
};

const char* const two_one_sync_names[] = {
    "Off",
    "On",
};

const char* const two_one_fm_names[] = {
    "Off",
    "On",
};

const char* const osc2_mode_names[] = {
    "Hi",
    "Lo",
};

const char* const osc2_freq_synced_names[] = {
    "16/4",
    "12/4",
    "8/4",
    "7/4",
    "3/2",
    "5/4",
    "4/4",
    "3/4",
    "1/2",
    "3/8",
    "1/4",
    "3/16",
    "1/8T",
    "1/8",
    "1/16T",
    "1/16",
    "1/32T",
    "1/32",
    "1/64T",
    "1/64",
    "1/128",
};

const char* const osc2_octave_names[] = {
    "32'",
    "16'",
    "8'",
    "4'",
    "2'",
    "1'",
};

const char* const osc2_output_names[] = {
    "Off",
    "On",
};

const char* const noise_type_names[] = {
    "Classic",
    "White",
};

const char* const noise_output_names[] = {
    "Off",
    "On",
};

const char* const polarity_names[] = {
    "Unipolar",
    "Bipolar",
};

void JBox_Export_RenderRealtime(void *iInstanceData, const TJBox_PropertyDiff iPropertyDiffs[], TJBox_UInt32 iDiffCount) {
    // receive the instance struct
    instance_t *myInstance = (instance_t*)iInstanceData;
    if (!myInstance) {
        WriteDebug("myInstance @ NULL\n");
        return;
    }
    data_t *curData = myInstance->data_cur;
    data_t *prevData = myInstance->data_prev;
    outputs_t *curOutputs = myInstance->outputs_cur;
    outputs_t *prevOutputs = myInstance->outputs_prev;
    buffers_t *myBuffers = myInstance->buffers;
    dsp_t *curDSP = myInstance->dsp_cur;
    dsp_t *prevDSP = myInstance->dsp_prev;
    // process incoming property changes
    if (iDiffCount > 0) {
        for (int i = 0; i < (int)iDiffCount; i++) {
            // update note states
            if (iPropertyDiffs[i].fPropertyRef.fObject == JBox_GetMotherboardObjectRef("/note_states")) {
                TJBox_Value value = iPropertyDiffs[i].fCurrentValue;
                int velocity = (int)JBox_GetNumber(value);
                curDSP->note(iPropertyDiffs[i].fAtFrameIndex, (int)iPropertyDiffs[i].fPropertyTag, velocity);
                WriteDebug("Note %d, Velocity %d\n", (int)iPropertyDiffs[i].fPropertyTag, velocity);
                continue;
            }
            // update curData
            if (myInstance->tags[instance] == (int)iPropertyDiffs[i].fPropertyTag) {
                WriteDebug("Instance! myInstance @ %x\n", myInstance);
            }
            else if (kJBox_EnvironmentMasterTune == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value master_tune = iPropertyDiffs[i].fCurrentValue;
                curData->master_tune = (int)JBox_GetNumber(master_tune);
                curData->master_tune_value = 440*(double)pow(2, curData->master_tune/1200.0);
                WriteDebug("Master Tune Value: %f\n", curData->master_tune_value);
            }
            else if (kJBox_EnvironmentSystemSampleRate == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value system_sample_rate = iPropertyDiffs[i].fCurrentValue;
                curData->system_sample_rate = (int)JBox_GetNumber(system_sample_rate);
                WriteDebug("System Sample Rate: %d\n", curData->system_sample_rate);
            }
            else if (kJBox_EnvironmentInstanceID == (int)iPropertyDiffs[i].fPropertyTag) {
                WriteDebug("Instance ID!\n");
            }
            else if (kJBox_TransportPlayPos == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value value = iPropertyDiffs[i].fCurrentValue;
                double play_pos = (double)JBox_GetNumber(value);
                curDSP->transport(play_pos);
            }
            else if (kJBox_TransportTempo == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value tempo = iPropertyDiffs[i].fCurrentValue;
                curData->tempo = (double)JBox_GetNumber(tempo);
                WriteDebug("Tempo: %f\n", curData->tempo);
            }
            else if (kJBox_TransportRequestResetAudio == (int)iPropertyDiffs[i].fPropertyTag) {
                curDSP->reset();
            }
            else if (myInstance->tags[pitch_range] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value pitch_range = iPropertyDiffs[i].fCurrentValue;
                curData->pitch_range = (int)JBox_GetNumber(pitch_range);
                WriteDebug("Pitch Wheel Range: %d\n", curData->pitch_range);
            }
            else if (myInstance->tags[pitch_bend] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value pitch_bend = iPropertyDiffs[i].fCurrentValue;
                curData->pitch_bend = (double)JBox_GetNumber(pitch_bend);
                WriteDebug("Pitch_bend: %f\n", curData->pitch_bend);
            }
            else if (myInstance->tags[glide_rate] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value glide_rate = iPropertyDiffs[i].fCurrentValue;
                curData->glide_rate = (double)JBox_GetNumber(glide_rate);
                WriteDebug("Glide Rate: %f\n", curData->glide_rate);
            }
            else if (myInstance->tags[osc1_led] == (int)iPropertyDiffs[i].fPropertyTag) {
                // ignore
            }
            else if (myInstance->tags[osc1_mode] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value osc1_mode = iPropertyDiffs[i].fCurrentValue;
                curData->osc1_mode = (int)JBox_GetNumber(osc1_mode);
                WriteDebug("OSC1 Frequency Range: %s\n", osc1_mode_names[curData->osc1_mode]);
            }
            else if (myInstance->tags[osc1_freq_normal] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value osc1_freq_normal = iPropertyDiffs[i].fCurrentValue;
                curData->osc1_freq_normal = (double)JBox_GetNumber(osc1_freq_normal);
                WriteDebug("OSC 1 Frequency: %f\n", curData->osc1_freq_normal);
            }
            else if (myInstance->tags[osc1_freq_synced] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value osc1_freq_synced = iPropertyDiffs[i].fCurrentValue;
                curData->osc1_freq_synced = (int)JBox_GetNumber(osc1_freq_synced);
                WriteDebug("OSC 1 Frequency Synced: %s\n", osc1_freq_synced_names[curData->osc1_freq_synced]);
            }
            else if (myInstance->tags[osc1_octave] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value osc1_octave = iPropertyDiffs[i].fCurrentValue;
                curData->osc1_octave = (int)JBox_GetNumber(osc1_octave);
                WriteDebug("OSC 1 Octave: %s\n", osc1_octave_names[curData->osc1_octave]);
            }
            else if (myInstance->tags[osc1_wave] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value osc1_wave = iPropertyDiffs[i].fCurrentValue;
                curData->osc1_wave = (double)JBox_GetNumber(osc1_wave);
                WriteDebug("OSC 1 Wave: %f\n", curData->osc1_wave);
            }
            else if (myInstance->tags[osc1_volume] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value osc1_volume = iPropertyDiffs[i].fCurrentValue;
                curData->osc1_volume = (double)JBox_GetNumber(osc1_volume);
                WriteDebug("OSC 1 Volume: %f\n", curData->osc1_volume);
            }
            else if (myInstance->tags[osc1_output] == (int)iPropertyDiffs[i].fPropertyTag) {
                if (!myInstance->crossfade) {
                    // Swap Data
                    data_t *swapData = prevData;
                    prevData = curData;
                    curData = swapData;
                    // Swap DSP
                    dsp_t *swapDSP = prevDSP;
                    prevDSP = curDSP;
                    curDSP = swapDSP;
                    // Initialize
                    curData->copy(prevData);
                    curDSP->init(prevDSP);
                    // Start cross fade
                    myInstance->crossfade = true;
                    myInstance->crossfade_counter = 0.0;
                    myInstance->crossfade_increment = (double)100;
                }
                TJBox_Value osc1_output = iPropertyDiffs[i].fCurrentValue;
                curData->osc1_output = (int)JBox_GetNumber(osc1_output);
                WriteDebug("Oscillator 1 Output: %s\n", osc1_output_names[curData->osc1_output]);
            }
            else if (myInstance->tags[two_one_sync] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value two_one_sync = iPropertyDiffs[i].fCurrentValue;
                curData->two_one_sync = (int)JBox_GetNumber(two_one_sync);
                WriteDebug("OSC2-OSC1 Sync: %s\n", two_one_sync_names[curData->two_one_sync]);
            }
            else if (myInstance->tags[two_one_fm] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value two_one_fm = iPropertyDiffs[i].fCurrentValue;
                curData->two_one_fm = (int)JBox_GetNumber(two_one_fm);
                WriteDebug("OSC2-OSC1 FM: %s\n", two_one_fm_names[curData->two_one_fm]);
            }
            else if (myInstance->tags[osc1_freq_fine] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value osc1_freq_fine = iPropertyDiffs[i].fCurrentValue;
                curData->osc1_freq_fine = JBox_GetBoolean(osc1_freq_fine) != 0;
                WriteDebug("OSC1 Frequency Fine: %s\n", bool_names[curData->osc1_freq_fine]);
            }
            else if (myInstance->tags[osc1_freq_sync] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value osc1_freq_sync = iPropertyDiffs[i].fCurrentValue;
                curData->osc1_freq_sync = JBox_GetBoolean(osc1_freq_sync) != 0;
                WriteDebug("OSC1 Frequency Synced: %s\n", bool_names[curData->osc1_freq_sync]);
            }
            else if (myInstance->tags[osc2_led] == (int)iPropertyDiffs[i].fPropertyTag) {
                // ignore
            }
            else if (myInstance->tags[osc2_mode] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value osc2_mode = iPropertyDiffs[i].fCurrentValue;
                curData->osc2_mode = (int)JBox_GetNumber(osc2_mode);
                WriteDebug("OSC2 Frequency Range: %s\n", osc2_mode_names[curData->osc2_mode]);
            }
            else if (myInstance->tags[osc2_freq_normal] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value osc2_freq_normal = iPropertyDiffs[i].fCurrentValue;
                curData->osc2_freq_normal = (double)JBox_GetNumber(osc2_freq_normal);
                WriteDebug("OSC 2 Frequency: %f\n", curData->osc2_freq_normal);
            }
            else if (myInstance->tags[osc2_freq_synced] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value osc2_freq_synced = iPropertyDiffs[i].fCurrentValue;
                curData->osc2_freq_synced = (int)JBox_GetNumber(osc2_freq_synced);
                WriteDebug("OSC 2 Frequency Synced: %s\n", osc2_freq_synced_names[curData->osc2_freq_synced]);
            }
            else if (myInstance->tags[osc2_octave] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value osc2_octave = iPropertyDiffs[i].fCurrentValue;
                curData->osc2_octave = (int)JBox_GetNumber(osc2_octave);
                WriteDebug("OSC 2 Octave: %s\n", osc2_octave_names[curData->osc2_octave]);
            }
            else if (myInstance->tags[osc2_wave] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value osc2_wave = iPropertyDiffs[i].fCurrentValue;
                curData->osc2_wave = (double)JBox_GetNumber(osc2_wave);
                WriteDebug("OSC 2 Wave: %f\n", curData->osc2_wave);
            }
            else if (myInstance->tags[osc2_volume] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value osc2_volume = iPropertyDiffs[i].fCurrentValue;
                curData->osc2_volume = (double)JBox_GetNumber(osc2_volume);
                WriteDebug("OSC 2 Volume: %f\n", curData->osc2_volume);
            }
            else if (myInstance->tags[osc2_output] == (int)iPropertyDiffs[i].fPropertyTag) {
                if (!myInstance->crossfade) {
                    // Swap Data
                    data_t *swapData = prevData;
                    prevData = curData;
                    curData = swapData;
                    // Swap DSP
                    dsp_t *swapDSP = prevDSP;
                    prevDSP = curDSP;
                    curDSP = swapDSP;
                    // Initialize
                    curData->copy(prevData);
                    curDSP->init(prevDSP);
                    // Start cross fade
                    myInstance->crossfade = true;
                    myInstance->crossfade_counter = 0.0;
                    myInstance->crossfade_increment = (double)100;
                }
                TJBox_Value osc2_output = iPropertyDiffs[i].fCurrentValue;
                curData->osc2_output = (int)JBox_GetNumber(osc2_output);
                WriteDebug("Oscillator 2 Output: %s\n", osc2_output_names[curData->osc2_output]);
            }
            else if (myInstance->tags[osc2_freq_fine] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value osc2_freq_fine = iPropertyDiffs[i].fCurrentValue;
                curData->osc2_freq_fine = JBox_GetBoolean(osc2_freq_fine) != 0;
                WriteDebug("OSC2 Frequency Fine: %s\n", bool_names[curData->osc2_freq_fine]);
            }
            else if (myInstance->tags[osc2_freq_sync] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value osc2_freq_sync = iPropertyDiffs[i].fCurrentValue;
                curData->osc2_freq_sync = JBox_GetBoolean(osc2_freq_sync) != 0;
                WriteDebug("OSC2 Frequency Synced: %s\n", bool_names[curData->osc2_freq_sync]);
            }
            else if (myInstance->tags[noise_led] == (int)iPropertyDiffs[i].fPropertyTag) {
                // ignore
            }
            else if (myInstance->tags[noise_type] == (int)iPropertyDiffs[i].fPropertyTag) {
                if (!myInstance->crossfade) {
                    // Swap Data
                    data_t *swapData = prevData;
                    prevData = curData;
                    curData = swapData;
                    // Swap DSP
                    dsp_t *swapDSP = prevDSP;
                    prevDSP = curDSP;
                    curDSP = swapDSP;
                    // Initialize
                    curData->copy(prevData);
                    curDSP->init(prevDSP);
                    // Start cross fade
                    myInstance->crossfade = true;
                    myInstance->crossfade_counter = 0.0;
                    myInstance->crossfade_increment = (double)100;
                }
                TJBox_Value noise_type = iPropertyDiffs[i].fCurrentValue;
                curData->noise_type = (int)JBox_GetNumber(noise_type);
                WriteDebug("Noise Type: %s\n", noise_type_names[curData->noise_type]);
            }
            else if (myInstance->tags[noise_volume] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value noise_volume = iPropertyDiffs[i].fCurrentValue;
                curData->noise_volume = (double)JBox_GetNumber(noise_volume);
                WriteDebug("Noise Volume: %f\n", curData->noise_volume);
            }
            else if (myInstance->tags[noise_output] == (int)iPropertyDiffs[i].fPropertyTag) {
                if (!myInstance->crossfade) {
                    // Swap Data
                    data_t *swapData = prevData;
                    prevData = curData;
                    curData = swapData;
                    // Swap DSP
                    dsp_t *swapDSP = prevDSP;
                    prevDSP = curDSP;
                    curDSP = swapDSP;
                    // Initialize
                    curData->copy(prevData);
                    curDSP->init(prevDSP);
                    // Start cross fade
                    myInstance->crossfade = true;
                    myInstance->crossfade_counter = 0.0;
                    myInstance->crossfade_increment = (double)100;
                }
                TJBox_Value noise_output = iPropertyDiffs[i].fCurrentValue;
                curData->noise_output = (int)JBox_GetNumber(noise_output);
                WriteDebug("Noise Output: %s\n", noise_output_names[curData->noise_output]);
            }
            else if (myInstance->tags[audio_in_fm_trim] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value audio_in_fm_trim = iPropertyDiffs[i].fCurrentValue;
                curData->audio_in_fm_trim = (double)JBox_GetNumber(audio_in_fm_trim);
                WriteDebug("FM Trim: %f\n", curData->audio_in_fm_trim);
            }
            else if (myInstance->tags[polarity] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value polarity = iPropertyDiffs[i].fCurrentValue;
                curData->polarity = (int)JBox_GetNumber(polarity);
                WriteDebug("CV Output Polarity: %s\n", polarity_names[curData->polarity]);
            }
            else if (myInstance->tags[osc_stretch] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value osc_stretch = iPropertyDiffs[i].fCurrentValue;
                curData->osc_stretch = (double)JBox_GetNumber(osc_stretch);
                WriteDebug("OSC Stretch: %f\n", curData->osc_stretch);
            }
            else if (myInstance->tags[drift_amount] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value drift_amount = iPropertyDiffs[i].fCurrentValue;
                curData->drift_amount = (double)JBox_GetNumber(drift_amount);
                WriteDebug("Drift Amount: %f\n", curData->drift_amount);
            }
            else if (myInstance->tags[audio_out_1_tuning] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value audio_out_1_tuning = iPropertyDiffs[i].fCurrentValue;
                curData->audio_out_1_tuning = (double)JBox_GetNumber(audio_out_1_tuning);
                WriteDebug("Audio Out 1 Tuning: %f\n", curData->audio_out_1_tuning);
            }
            else if (myInstance->tags[audio_out_2_tuning] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value audio_out_2_tuning = iPropertyDiffs[i].fCurrentValue;
                curData->audio_out_2_tuning = (double)JBox_GetNumber(audio_out_2_tuning);
                WriteDebug("Audio Out 2 Tuning: %f\n", curData->audio_out_2_tuning);
            }
            else if (myInstance->tags[audio_out_3_tuning] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value audio_out_3_tuning = iPropertyDiffs[i].fCurrentValue;
                curData->audio_out_3_tuning = (double)JBox_GetNumber(audio_out_3_tuning);
                WriteDebug("Audio Out 3 Tuning: %f\n", curData->audio_out_3_tuning);
            }
            else if (myInstance->tags[audio_out_4_tuning] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value audio_out_4_tuning = iPropertyDiffs[i].fCurrentValue;
                curData->audio_out_4_tuning = (double)JBox_GetNumber(audio_out_4_tuning);
                WriteDebug("Audio Out 4 Tuning: %f\n", curData->audio_out_4_tuning);
            }
            else if (myInstance->tags[audio_out_5_tuning] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value audio_out_5_tuning = iPropertyDiffs[i].fCurrentValue;
                curData->audio_out_5_tuning = (double)JBox_GetNumber(audio_out_5_tuning);
                WriteDebug("Audio Out 5 Tuning: %f\n", curData->audio_out_5_tuning);
            }
            else if (myInstance->tags[audio_out_6_tuning] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value audio_out_6_tuning = iPropertyDiffs[i].fCurrentValue;
                curData->audio_out_6_tuning = (double)JBox_GetNumber(audio_out_6_tuning);
                WriteDebug("Audio Out 6 Tuning: %f\n", curData->audio_out_6_tuning);
            }
            else if (myInstance->tags[audio_out_7_tuning] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value audio_out_7_tuning = iPropertyDiffs[i].fCurrentValue;
                curData->audio_out_7_tuning = (double)JBox_GetNumber(audio_out_7_tuning);
                WriteDebug("Audio Out 7 Tuning: %f\n", curData->audio_out_7_tuning);
            }
            else if (myInstance->tags[audio_out_8_tuning] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value audio_out_8_tuning = iPropertyDiffs[i].fCurrentValue;
                curData->audio_out_8_tuning = (double)JBox_GetNumber(audio_out_8_tuning);
                WriteDebug("Audio Out 8 Tuning: %f\n", curData->audio_out_8_tuning);
            }
            else if (kJBox_AudioInputBuffer == iPropertyDiffs[i].fPropertyTag) {
                TJBox_ObjectRef objectRef;
                TJBox_PropertyRef propertyRef;
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_fm");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Input FM Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_in_fm_buffer = value;
                    myBuffers->audio_in_fm_sample_count = (int)info.fSampleCount;
                    continue;
                }
                WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);
            }
            else if (kJBox_AudioInputConnected == iPropertyDiffs[i].fPropertyTag) {
                TJBox_ObjectRef objectRef;
                TJBox_PropertyRef propertyRef;
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_fm");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_in_fm_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_in_fm_connected = JBox_GetBoolean(audio_in_fm_connected) != 0;
                    WriteDebug("Audio Input FM Connected: %s\n", bool_names[curData->audio_in_fm_connected]);
                    continue;
                }
                WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);
            }
            else if (kJBox_AudioOutputBuffer == iPropertyDiffs[i].fPropertyTag) {
                TJBox_ObjectRef objectRef;
                TJBox_PropertyRef propertyRef;
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output 1 Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_out_1_buffer = value;
                    myBuffers->audio_out_1_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output 2 Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_out_2_buffer = value;
                    myBuffers->audio_out_2_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_3");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output 3 Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_out_3_buffer = value;
                    myBuffers->audio_out_3_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_4");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output 4 Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_out_4_buffer = value;
                    myBuffers->audio_out_4_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_5");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output 5 Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_out_5_buffer = value;
                    myBuffers->audio_out_5_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_6");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output 6 Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_out_6_buffer = value;
                    myBuffers->audio_out_6_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_7");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output 7 Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_out_7_buffer = value;
                    myBuffers->audio_out_7_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_8");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output 8 Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_out_8_buffer = value;
                    myBuffers->audio_out_8_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_mono");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output Mono Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_out_mono_buffer = value;
                    myBuffers->audio_out_mono_sample_count = (int)info.fSampleCount;
                    continue;
                }
                WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);
            }
            else if (kJBox_AudioOutputConnected == iPropertyDiffs[i].fPropertyTag) {
                TJBox_ObjectRef objectRef;
                TJBox_PropertyRef propertyRef;
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_1_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_1_connected = JBox_GetBoolean(audio_out_1_connected) != 0;
                    WriteDebug("Audio Output 1 Connected: %s\n", bool_names[curData->audio_out_1_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_2_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_2_connected = JBox_GetBoolean(audio_out_2_connected) != 0;
                    WriteDebug("Audio Output 2 Connected: %s\n", bool_names[curData->audio_out_2_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_3");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_3_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_3_connected = JBox_GetBoolean(audio_out_3_connected) != 0;
                    WriteDebug("Audio Output 3 Connected: %s\n", bool_names[curData->audio_out_3_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_4");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_4_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_4_connected = JBox_GetBoolean(audio_out_4_connected) != 0;
                    WriteDebug("Audio Output 4 Connected: %s\n", bool_names[curData->audio_out_4_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_5");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_5_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_5_connected = JBox_GetBoolean(audio_out_5_connected) != 0;
                    WriteDebug("Audio Output 5 Connected: %s\n", bool_names[curData->audio_out_5_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_6");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_6_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_6_connected = JBox_GetBoolean(audio_out_6_connected) != 0;
                    WriteDebug("Audio Output 6 Connected: %s\n", bool_names[curData->audio_out_6_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_7");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_7_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_7_connected = JBox_GetBoolean(audio_out_7_connected) != 0;
                    WriteDebug("Audio Output 7 Connected: %s\n", bool_names[curData->audio_out_7_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_8");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_8_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_8_connected = JBox_GetBoolean(audio_out_8_connected) != 0;
                    WriteDebug("Audio Output 8 Connected: %s\n", bool_names[curData->audio_out_8_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_mono");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_mono_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_mono_connected = JBox_GetBoolean(audio_out_mono_connected) != 0;
                    WriteDebug("Audio Output Mono Connected: %s\n", bool_names[curData->audio_out_mono_connected]);
                    continue;
                }
                WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);
            }
            else if (kJBox_AudioOutputDSPLatency == iPropertyDiffs[i].fPropertyTag) {
                TJBox_ObjectRef objectRef;
                TJBox_PropertyRef propertyRef;
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output 1 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output 2 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_3");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output 3 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_4");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output 4 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_5");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output 5 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_6");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output 6 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_7");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output 7 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_8");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output 8 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_mono");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output Mono DSP Latency!\n");
                    continue;
                }
                WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);
            }
            else if (kJBox_CVInputValue == iPropertyDiffs[i].fPropertyTag) {
                TJBox_ObjectRef objectRef;
                TJBox_PropertyRef propertyRef;
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_pitch_bend");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_pitch_bend_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_pitch_bend_value = (double)JBox_GetNumber(cv_in_pitch_bend_value);
                    if (curData->cv_in_pitch_bend_value > 1.0) curData->cv_in_pitch_bend_value = 1.0;
                    if (curData->cv_in_pitch_bend_value < -1.0) curData->cv_in_pitch_bend_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_pitch_osc1");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_pitch_osc1_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_pitch_osc1_value = (double)JBox_GetNumber(cv_in_pitch_osc1_value);
                    if (curData->cv_in_pitch_osc1_value > 1.0) curData->cv_in_pitch_osc1_value = 1.0;
                    if (curData->cv_in_pitch_osc1_value < -1.0) curData->cv_in_pitch_osc1_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_pitch_osc2");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_pitch_osc2_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_pitch_osc2_value = (double)JBox_GetNumber(cv_in_pitch_osc2_value);
                    if (curData->cv_in_pitch_osc2_value > 1.0) curData->cv_in_pitch_osc2_value = 1.0;
                    if (curData->cv_in_pitch_osc2_value < -1.0) curData->cv_in_pitch_osc2_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_wave_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_wave_1_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_wave_1_value = (double)JBox_GetNumber(cv_in_wave_1_value);
                    if (curData->cv_in_wave_1_value > 1.0) curData->cv_in_wave_1_value = 1.0;
                    if (curData->cv_in_wave_1_value < -1.0) curData->cv_in_wave_1_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_wave_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_wave_2_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_wave_2_value = (double)JBox_GetNumber(cv_in_wave_2_value);
                    if (curData->cv_in_wave_2_value > 1.0) curData->cv_in_wave_2_value = 1.0;
                    if (curData->cv_in_wave_2_value < -1.0) curData->cv_in_wave_2_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_gate");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_gate_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_gate_value = (double)JBox_GetNumber(cv_in_gate_value);
                    if (curData->cv_in_gate_value > 1.0) curData->cv_in_gate_value = 1.0;
                    if (curData->cv_in_gate_value < -1.0) curData->cv_in_gate_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_note");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_note_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_note_value = (double)JBox_GetNumber(cv_in_note_value);
                    if (curData->cv_in_note_value > 1.0) curData->cv_in_note_value = 1.0;
                    if (curData->cv_in_note_value < -1.0) curData->cv_in_note_value = -1.0;
                    continue;
                }
                WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);
            }
            else if (kJBox_CVInputConnected == iPropertyDiffs[i].fPropertyTag) {
                TJBox_ObjectRef objectRef;
                TJBox_PropertyRef propertyRef;
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_pitch_bend");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_pitch_bend_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_pitch_bend_connected = JBox_GetBoolean(cv_in_pitch_bend_connected) != 0;
                    WriteDebug("CV Input Pitch Bend Connected: %s\n", bool_names[curData->cv_in_pitch_bend_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_pitch_osc1");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_pitch_osc1_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_pitch_osc1_connected = JBox_GetBoolean(cv_in_pitch_osc1_connected) != 0;
                    WriteDebug("CV Input OSC 1 Pitch Connected: %s\n", bool_names[curData->cv_in_pitch_osc1_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_pitch_osc2");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_pitch_osc2_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_pitch_osc2_connected = JBox_GetBoolean(cv_in_pitch_osc2_connected) != 0;
                    WriteDebug("CV Input OSC 2 Pitch Connected: %s\n", bool_names[curData->cv_in_pitch_osc2_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_wave_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_wave_1_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_wave_1_connected = JBox_GetBoolean(cv_in_wave_1_connected) != 0;
                    WriteDebug("CV Input OSC 1 Wave Connected: %s\n", bool_names[curData->cv_in_wave_1_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_wave_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_wave_2_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_wave_2_connected = JBox_GetBoolean(cv_in_wave_2_connected) != 0;
                    WriteDebug("CV Input OSC 2 Wave Connected: %s\n", bool_names[curData->cv_in_wave_2_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_gate");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_gate_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_gate_connected = JBox_GetBoolean(cv_in_gate_connected) != 0;
                    WriteDebug("CV Input Gate Connected: %s\n", bool_names[curData->cv_in_gate_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_note");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_note_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_note_connected = JBox_GetBoolean(cv_in_note_connected) != 0;
                    WriteDebug("CV Input Note Connected: %s\n", bool_names[curData->cv_in_note_connected]);
                    continue;
                }
                WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);
            }
            else if (kJBox_CVOutputValue == iPropertyDiffs[i].fPropertyTag) {
                TJBox_ObjectRef objectRef;
                TJBox_PropertyRef propertyRef;
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_gate_thru");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Gate Thru Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_note_thru");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Note Thru Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output 1 Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output 2 Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_3");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output 3 Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_4");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output 4 Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_5");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output 5 Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_6");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output 6 Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_7");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output 7 Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_8");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output 8 Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_mono");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Mono Value!\n");
                    continue;
                }
                WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);
            }
            else if (kJBox_CVOutputConnected == iPropertyDiffs[i].fPropertyTag) {
                TJBox_ObjectRef objectRef;
                TJBox_PropertyRef propertyRef;
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_gate_thru");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_gate_thru_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_gate_thru_connected = JBox_GetBoolean(cv_out_gate_thru_connected) != 0;
                    WriteDebug("CV Output Gate Thru Connected: %s\n", bool_names[curData->cv_out_gate_thru_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_note_thru");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_note_thru_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_note_thru_connected = JBox_GetBoolean(cv_out_note_thru_connected) != 0;
                    WriteDebug("CV Output Note Thru Connected: %s\n", bool_names[curData->cv_out_note_thru_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_1_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_1_connected = JBox_GetBoolean(cv_out_1_connected) != 0;
                    WriteDebug("CV Output 1 Connected: %s\n", bool_names[curData->cv_out_1_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_2_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_2_connected = JBox_GetBoolean(cv_out_2_connected) != 0;
                    WriteDebug("CV Output 2 Connected: %s\n", bool_names[curData->cv_out_2_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_3");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_3_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_3_connected = JBox_GetBoolean(cv_out_3_connected) != 0;
                    WriteDebug("CV Output 3 Connected: %s\n", bool_names[curData->cv_out_3_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_4");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_4_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_4_connected = JBox_GetBoolean(cv_out_4_connected) != 0;
                    WriteDebug("CV Output 4 Connected: %s\n", bool_names[curData->cv_out_4_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_5");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_5_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_5_connected = JBox_GetBoolean(cv_out_5_connected) != 0;
                    WriteDebug("CV Output 5 Connected: %s\n", bool_names[curData->cv_out_5_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_6");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_6_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_6_connected = JBox_GetBoolean(cv_out_6_connected) != 0;
                    WriteDebug("CV Output 6 Connected: %s\n", bool_names[curData->cv_out_6_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_7");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_7_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_7_connected = JBox_GetBoolean(cv_out_7_connected) != 0;
                    WriteDebug("CV Output 7 Connected: %s\n", bool_names[curData->cv_out_7_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_8");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_8_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_8_connected = JBox_GetBoolean(cv_out_8_connected) != 0;
                    WriteDebug("CV Output 8 Connected: %s\n", bool_names[curData->cv_out_8_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_mono");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_mono_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_mono_connected = JBox_GetBoolean(cv_out_mono_connected) != 0;
                    WriteDebug("CV Output Mono Connected: %s\n", bool_names[curData->cv_out_mono_connected]);
                    continue;
                }
                WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);
            }
            else if (kJBox_CVOutputDSPLatency == iPropertyDiffs[i].fPropertyTag) {
                TJBox_ObjectRef objectRef;
                TJBox_PropertyRef propertyRef;
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_gate_thru");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Gate Thru DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_note_thru");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Note Thru DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output 1 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output 2 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_3");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output 3 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_4");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output 4 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_5");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output 5 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_6");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output 6 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_7");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output 7 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_8");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output 8 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_mono");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Mono DSP Latency!\n");
                    continue;
                }
                WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);
            }
            else {
                WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);
            }
        }
    }
    curData->osc1_wave_with_cv = curData->osc1_wave;
    curData->osc2_wave_with_cv = curData->osc2_wave;
    // Apply CV In
    if (curData->cv_in_wave_1_connected) {
        if (curData->cv_in_wave_1_value > 0) {
            curData->osc1_wave_with_cv += curData->cv_in_wave_1_value*(1 - curData->osc1_wave_with_cv);
        }
        else {
            curData->osc1_wave_with_cv += curData->cv_in_wave_1_value*curData->osc1_wave_with_cv;
        }
    }
    if (curData->cv_in_wave_2_connected) {
        if (curData->cv_in_wave_2_value > 0) {
            curData->osc2_wave_with_cv += curData->cv_in_wave_2_value*(1 - curData->osc2_wave_with_cv);
        }
        else {
            curData->osc2_wave_with_cv += curData->cv_in_wave_2_value*curData->osc2_wave_with_cv;
        }
    }
    // Unfiltered Values
    curData->pitch_range_value = curData->pitch_range + 1;
    curData->audio_in_fm_trim_value = (double)(0 + 127*curData->audio_in_fm_trim);
    curData->osc_stretch_value = (double)((double)0.98 + (double)0.04*curData->osc_stretch);
    curData->drift_amount_value = (double)(0 + 127*curData->drift_amount);
    curData->audio_out_1_tuning_value = (double)(-(double)0.5 + 1*curData->audio_out_1_tuning);
    curData->audio_out_2_tuning_value = (double)(-(double)0.5 + 1*curData->audio_out_2_tuning);
    curData->audio_out_3_tuning_value = (double)(-(double)0.5 + 1*curData->audio_out_3_tuning);
    curData->audio_out_4_tuning_value = (double)(-(double)0.5 + 1*curData->audio_out_4_tuning);
    curData->audio_out_5_tuning_value = (double)(-(double)0.5 + 1*curData->audio_out_5_tuning);
    curData->audio_out_6_tuning_value = (double)(-(double)0.5 + 1*curData->audio_out_6_tuning);
    curData->audio_out_7_tuning_value = (double)(-(double)0.5 + 1*curData->audio_out_7_tuning);
    curData->audio_out_8_tuning_value = (double)(-(double)0.5 + 1*curData->audio_out_8_tuning);
    // Get Buffer Data
    if (curData->audio_in_fm_connected) {
        JBox_GetDSPBufferData(myBuffers->audio_in_fm_buffer, 0, myBuffers->audio_in_fm_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_fm_samples);
        if (myInstance->crossfade) {
            JBox_GetDSPBufferData(myBuffers->audio_in_fm_buffer, 0, myBuffers->audio_in_fm_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_fm_samples_prev);
        }
    }
    // DSP Processing
    TJBox_AudioSample *in_samples[] = {
        myBuffers->audio_in_fm_samples,
    };
    TJBox_AudioSample *out_samples[] = {
        myBuffers->audio_out_1_samples,
        myBuffers->audio_out_2_samples,
        myBuffers->audio_out_3_samples,
        myBuffers->audio_out_4_samples,
        myBuffers->audio_out_5_samples,
        myBuffers->audio_out_6_samples,
        myBuffers->audio_out_7_samples,
        myBuffers->audio_out_8_samples,
        myBuffers->audio_out_mono_samples,
    };
    curDSP->process(in_samples, out_samples, BATCH_SIZE);
    if (myInstance->crossfade) {
        // cross fade
        TJBox_AudioSample *in_samples_prev[] = {
            myBuffers->audio_in_fm_samples_prev,
        };
        TJBox_AudioSample *out_samples_prev[] = {
            myBuffers->audio_out_1_samples_prev,
            myBuffers->audio_out_2_samples_prev,
            myBuffers->audio_out_3_samples_prev,
            myBuffers->audio_out_4_samples_prev,
            myBuffers->audio_out_5_samples_prev,
            myBuffers->audio_out_6_samples_prev,
            myBuffers->audio_out_7_samples_prev,
            myBuffers->audio_out_8_samples_prev,
            myBuffers->audio_out_mono_samples_prev,
        };
        prevDSP->process(in_samples_prev, out_samples_prev, BATCH_SIZE);
        for (int i = 0; i < BATCH_SIZE; i++) {
            double cross_fader = (double)myInstance->crossfade_counter/curData->system_sample_rate;
            myBuffers->audio_out_1_samples[i] = (TJBox_AudioSample)(cross_fader*myBuffers->audio_out_1_samples[i] + (1.0-cross_fader)*myBuffers->audio_out_1_samples_prev[i]);
            myBuffers->audio_out_2_samples[i] = (TJBox_AudioSample)(cross_fader*myBuffers->audio_out_2_samples[i] + (1.0-cross_fader)*myBuffers->audio_out_2_samples_prev[i]);
            myBuffers->audio_out_3_samples[i] = (TJBox_AudioSample)(cross_fader*myBuffers->audio_out_3_samples[i] + (1.0-cross_fader)*myBuffers->audio_out_3_samples_prev[i]);
            myBuffers->audio_out_4_samples[i] = (TJBox_AudioSample)(cross_fader*myBuffers->audio_out_4_samples[i] + (1.0-cross_fader)*myBuffers->audio_out_4_samples_prev[i]);
            myBuffers->audio_out_5_samples[i] = (TJBox_AudioSample)(cross_fader*myBuffers->audio_out_5_samples[i] + (1.0-cross_fader)*myBuffers->audio_out_5_samples_prev[i]);
            myBuffers->audio_out_6_samples[i] = (TJBox_AudioSample)(cross_fader*myBuffers->audio_out_6_samples[i] + (1.0-cross_fader)*myBuffers->audio_out_6_samples_prev[i]);
            myBuffers->audio_out_7_samples[i] = (TJBox_AudioSample)(cross_fader*myBuffers->audio_out_7_samples[i] + (1.0-cross_fader)*myBuffers->audio_out_7_samples_prev[i]);
            myBuffers->audio_out_8_samples[i] = (TJBox_AudioSample)(cross_fader*myBuffers->audio_out_8_samples[i] + (1.0-cross_fader)*myBuffers->audio_out_8_samples_prev[i]);
            myBuffers->audio_out_mono_samples[i] = (TJBox_AudioSample)(cross_fader*myBuffers->audio_out_mono_samples[i] + (1.0-cross_fader)*myBuffers->audio_out_mono_samples_prev[i]);
            if (myInstance->crossfade_counter < curData->system_sample_rate) {
                myInstance->crossfade_counter += myInstance->crossfade_increment;
            }
        }
        if (myInstance->crossfade_counter >= curData->system_sample_rate) {
            myInstance->crossfade = false;
        }
    }
    // Silence Detection
    bool audio_out_1_silent = true;
    for (int i = 0; i < myBuffers->audio_out_1_sample_count; i++) {
        if (myBuffers->audio_out_1_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_1_samples[i] > kJBox_SilentThreshold) {
            audio_out_1_silent = false;
            break;
        }
    }
    if (!audio_out_1_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_1_buffer, 0, myBuffers->audio_out_1_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_1_samples);
    }
    bool audio_out_2_silent = true;
    for (int i = 0; i < myBuffers->audio_out_2_sample_count; i++) {
        if (myBuffers->audio_out_2_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_2_samples[i] > kJBox_SilentThreshold) {
            audio_out_2_silent = false;
            break;
        }
    }
    if (!audio_out_2_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_2_buffer, 0, myBuffers->audio_out_2_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_2_samples);
    }
    bool audio_out_3_silent = true;
    for (int i = 0; i < myBuffers->audio_out_3_sample_count; i++) {
        if (myBuffers->audio_out_3_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_3_samples[i] > kJBox_SilentThreshold) {
            audio_out_3_silent = false;
            break;
        }
    }
    if (!audio_out_3_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_3_buffer, 0, myBuffers->audio_out_3_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_3_samples);
    }
    bool audio_out_4_silent = true;
    for (int i = 0; i < myBuffers->audio_out_4_sample_count; i++) {
        if (myBuffers->audio_out_4_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_4_samples[i] > kJBox_SilentThreshold) {
            audio_out_4_silent = false;
            break;
        }
    }
    if (!audio_out_4_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_4_buffer, 0, myBuffers->audio_out_4_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_4_samples);
    }
    bool audio_out_5_silent = true;
    for (int i = 0; i < myBuffers->audio_out_5_sample_count; i++) {
        if (myBuffers->audio_out_5_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_5_samples[i] > kJBox_SilentThreshold) {
            audio_out_5_silent = false;
            break;
        }
    }
    if (!audio_out_5_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_5_buffer, 0, myBuffers->audio_out_5_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_5_samples);
    }
    bool audio_out_6_silent = true;
    for (int i = 0; i < myBuffers->audio_out_6_sample_count; i++) {
        if (myBuffers->audio_out_6_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_6_samples[i] > kJBox_SilentThreshold) {
            audio_out_6_silent = false;
            break;
        }
    }
    if (!audio_out_6_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_6_buffer, 0, myBuffers->audio_out_6_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_6_samples);
    }
    bool audio_out_7_silent = true;
    for (int i = 0; i < myBuffers->audio_out_7_sample_count; i++) {
        if (myBuffers->audio_out_7_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_7_samples[i] > kJBox_SilentThreshold) {
            audio_out_7_silent = false;
            break;
        }
    }
    if (!audio_out_7_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_7_buffer, 0, myBuffers->audio_out_7_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_7_samples);
    }
    bool audio_out_8_silent = true;
    for (int i = 0; i < myBuffers->audio_out_8_sample_count; i++) {
        if (myBuffers->audio_out_8_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_8_samples[i] > kJBox_SilentThreshold) {
            audio_out_8_silent = false;
            break;
        }
    }
    if (!audio_out_8_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_8_buffer, 0, myBuffers->audio_out_8_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_8_samples);
    }
    bool audio_out_mono_silent = true;
    for (int i = 0; i < myBuffers->audio_out_mono_sample_count; i++) {
        if (myBuffers->audio_out_mono_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_mono_samples[i] > kJBox_SilentThreshold) {
            audio_out_mono_silent = false;
            break;
        }
    }
    if (!audio_out_mono_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_mono_buffer, 0, myBuffers->audio_out_mono_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_mono_samples);
    }
    bool outDiff = false;
    // Write RT Owner
    if (curOutputs->osc1_led != prevOutputs->osc1_led) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        if (curOutputs->osc1_led > 10) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[osc1_led], 10);
        }
        else if (curOutputs->osc1_led < 0) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[osc1_led], 0);
        }
        else {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[osc1_led], curOutputs->osc1_led);
        }
        outDiff = true;
    }
    if (curOutputs->osc2_led != prevOutputs->osc2_led) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        if (curOutputs->osc2_led > 10) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[osc2_led], 10);
        }
        else if (curOutputs->osc2_led < 0) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[osc2_led], 0);
        }
        else {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[osc2_led], curOutputs->osc2_led);
        }
        outDiff = true;
    }
    if (curOutputs->noise_led != prevOutputs->noise_led) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        if (curOutputs->noise_led > 10) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[noise_led], 10);
        }
        else if (curOutputs->noise_led < 0) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[noise_led], 0);
        }
        else {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[noise_led], curOutputs->noise_led);
        }
        outDiff = true;
    }
    // Write CV Output
    if (curData->cv_out_gate_thru_connected) {
        if (curOutputs->cv_out_gate_thru != prevOutputs->cv_out_gate_thru) {
            TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_gate_thru");
            JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_gate_thru);
            outDiff = true;
        }
    }
    if (curData->cv_out_note_thru_connected) {
        if (curOutputs->cv_out_note_thru != prevOutputs->cv_out_note_thru) {
            TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_note_thru");
            JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_note_thru);
            outDiff = true;
        }
    }
    if (curData->cv_out_1_connected) {
        if (curOutputs->cv_out_1 != prevOutputs->cv_out_1) {
            TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_1");
            JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_1);
            outDiff = true;
        }
    }
    if (curData->cv_out_2_connected) {
        if (curOutputs->cv_out_2 != prevOutputs->cv_out_2) {
            TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_2");
            JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_2);
            outDiff = true;
        }
    }
    if (curData->cv_out_3_connected) {
        if (curOutputs->cv_out_3 != prevOutputs->cv_out_3) {
            TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_3");
            JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_3);
            outDiff = true;
        }
    }
    if (curData->cv_out_4_connected) {
        if (curOutputs->cv_out_4 != prevOutputs->cv_out_4) {
            TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_4");
            JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_4);
            outDiff = true;
        }
    }
    if (curData->cv_out_5_connected) {
        if (curOutputs->cv_out_5 != prevOutputs->cv_out_5) {
            TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_5");
            JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_5);
            outDiff = true;
        }
    }
    if (curData->cv_out_6_connected) {
        if (curOutputs->cv_out_6 != prevOutputs->cv_out_6) {
            TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_6");
            JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_6);
            outDiff = true;
        }
    }
    if (curData->cv_out_7_connected) {
        if (curOutputs->cv_out_7 != prevOutputs->cv_out_7) {
            TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_7");
            JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_7);
            outDiff = true;
        }
    }
    if (curData->cv_out_8_connected) {
        if (curOutputs->cv_out_8 != prevOutputs->cv_out_8) {
            TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_8");
            JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_8);
            outDiff = true;
        }
    }
    if (curData->cv_out_mono_connected) {
        if (curOutputs->cv_out_mono != prevOutputs->cv_out_mono) {
            TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_mono");
            JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_mono);
            outDiff = true;
        }
    }
    if (outDiff) {
        // Update previous outputs
        prevOutputs->copy(curOutputs);
    }
    // Store Data pointers
    myInstance->data_cur = curData;
    myInstance->data_prev = prevData;
    myInstance->outputs_cur = curOutputs;
    myInstance->outputs_prev = prevOutputs;
    // Store DSP pointers
    myInstance->dsp_cur = curDSP;
    myInstance->dsp_prev = prevDSP;
}


