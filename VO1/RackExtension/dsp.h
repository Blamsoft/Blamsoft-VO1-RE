#define PI 3.14159265358979323846
#define BATCH_SIZE 64
#define NUM_NOTES 8
#include "PolyCV.h"

class pole_t {
private:
	double y_n_1;
public:
	pole_t(void) : y_n_1(0.0) {
	}
	pole_t(double y_n_1_init) : y_n_1(y_n_1_init) {
	}
	inline double tick(int system_sample_rate, double x_n, double p) {
		double b0 = (44100.0/system_sample_rate)*(1.0 - p);
		double a1 = b0 - 1.0;
		double y_n = b0*x_n - a1*y_n_1;
		y_n_1 = y_n;
		return y_n;
	}
};

class dcblocker_t {
private:
	double prevInput;
	double prevOutput;
public:
	dcblocker_t(void) : prevInput(0.0), prevOutput(0.0) {
	}
	inline double tick(int system_sample_rate, double freq, double input) {
		double omega = PI*freq/system_sample_rate;
		double b0 = 1.0 / (1 + omega);
		double z = 1.0;
		double p = (1 - omega) * b0;
		input *= b0;
		// zero
		double zero_out = input - z*prevInput;
		prevInput = input;
		// pole
		double output = zero_out + p*prevOutput;
		prevOutput = output;
		return output;
	}
};

class random_walk_t {
private:
	double counter;
	double waveform;
	pole_t *smoother;
public:
	random_walk_t(void);
	inline double tick(int system_sample_rate, double freq);
	inline void set(double value) {
		waveform = value;
	}
	inline double get(void) {
		return waveform;
	}
};

// ~jos/filters/Direct_Form_I.html
class tf1_t {
private:
	double prevInput, prevOutput;
public:
	tf1_t(void) : prevInput(0.0), prevOutput(0.0) {
	}
	inline double tick(double b0, double b1, double a1, double input) {
		double output;
		double summer = input*b0 + prevInput*b1;
		output = summer - a1*prevOutput;
		prevInput = input;
		prevOutput = output;
		return output;
	}
};

class tf1s_t {
private:
	tf1_t *tf1;
public:
	tf1s_t(void) {
		tf1 = new tf1_t();
	}
	inline double tick(int system_sample_rate, double b1, double b0, double a0, double omega, double input) {
		double c = 1/tan((omega)*0.5/system_sample_rate);
		double d   = a0 + c;
		double b1d = (b0 - b1*c) / d;
		double b0d = (b0 + b1*c) / d;
		double a1d = (a0 - c) / d;
		return tf1->tick(b0d, b1d, a1d, input);
	}
};

class compensation_t {
private:
	double x_n_1;
	double x_n_2;
public:
	compensation_t(void) : x_n_1(0.0), x_n_2(0.0) {
	}
	inline double tick(double x_n) {
		// lagrange
		double b0 = -0.0721;
		double b1 = 1.1130;
		// B-spline
		//double b0 = -0.3564;
		//double b1 = 1.6292;
		double y_n = b0*x_n + b1*x_n_1 + b0*x_n_2;
		x_n_2 = x_n_1;
		x_n_1 = x_n;
		return y_n;
	}
};

// check transposed keyboard, glide, wave knob
const int octaveN[] = {2, 2, 3, 4, 4, 5};

class saw_t {
private:
	double scale;
	double waveform;
	double mem0, mem1, mem2, mem3, mem4, mem5, mem6;
	double sample_0, sample_1, sample_2, sample_3;
	double d;
	compensation_t *compensation_filter;
public:
	saw_t(void);
	inline double tick(int system_sample_rate, int N, double freq);
	bool sync;
};

class tri_t {
private:
	double waveform;
public:
	tri_t(void);
	inline double tick(int system_sample_rate, double duty, double freq, bool reset);
};

class pwm_t {
private:
	double waveform;
public:
	pwm_t(void);
	inline double tick(int system_sample_rate, double duty, double freq, bool reset);
};

class noise_t {
private:
	int waveform;
public:
	noise_t(void) {
		waveform = rand() % 2147483647;
	}
	inline double tick(void) {
		waveform += 12345;
		waveform *= 1103515245;
		return waveform/2147483647.0;
	}
};

typedef struct note {
	int startIndex;
	int midiNum;
	int velocity;
	bool isNew;
	bool isOn;
	struct note *next;
	struct note *prev;
} note_t;

class voice_t {
private:
	// Glide
	double midiNumGlide;
	// OSC 1
	saw_t *osc1Saw;
	tri_t *osc1Tri;
	pwm_t *osc1Pwm;
	double osc1FreqPreDrift;
	double osc1NotePrev;
	double osc1Freq;
	class circular_buffer_t *osc1Buffer;
	pole_t *osc1TriPole;
	pole_t *osc1FreqPole;
	pole_t *osc1WavePole;
	random_walk_t *osc1Random;
	bool osc1Ticked;
	double osc1Output;
	// OSC 2
	saw_t *osc2Saw;
	tri_t *osc2Tri;
	pwm_t *osc2Pwm;
	double osc2FreqPreDrift;
	double osc2NotePrev;
	double osc2Freq;
	class circular_buffer_t *osc2Buffer;
	pole_t *osc2TriPole;
	pole_t *osc2FreqPole;
	pole_t *osc2WavePole;
	random_walk_t *osc2Random;
	dcblocker_t *osc2DCBlocker;
	double osc2Output;
	bool osc2Ticked;
	// Noise
	noise_t *noise;
	tf1s_t *classicFilter;
	dcblocker_t *noiseDCBlocker;
	// Master Tune
	double master_tune_value_prev;
	// Properties
	data_t const *const properties;
public:
	voice_t(data_t const *const properties_init);
	void update_freqs(int midi_num, double fine_tune, double pitch_bend);
	void osc1_sync(void);
	void osc2_sync(void);
	double osc1_tick(double fm_signal);
	double osc2_tick(double fm_signal);
	double noise_tick(void);
};

class dsp_t {
private:
	bool cv_in_gate_connected_prev;
	int cv_in_note_value[AUDIO_OUT_MONO+1];
	int cv_in_gate_value[AUDIO_OUT_MONO+1];
	class PolyCV_receiver_t *polycv_receiver;
	voice_t *voices[AUDIO_OUT_MONO+1];
	double sync1_prev;
	double sync2_prev;
	// Notes
	note_t *curNote;
	note_t *newNote;
	note_t notes[NUM_NOTES];
	// Functions
	void note_check(int i);
	// GUI Interface
	class data_t const *const properties;
	class outputs_t *const outputs;
public:
	// Public Interface
	dsp_t(data_t const *const properties_init, outputs_t *const outputs_init);
	void reset(void);
	void init(dsp_t const *const prev);
	void process(TJBox_AudioSample **input_buffers, TJBox_AudioSample **output_buffers, int batch_size);
	void note(int startIndex, int midiNum, int velocity);
	void transport(double play_position);
};
