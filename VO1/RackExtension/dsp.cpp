#include <math.h>
#include <stdlib.h>
#include "JukeboxTypes.h"
#include "outputs.h"
#include "properties.h"
#include "debug.h"
#include "circular.h"
#include "dsp.h"

#define my_fmax(a, b) (((a) > (b)) ? (a) : (b))
#define my_fmin(a, b) (((a) < (b)) ? (a) : (b))
#define my_fabs(a) (((a) < 0) ? -(a) : (a)) 
#define midi_to_freq(midiNum) properties->master_tune_value*pow(2, (midiNum-69.0)/12.0)
#define cv_to_note(cv) my_fmax(1, (int)(cv*127 + 0.5))

saw_t::saw_t(void)
	: scale(0.0), sync(false), d(0.0) {
	mem0 = mem1 = mem2 = mem3 = mem4 = mem5 = mem6 = 1.0;
	sample_0 = sample_1 = sample_2 = sample_3 = 0.0;
	compensation_filter = new compensation_t();
	waveform = (float)rand()/RAND_MAX;
}

inline double saw_t::tick(int system_sample_rate, int N, double freq) {
	if (1) {
		// Blandlimited Classical Waveforms using Intgrated Polynomial Interpolation
		// Valimaki, Nam
		double result;
		waveform += freq/system_sample_rate;
		if (waveform > 1.0) {
			waveform -= 1.0;
			d = waveform*system_sample_rate/freq;
			sync = true;
		}
		else {
			sync = false;
		}
		if (sample_1 > sample_2 && d > 0.0) {
			// lagrange
			sample_0 -= d*d*d*d/24 - d*d/12;
			sample_1 -= -d*d*d*d/8 + d*d*d/6 + d*d/2 - 1.0/24;
			sample_2 -= d*d*d*d/8 - d*d*d/3 - d*d/4 + d - 1.0/2;
			sample_3 -= -d*d*d*d/24 + d*d*d/6 - d*d/6 + 1.0/24;
			// B-spline
			//sample_0 -= d*d*d*d/24;
			//sample_1 -= -d*d*d*d/8 + d*d*d/6 + d*d/4 + d/6 + 1.0/24;
			//sample_2 -= d*d*d*d/8 - d*d*d/3 + 2*d/3 - 1.0/2;
			//sample_3 -= -d*d*d*d/24 + d*d*d/6 - d*d/4 + d/6 - 1.0/24;
			d = 0.0;
		}
		result = sample_0;
		sample_0 = sample_1;
		sample_1 = sample_2;
		sample_2 = sample_3;
		sample_3 = waveform;
		double output = compensation_filter->tick(2.0*result - 1.0);
		return output;
	}
	else {
		// Alias-Suppressed Oscillators Based on Differentiated Polynomial Waveforms
		// Valimaki, Nam, Smith, Abel
		double P = system_sample_rate/freq;
		if (N == 2) {
			scale = P/4.0;
		}
		else if (N == 3) {
			scale = P*P/24.0;
		}
		else if (N == 4) {
			scale = P*P*P/192.0;
		}
		else if (N == 5) {
			scale = P*P*P*P/1920.0;
		}
		double polyN;
		double output;
		double saw1 = 2.0*waveform - 1.0;
		if (N == 1) {
			output = saw1;
		}
		else if (N == 2) {
			polyN = saw1*saw1;
			double diff1 = polyN - mem0;
			mem0 = polyN;
			output = diff1*scale;
		}
		else if (N == 3) {
			polyN = saw1*saw1*saw1 - saw1;
			double diff1 = polyN - mem0;
			mem0 = polyN;
			double diff2 = diff1 - mem1;
			mem1 = diff1;
			output = diff2*scale;
		}
		else if (N == 4) {
			polyN = saw1*saw1*saw1*saw1 - 2*saw1*saw1;
			double diff1 = polyN - mem0;
			mem0 = polyN;
			double diff2 = diff1 - mem1;
			mem1 = diff1;
			double diff3 = diff2 - mem2;
			mem2 = diff2;
			output = diff3*scale;
		}
		else if (N == 5) {
			polyN = saw1*saw1*saw1*saw1*saw1 - 10*saw1*saw1*saw1/3 + 7*saw1/3;
			double diff1 = polyN - mem0;
			mem0 = polyN;
			double diff2 = diff1 - mem1;
			mem1 = diff1;
			double diff3 = diff2 - mem2;
			mem2 = diff2;
			double diff4 = diff3 - mem3;
			mem3 = diff3;
			output = diff4*scale;
		}
		else if (N == 6) {
			polyN = saw1*saw1*saw1*saw1*saw1*saw1 - 5*saw1*saw1*saw1*saw1 + 7*saw1*saw1;
			double diff1 = (polyN - mem0)*P/2.0;
			mem0 = polyN;
			double diff2 = (diff1 - mem1)*P/2.0;
			mem1 = diff1;
			double diff3 = (diff2 - mem2)*P/2.0;
			mem2 = diff2;
			double diff4 = (diff3 - mem3)*P/2.0;
			mem3 = diff3;
			double diff5 = (diff4 - mem4)*P/2.0;
			mem4 = diff4;
			output = diff5/720.0;
		}
		else if (N == 7) {
			polyN = saw1*saw1*saw1*saw1*saw1*saw1*saw1 - 7*saw1*saw1*saw1*saw1*saw1 + 49*saw1*saw1*saw1/3 - 31*saw1/3;
			double diff1 = (polyN - mem0)*P/2.0;
			mem0 = polyN;
			double diff2 = (diff1 - mem1)*P/2.0;
			mem1 = diff1;
			double diff3 = (diff2 - mem2)*P/2.0;
			mem2 = diff2;
			double diff4 = (diff3 - mem3)*P/2.0;
			mem3 = diff3;
			double diff5 = (diff4 - mem4)*P/2.0;
			mem4 = diff4;
			double diff6 = (diff5 - mem5)*P/2.0;
			mem5 = diff5;
			output = diff6/5040.0;
		}
		else if (N == 8) {
			polyN = saw1*saw1*saw1*saw1*saw1*saw1*saw1*saw1 - 28*saw1*saw1*saw1*saw1*saw1*saw1/3 + 98*saw1*saw1*saw1*saw1/3 - 124*saw1*saw1/3;
			double diff1 = (polyN - mem0)*P/2.0;
			mem0 = polyN;
			double diff2 = (diff1 - mem1)*P/2.0;
			mem1 = diff1;
			double diff3 = (diff2 - mem2)*P/2.0;
			mem2 = diff2;
			double diff4 = (diff3 - mem3)*P/2.0;
			mem3 = diff3;
			double diff5 = (diff4 - mem4)*P/2.0;
			mem4 = diff4;
			double diff6 = (diff5 - mem5)*P/2.0;
			mem5 = diff5;
			double diff7 = (diff6 - mem6)*P/2.0;
			mem6 = diff6;
			output = diff7/40320.0;
		}
		waveform += freq/system_sample_rate;
		if (waveform > 1.0) {
			waveform -= 1.0;
			sync = true;
		}
		else {
			sync = false;
		}
		// Check waveform output
		if (output != output) {
			WriteDebug("Oscillator Error: %f, %f\n", output, freq);
			waveform = 0.0;
			mem0 = mem1 = mem2 = mem3 = mem4 = mem5 = mem6 = 1.0;
			return 0.0;
		}
		else if (output < -5.0) {
			WriteDebug("Oscillator Clip Low Error: %f %f\n", output, freq);
			return -5.0;
		}
		else if (output < -1.0) {
			//WriteDebug("Oscillator Clip Low Warning: %f\n", output);
			return output;
		}
		else if (output > 5.0) {
			WriteDebug("Oscillator Clip High Error: %f %f\n", output, freq);
			return 5.0;
		}
		else if (output > 1.0) {
			//WriteDebug("Oscillator Clip High Warning: %f\n", output);
			return output;
		}
		return output;
	}
}

tri_t::tri_t(void)
	: waveform(0.0) {
}

inline double tri_t::tick(int system_sample_rate, double duty, double freq, bool reset) {
	duty = my_fmax(0.01, duty);
	duty = my_fmin(0.99, duty);
	duty = 0.5*(duty + 1.0);
	double P = system_sample_rate/freq;
	double samples_pos = duty*P;
	double samples_neg = (1.0-duty)*P;
	double slope_pos = 1/samples_pos;
	double slope_neg = 1/samples_neg;
	if (reset) {
		waveform = 1.0;
	}
	if (waveform < 1.0) {
		waveform += slope_pos;
	}
	else if (waveform < 2.0) {
		waveform += slope_neg;
	}
	else {
		waveform -= 2.0;
	}
	double output;
	if (waveform < 1.0) {
		output = waveform;
	}
	else {
		output = 2.0 - waveform;
	}
	output *= 2.0;
	output -= 1.0;
	//WriteDebug("%f, %f, %f, %f, %f\n", duty, waveform, slope_pos, slope_neg, output);
	return output;
}

pwm_t::pwm_t(void)
	: waveform(0.0) {
}

inline double pwm_t::tick(int system_sample_rate, double duty, double freq, bool reset) {
	if (reset) {
		waveform = 0.0;
	}
	double P = system_sample_rate/freq;
	if (waveform > P) {
		waveform -= P;
	}
	double output;
	if (waveform > duty*P) {
		output = 1.0;
	}
	else {
		output = -1.0;
	}
	waveform += 1.0;
	return output;
}

random_walk_t::random_walk_t(void)
	: waveform(0.0), counter(0.0) {
	smoother = new pole_t(0);
}

inline double random_walk_t::tick(int system_sample_rate, double freq) {
	double P = system_sample_rate/freq;
	if (counter > P) {
		counter -= P;
		waveform += rand()%3 - 1;
	}
	if (waveform > 10) {
		waveform = 10;
	}
	else if (waveform < -10) {
		waveform = -10;
	}
	counter += 1.0;
	return smoother->tick(system_sample_rate, waveform, 0.9999);
}

inline void voice_t::osc1_sync(void) {
	while (!osc1Saw->sync) {
		double osc_shared_saw;
		if (properties->osc1_mode == OSC1_MODE_LO) {
			// low frequency
			osc_shared_saw = osc1Saw->tick(properties->system_sample_rate, 1, osc1Freq);
		}
		else {
			// high frequency
			osc_shared_saw = osc1Saw->tick(properties->system_sample_rate, octaveN[properties->osc1_octave], osc1Freq);
		}
		osc1Buffer->pushSample(osc_shared_saw);
		osc1Buffer->popSample();
	}
}

inline void voice_t::osc2_sync(void) {
	while (!osc2Saw->sync) {
		double osc_shared_saw;
		if (properties->osc2_mode == OSC2_MODE_LO) {
			// low frequency
			osc_shared_saw = osc2Saw->tick(properties->system_sample_rate, 1, osc2Freq);
		}
		else {
			// high frequency
			osc_shared_saw = osc2Saw->tick(properties->system_sample_rate, octaveN[properties->osc2_octave], osc2Freq);
		}
		osc2Buffer->pushSample(osc_shared_saw);
		osc2Buffer->popSample();
	}
}

inline double voice_t::noise_tick(void) {
	double noise_osc;
	if (properties->noise_type == NOISE_TYPE_CLASSIC) {
		int system_sample_rate = properties->system_sample_rate; 
		noise_osc = classicFilter->tick(system_sample_rate, 0, 1, 1, 2*PI*system_sample_rate/175.0, noise->tick());
		noise_osc = noiseDCBlocker->tick(system_sample_rate, 50, noise_osc);
		noise_osc *= 4.0;
	}
	else {
		noise_osc = noise->tick();
	}
	return noise_osc;
}

inline double voice_t::osc1_tick(double fm_signal) {
	if (osc1Ticked) {
		return osc1Output;
	}
	if (properties->two_one_fm == TWO_ONE_FM_ON) {
		double keyboard_freq = midi_to_freq(midiNumGlide);
		const double osc3_bias_offset[6][6] = {{ 0.0, -1.5, -3.0, -3.4, -3.6, -3.6},
											   { 0.0, -0.4, -1.6, -2.0, -2.0, -2.1},
											   { 0.0, -0.1, -1.1, -1.4, -1.5, -1.6},
											   { 0.0,  0.0, -0.8, -1.2, -1.3, -1.3},
											   { 0.0,  0.0, -0.8, -1.1, -1.2, -1.2},
											   { 0.0,  0.0, -0.7, -1.1, -1.1, -1.1}};
		const double osc3_bias_slope[6][6] = {{-1.9,  0.2,  2.6,  3.2,  3.5,  3.6},
											  {-1.5, -1.3,  0.6,  1.2,  1.2,  1.4},
											  {-1.4, -1.6, -0.1,  0.3,  0.5,  0.7},
											  {-1.4, -1.7, -0.5,  0.1,  0.2,  0.3},
											  {-1.3, -1.7, -0.5,  0.0,  0.1,  0.2},
											  {-1.3, -1.7, -0.6,  0.0,  0.0,  0.0}};
		const double osc2_bias_offset_low = 2.2;
		double osc2Bias = 0.0;
		double osc2 = osc2_tick(fm_signal);
		if (properties->osc2_mode == OSC2_MODE_LO) {
			osc2Bias = 0.02*osc2_bias_offset_low;
			if (osc2 > 0) {
				osc1Freq += 1.72*osc1Freq*(osc2Bias + osc2);
			}
			else {
				osc1Freq += 0.8*osc1Freq*(osc2Bias + osc2);
			}
		}
		else {
			osc2Bias = 0.02*osc3_bias_offset[properties->osc1_octave][properties->osc2_octave];
			osc2Bias += 0.00002*osc3_bias_slope[properties->osc1_octave][properties->osc2_octave]*(keyboard_freq - 440);
			//double osc2 = osc2DCBlocker->tick(properties->system_sample_rate, 10, osc2_tick());
			osc1Freq += 1.72*osc1Freq*(osc2Bias + osc2);
		}
	}
	if (properties->audio_in_fm_connected) {
		osc1Freq += 1.0*properties->audio_in_fm_trim*osc1Freq*fm_signal;
	}
	if (osc1Freq > 15000) {
		//WriteDebug("OSC 1 Frequency Clip High: %f\n", osc1Freq);
		osc1Freq = 15000;
	}
	else if (osc1Freq < 8 && properties->osc1_mode == OSC1_MODE_HI) {
		//WriteDebug("OSC 1 Frequency Clip Low: %f\n", osc1Freq);
		osc1Freq = 8;
	}
	else if (osc1Freq < 0.05) {
		osc1Freq = 0.05;
	}
	else if (osc1Freq != osc1Freq) {
		WriteDebug("OSC 1 Frequency Error: %f\n", osc1Freq);
		osc1Freq = 8;
	}
	double crossfade_delta = 0.02;
	// Common Elements
	double osc1_wave_filtered = properties->osc1_wave_with_cv_value/10;
	double osc1FreqFiltered = osc1FreqPole->tick(properties->system_sample_rate, osc1Freq, 0.9);
	if (properties->osc1_octave > 2) {
		osc1_wave_filtered = osc1WavePole->tick(properties->system_sample_rate, osc1_wave_filtered, 0.999);
	}
	double osc1_wave = 0.95*osc1_wave_filtered;
	double wave_shape_skewed;
	double middle = 1.0/3.0;
	if (osc1_wave > middle) {
		wave_shape_skewed = (0.5/(1.0 - middle))*(osc1_wave - middle) + 0.5;
	}
	else {
		wave_shape_skewed = (0.5/middle)*osc1_wave;
	}
	double osc_shared_saw;
	if (properties->two_one_sync == TWO_ONE_SYNC_ON) {
		osc2_tick(fm_signal);
		if (osc2Saw->sync) {
			while (!osc1Saw->sync) {
				if (properties->osc1_mode == OSC1_MODE_LO) {
					// low frequency
					osc_shared_saw = osc1Saw->tick(properties->system_sample_rate, 1, osc1FreqFiltered);
				}
				else {
					// high frequency
					osc_shared_saw = osc1Saw->tick(properties->system_sample_rate, octaveN[properties->osc1_octave], osc1FreqFiltered);
				}
				osc1Buffer->pushSample(osc_shared_saw);
				osc1Buffer->popSample();
			}
		}
	}
	if (properties->osc1_mode == OSC1_MODE_LO) {
		// low frequency
		osc_shared_saw = osc1Saw->tick(properties->system_sample_rate, 1, osc1FreqFiltered);
	}
	else {
		// high frequency
		osc_shared_saw = osc1Saw->tick(properties->system_sample_rate, octaveN[properties->osc1_octave], osc1FreqFiltered);
	}
	osc1Buffer->pushSample(osc_shared_saw);
	osc1Buffer->popSample();
	
	double oscillator_tri_thru_mid = 0.0;
	if (osc1_wave < (middle + crossfade_delta)) {
		// Oscillator Waveform: Left Half of Wave Knob
		double osc_duty_tri = my_fmax(0.0, my_fmin(1.0, 1.0 - 2.0*wave_shape_skewed)); // tri-saw duty
		double osc_shared_tri;
		if (properties->osc1_mode == OSC1_MODE_LO) {
			// low frequency
			osc_shared_tri = 1.4*sqrt(osc_duty_tri)*osc1Tri->tick(properties->system_sample_rate, (1-osc_duty_tri), osc1FreqFiltered, osc1Saw->sync);
		}
		else {
			// high frequency
			double dd2 = 0.5*osc_duty_tri*properties->system_sample_rate/osc1FreqFiltered;
			double osc_shared_pwm_half_duty = -1.0*(0.5*osc_duty_tri - 0.5) + 0.5*osc_shared_saw - 0.5*osc1Buffer->delayed(dd2);
			osc_shared_tri = 0.05*osc1FreqFiltered*osc1TriPole->tick(properties->system_sample_rate, osc_shared_pwm_half_duty, 0.995) - 0.025*osc1FreqFiltered*(1-osc_duty_tri);
		}

		double osc_tri_tri       = 0.62*osc_duty_tri*osc_shared_tri;                       // Traingle wave at half duty cycle
		double osc_tri_saw       = 1.2*(1.0 - osc_duty_tri)*osc_shared_saw;                // ramp slope increases as waveform transitions from triangle to saw
		double osc_tri_main      = osc_tri_tri + osc_tri_saw;                              // Triangle and saw ramp
		double osc_tri_pre_gain  = 1.4 - 0.8*my_fabs(osc_duty_tri - 0.5);                  // gain of main elements
		double osc_tri_scaled    = osc_tri_pre_gain*osc_tri_main;                          // scale pre capacitor
		double osc_tri_post_gain = 1.0 - 0.4*(1 - osc_duty_tri);                           // gain after smoothing
		// Tri through Saw Output
		oscillator_tri_thru_mid = osc_tri_post_gain*osc_tri_scaled;
	}

	double oscillator_mid_thru_pwm = 0.0;
	if (osc1_wave > (middle - crossfade_delta)) {
		// Oscillator Waveform: Right Half of Wave Knob
		double osc_duty_pwm = my_fmax(0.0, my_fmin(1.0, (1.0 - wave_shape_skewed)*2.0)); // saw-pwm duty
		double dd1 = osc_duty_pwm*properties->system_sample_rate/osc1FreqFiltered;
		double osc_shared_pwm;
		if (properties->osc1_mode == OSC1_MODE_LO) {
			// low frequency
			osc_shared_pwm = 0.55*osc1Pwm->tick(properties->system_sample_rate, osc_duty_pwm, osc1FreqFiltered, osc1Saw->sync);
		}
		else {
			osc_shared_pwm = -1.0*(osc_duty_pwm - 0.5) + 0.5*osc_shared_saw - 0.5*osc1Buffer->delayed(dd1);
		}
    
		double osc_pwm_saw         = 0.3*osc_duty_pwm*osc_duty_pwm*osc_shared_saw;           // ramp slope increases as waveform transitions from pwm to saw
		double osc_pwm_pulse_gain  = 0.39 - my_fmax(0, osc_duty_pwm - 0.78);				 // PWM gain
		double osc_pwm_pulse       = osc_pwm_pulse_gain*(osc_shared_pwm + 0.4);              // PWM pulse
		double osc_pwm_main        = osc_pwm_saw + osc_pwm_pulse;                            // Saw ramp and PWM
		double osc_pwm_pre_gain    = 3.3*(1.0 - 0.3*osc_duty_pwm);                           // gain of main elements
		double osc_pwm_scaled      = osc_pwm_pre_gain*osc_pwm_main;                          // scale pre capacitor     
		double osc_pwm_post_gain   = 0.75 + 0.36*osc_duty_pwm;
		double osc_pwm_bias		   = my_fmin(0.06, 3.0*0.2185 - 2.0*0.871*sqrt(1 - osc_duty_pwm));
		// Saw through PWM Output
		oscillator_mid_thru_pwm = osc_pwm_post_gain*osc_pwm_scaled + 0.6*osc_pwm_pulse + osc_pwm_bias;
	}
	
	double mix;
	if (osc1_wave > middle) {
		mix = oscillator_mid_thru_pwm;
	}
	else {
		mix = oscillator_tri_thru_mid;
	}
	if (osc1_wave > (middle - crossfade_delta) && osc1_wave < (middle + crossfade_delta)) {
		double cross_fader = (osc1_wave - (middle - crossfade_delta))/(2*crossfade_delta);
		mix = (1-cross_fader)*oscillator_tri_thru_mid + cross_fader*oscillator_mid_thru_pwm;
	}
	osc1Output = mix;
	osc1Ticked  = true;
	return osc1Output;
}

inline double voice_t::osc2_tick(double fm_signal) {
	if (osc2Ticked) {
		return osc2Output;
	}
	if (properties->audio_in_fm_connected) {
		osc2Freq += 1.0*properties->audio_in_fm_trim*osc2Freq*fm_signal;
	}
	if (osc2Freq > 15000) {
		//WriteDebug("OSC 2 Frequency Clip High: %f\n", osc2Freq);
		osc2Freq = 15000;
	}
	else if (osc2Freq < 8 && properties->osc2_mode == OSC2_MODE_HI) {
		//WriteDebug("OSC 2 Frequency Clip Low: %f\n", osc2Freq);
		osc2Freq = 8;
	}
	else if (osc2Freq < 0.05) {
		osc2Freq = 0.05;
	}
	else if (osc2Freq != osc2Freq) {
		WriteDebug("OSC 2 Frequency Error: %f\n", osc2Freq);
		osc2Freq = 8;
	}
	double crossfade_delta = 0.02;
	// Common Elements
	double osc2_wave_filtered = properties->osc2_wave_with_cv_value/10;
	double osc2FreqFiltered = osc2FreqPole->tick(properties->system_sample_rate, osc2Freq, 0.9);
	if (properties->osc2_octave > 2) {
		osc2_wave_filtered = osc2WavePole->tick(properties->system_sample_rate, osc2_wave_filtered, 0.999);
	}
	double osc2_wave = 0.95*osc2_wave_filtered;
	double wave_shape_skewed;
	double middle = 1.0/3.0;
	if (osc2_wave > middle) {
		wave_shape_skewed = (0.5/(1.0 - middle))*(osc2_wave - middle) + 0.5;
	}
	else {
		wave_shape_skewed = (0.5/middle)*osc2_wave;
	}
	double osc_shared_saw;
	if (properties->osc2_mode == OSC2_MODE_LO) {
		// low frequency
		osc_shared_saw = osc2Saw->tick(properties->system_sample_rate, 1, osc2FreqFiltered);
	}
	else {
		// high frequency
		osc_shared_saw = osc2Saw->tick(properties->system_sample_rate, octaveN[properties->osc2_octave], osc2FreqFiltered);
	}
	osc2Buffer->pushSample(osc_shared_saw);
	osc2Buffer->popSample();

	double oscillator_tri_thru_mid = 0.0;
	if (osc2_wave < (middle + crossfade_delta)) {
		// Oscillator Waveform: Left Half of Wave Knob
		double osc_duty_tri = my_fmax(0.0, my_fmin(1.0, 1.0 - 2.0*wave_shape_skewed)); // tri-saw duty
		double osc_shared_tri;
		if (properties->osc2_mode == OSC2_MODE_LO) {
			// low frequency
			osc_shared_tri = 1.4*sqrt(osc_duty_tri)*osc2Tri->tick(properties->system_sample_rate, (1-osc_duty_tri), osc2FreqFiltered, osc2Saw->sync);
		}
		else {
			// high frequency
			double dd2 = 0.5*osc_duty_tri*properties->system_sample_rate/osc2FreqFiltered;
			double osc_shared_pwm_half_duty = -1.0*(0.5*osc_duty_tri - 0.5) + 0.5*osc_shared_saw - 0.5*osc2Buffer->delayed(dd2);
			osc_shared_tri = 0.05*osc2FreqFiltered*osc2TriPole->tick(properties->system_sample_rate, osc_shared_pwm_half_duty, 0.995) - 0.025*osc2FreqFiltered*(1-osc_duty_tri);
		}

		double osc_tri_tri       = 0.62*osc_duty_tri*osc_shared_tri;                       // Traingle wave at half duty cycle
		double osc_tri_saw       = 1.2*(1.0 - osc_duty_tri)*osc_shared_saw;                // ramp slope increases as waveform transitions from triangle to saw
		double osc_tri_main      = osc_tri_tri + osc_tri_saw;                              // Triangle and saw ramp
		double osc_tri_pre_gain  = 1.4 - 0.8*my_fabs(osc_duty_tri - 0.5);                  // gain of main elements
		double osc_tri_scaled    = osc_tri_pre_gain*osc_tri_main;                          // scale pre capacitor
		double osc_tri_post_gain = 1.0 - 0.4*(1 - osc_duty_tri);                           // gain after smoothing
		// Tri through Saw Output
		oscillator_tri_thru_mid = osc_tri_post_gain*osc_tri_scaled;
	}

	double oscillator_mid_thru_pwm = 0.0;
	if (osc2_wave > (middle - crossfade_delta)) {
		// Oscillator Waveform: Right Half of Wave Knob
		double osc_duty_pwm = my_fmax(0.0, my_fmin(1.0, (1.0 - wave_shape_skewed)*2.0)); // saw-pwm duty
		double dd1 = osc_duty_pwm*properties->system_sample_rate/osc2FreqFiltered;
		double osc_shared_pwm;
		if (properties->osc2_mode == OSC2_MODE_LO) {
			// low frequency
			osc_shared_pwm = 0.55*osc2Pwm->tick(properties->system_sample_rate, osc_duty_pwm, osc2FreqFiltered, osc2Saw->sync);
		}
		else {
			osc_shared_pwm = -1.0*(osc_duty_pwm - 0.5) + 0.5*osc_shared_saw - 0.5*osc2Buffer->delayed(dd1);
		}

		double osc_pwm_saw         = 0.3*osc_duty_pwm*osc_duty_pwm*osc_shared_saw;           // ramp slope increases as waveform transitions from pwm to saw
		double osc_pwm_pulse_gain  = 0.39 - my_fmax(0, osc_duty_pwm - 0.78);			     // PWM gain
		double osc_pwm_pulse       = osc_pwm_pulse_gain*(osc_shared_pwm + 0.4);              // PWM pulse
		double osc_pwm_main        = osc_pwm_saw + osc_pwm_pulse;                            // Saw ramp and PWM
		double osc_pwm_pre_gain    = 3.3*(1.0 - 0.3*osc_duty_pwm);                           // gain of main elements
		double osc_pwm_scaled      = osc_pwm_pre_gain*osc_pwm_main;                          // scale pre capacitor     
		double osc_pwm_post_gain   = 0.75 + 0.36*osc_duty_pwm;
		double osc_pwm_bias		   = my_fmin(0.06, 3.0*0.2185 - 2.0*0.871*sqrt(1 - osc_duty_pwm));
		// Saw through PWM Output
		oscillator_mid_thru_pwm = osc_pwm_post_gain*osc_pwm_scaled + 0.6*osc_pwm_pulse + osc_pwm_bias;
	}

	double mix;
	if (osc2_wave > middle) {
		mix = oscillator_mid_thru_pwm;
	}
	else {
		mix = oscillator_tri_thru_mid;
	}
	if (osc2_wave > (middle - crossfade_delta) && osc2_wave < (middle + crossfade_delta)) {
		double cross_fader = (osc2_wave - (middle - crossfade_delta))/(2*crossfade_delta);
		mix = (1-cross_fader)*oscillator_tri_thru_mid + cross_fader*oscillator_mid_thru_pwm;
	}
	osc2Output = mix;
	osc2Ticked = true;
	return osc2Output;
}

static double synced_frequency(double tempo, int knob_value) { 
	double freq = tempo/60/4;
	switch (knob_value) {
		case OSC1_FREQ_SYNCED_16_4 : 
			freq /= 16.0/4;
			break;
		case OSC1_FREQ_SYNCED_12_4 :
			freq /= 12.0/4;
			break;
		case OSC1_FREQ_SYNCED_8_4 :
			freq /= 8.0/4;
			break;
		case OSC1_FREQ_SYNCED_7_4 :
			freq /= 7.0/4;
			break;
		case OSC1_FREQ_SYNCED_3_2 :
			freq /= 3.0/2;
			break;
		case OSC1_FREQ_SYNCED_5_4 :
			freq /= 5.0/4;
			break;
		case OSC1_FREQ_SYNCED_4_4 :
			freq /= 4.0/4;
			break;
		case OSC1_FREQ_SYNCED_3_4 :
			freq /= 3.0/4;
			break;
		case OSC1_FREQ_SYNCED_1_2 :
			freq /= 1.0/2;
			break;
		case OSC1_FREQ_SYNCED_3_8 :
			freq /= 3.0/8;
			break;
		case OSC1_FREQ_SYNCED_1_4 :
			freq /= 1.0/4;
			break;
		case OSC1_FREQ_SYNCED_3_16 :
			freq /= 3.0/16;	
			break;
		case OSC1_FREQ_SYNCED_1_8T :
			freq /= 1.0/6;	
			break;
		case OSC1_FREQ_SYNCED_1_8 :
			freq /= 1.0/8;	
			break;
		case OSC1_FREQ_SYNCED_1_16T :
			freq /= 1.0/12;	
			break;
		case OSC1_FREQ_SYNCED_1_16 :
			freq /= 1.0/16;	
			break;
		case OSC1_FREQ_SYNCED_1_32T :
			freq /= 1.0/24;	
			break;
		case OSC1_FREQ_SYNCED_1_32 :
			freq /= 1.0/32;	
			break;
		case OSC1_FREQ_SYNCED_1_64T :
			freq /= 1.0/48;	
			break;
		case OSC1_FREQ_SYNCED_1_64 :
			freq /= 1.0/64;	
			break;
		case OSC1_FREQ_SYNCED_1_128 :
			freq /= 1.0/128;	
			break;
	}
	return freq;
}

inline void voice_t::update_freqs(int midi_num, double fine_tune, double pitch_bend) {
	bool osc1FreqSet = false;
	bool osc2FreqSet = false;
	double glide = 0.1*exp(-0.65*properties->glide_rate_value);
	double diff = my_fabs(midi_num - midiNumGlide);
	double incr;
	if (diff < glide) {
		incr = diff;
	}
	else {
		incr = glide;
	}
	if (midiNumGlide < midi_num) {
		midiNumGlide += incr;
	}
	else {
		midiNumGlide -= incr;
	}
	// Stretch
	double stretchDiff = (midiNumGlide - 72);
	double osc1Note = 72 + stretchDiff*properties->osc_stretch_value;
	double osc2Note = 72 + stretchDiff*properties->osc_stretch_value;
	// Octave
	osc1Note += 12*(properties->osc1_octave - 3);
	osc2Note += 12*(properties->osc2_octave - 3);
	// Output Fine Tune
	osc1Note += fine_tune;
	osc2Note += fine_tune;
	// Pitch Bend
	osc1Note += pitch_bend*(properties->pitch_range + 1);
	osc2Note += pitch_bend*(properties->pitch_range + 1);
	if (properties->cv_in_pitch_bend_connected) {
		osc1Note += properties->cv_in_pitch_bend_filtered*(properties->pitch_range + 1);
		osc2Note += properties->cv_in_pitch_bend_filtered*(properties->pitch_range + 1);
	}
	if (properties->cv_in_pitch_osc1_connected) {
		osc1Note += properties->cv_in_pitch_osc1_filtered*60;
	}
	if (properties->cv_in_pitch_osc2_connected) {
		osc2Note += properties->cv_in_pitch_osc2_filtered*60;
	}
	// Frequency Knob
	if (properties->osc1_mode == OSC1_MODE_LO) {
		if (properties->osc1_freq_sync) {
			osc1Freq = synced_frequency(properties->tempo, properties->osc1_freq_synced);
			osc1FreqSet = true;
		}
		else {
			osc1Note -= 72;
			if (properties->osc1_freq_fine) {
				if (properties->two_one_sync) {
					osc1Note += 4.3*(0.1*properties->osc1_freq_normal_value + 4.6);
				}
				else {
					osc1Note += 4.0*0.1*properties->osc1_freq_normal_value;
				}
			}
			else {
				if (properties->two_one_sync) {
					osc1Note += 4.3*(properties->osc1_freq_normal_value + 4.6);
				}
				else {
					osc1Note += 4.0*properties->osc1_freq_normal_value;
				}
			}
		}
	}
	else {
		if (properties->osc1_freq_sync) {
			if (properties->osc1_freq_fine) {
				if (properties->two_one_sync) {
					osc1Note += 4.3*(0.1*OSC1_FREQ_NORMAL_MAX*(properties->osc1_freq_synced - OSC1_FREQ_SYNCED_MAX/2)/(OSC1_FREQ_SYNCED_MAX/2.0) + 4.6);
				}
				else {
					osc1Note += 0.1*OSC1_FREQ_NORMAL_MAX*(properties->osc1_freq_synced - OSC1_FREQ_SYNCED_MAX/2)/(OSC1_FREQ_SYNCED_MAX/2.0);
				}
			}
			else {
				if (properties->two_one_sync) {
					osc1Note += 4.3*(OSC1_FREQ_NORMAL_MAX*(properties->osc1_freq_synced - OSC1_FREQ_SYNCED_MAX/2)/(OSC1_FREQ_SYNCED_MAX/2.0) + 4.6);
				}
				else {
					osc1Note += properties->osc1_freq_synced - OSC1_FREQ_SYNCED_MAX/2;
				}
			}
		}
		else {
			if (properties->osc1_freq_fine) {
				if (properties->two_one_sync) {
					osc1Note += 4.3*(0.1*properties->osc1_freq_normal_value + 4.6);
				}
				else {
					osc1Note += 0.1*properties->osc1_freq_normal_value;
				}
			}
			else {
				if (properties->two_one_sync) {
					osc1Note += 4.3*(properties->osc1_freq_normal_value + 4.6);
				}
				else {
					osc1Note += properties->osc1_freq_normal_value;
				}
			}
		}
	}
	if (properties->osc2_mode == OSC2_MODE_LO) {
		if (properties->osc2_freq_sync) {
			osc2Freq = synced_frequency(properties->tempo, properties->osc2_freq_synced);
			osc2FreqSet = true;
		}
		else {
			osc2Note -= 72;
			if (properties->osc2_freq_fine) {
				osc2Note += 4.0*0.1*properties->osc2_freq_normal_value;
			}
			else {
				osc2Note += 4.0*properties->osc2_freq_normal_value;
			}
		}
	}
	else {
		if (properties->osc2_freq_sync) {
			if (properties->osc2_freq_fine) {
				osc2Note += 0.1*OSC2_FREQ_NORMAL_MAX*(properties->osc2_freq_synced - OSC2_FREQ_SYNCED_MAX/2)/(OSC2_FREQ_SYNCED_MAX/2.0);
			}
			else {
				osc2Note += properties->osc2_freq_synced - OSC2_FREQ_SYNCED_MAX/2;
			}
		}
		else {
			if (properties->osc2_freq_fine) {
				osc2Note += 0.1*properties->osc2_freq_normal_value;
			}
			else {
				osc2Note += properties->osc2_freq_normal_value;
			}
		}
	}
	if (!osc1FreqSet) {
		if (osc1Note != osc1NotePrev || properties->master_tune_value != master_tune_value_prev) {
			osc1FreqPreDrift = midi_to_freq(osc1Note);
			osc1NotePrev = osc1Note;
		}
		// Random Walk
		double drift = 0.00005*(properties->drift_amount_value/127.0)*osc1Random->tick(properties->system_sample_rate, 1.0);
		if (drift >= 0.0) {
			osc1Freq = osc1FreqPreDrift*(1 + drift);
		}
		else {
			osc1Freq = osc1FreqPreDrift*(1 - drift);
		}
	}
	if (!osc2FreqSet) {
		if (osc2Note != osc2NotePrev || properties->master_tune_value != master_tune_value_prev) {
			osc2FreqPreDrift = midi_to_freq(osc2Note);
			osc2NotePrev = osc2Note;
		}
		// Random Walk
		double drift = 0.00005*(properties->drift_amount_value/127.0)*osc2Random->tick(properties->system_sample_rate, 1.1);
		if (drift >= 0.0) {
			osc2Freq = osc2FreqPreDrift*(1 + drift);
		}
		else {
			osc2Freq = osc2FreqPreDrift*(1 - drift);
		}
	}
	master_tune_value_prev = properties->master_tune_value;
	osc1Ticked = false;
	osc2Ticked = false;
}

voice_t::voice_t(data_t const *const properties_init) : 
	osc1Output(0.0), osc1Ticked(false), osc2Output(0.0), osc2Ticked(false),
	midiNumGlide(60), properties(properties_init),
	osc1NotePrev(0.0), osc2NotePrev(0.0), osc1FreqPreDrift(0.0), osc2FreqPreDrift(0.0),
	master_tune_value_prev(440.0) {
	// OSC 1
	osc1Saw = new saw_t();
	osc1Tri = new tri_t();
	osc1Pwm = new pwm_t();
	osc1Freq = 440;
	osc1Buffer = new circular_buffer_t;
	osc1TriPole = new pole_t;
	osc1FreqPole = new pole_t(880);
	osc1WavePole = new pole_t;
	osc1Random = new random_walk_t();
	// OSC 2
	osc2Saw = new saw_t();
	osc2Tri = new tri_t();
	osc2Pwm = new pwm_t();
	osc2Freq = 440;
	osc2Buffer = new circular_buffer_t;
	osc2TriPole = new pole_t;
	osc2FreqPole = new pole_t(880);
	osc2WavePole = new pole_t;
	osc2Random = new random_walk_t();
	osc2DCBlocker = new dcblocker_t();
	// Noise
	noise = new noise_t();
	classicFilter = new tf1s_t();
	noiseDCBlocker = new dcblocker_t();
}

void dsp_t::note_check(int i) {
	if (newNote->isNew && i == newNote->startIndex) {
		newNote->isNew = false;
		newNote->isOn = true;
		curNote = newNote;
	}
	else {
		if (!curNote->isOn) {
			// find a note that's on
			note_t *iter = curNote;
			do {
				if (iter->isOn) {
					if (!curNote->isOn) {
						curNote = iter;	
					}
					break;
				}
				iter = iter->prev;
			} while (iter != curNote);
		}
	}
}

inline static void note_copy(note_t *dest, note_t const *const src) {
	dest->isNew = src->isNew;
	dest->isOn = src->isOn;
	dest->midiNum = src->midiNum;
	dest->startIndex = src->startIndex;
	dest->velocity = src->velocity;
}

// --- Public ---
dsp_t::dsp_t(data_t const *const properties_init, outputs_t *const outputs_init) : 
	properties(properties_init), outputs(outputs_init), sync1_prev(0.0), sync2_prev(0.0) {
	// Voices
	for (int i = 0; i <= AUDIO_OUT_MONO; i++) {
		voices[i] = new voice_t(properties);
	}
	// Notes, doubly linked list
	for (int i = 0; i < NUM_NOTES-1; i++) {
		notes[i].isNew = false;
		notes[i].isOn = false;
		notes[i].midiNum = 60;
		notes[i].velocity = 0;
		notes[i].next = notes+i+1;
		notes[i+1].prev = notes+i;
	}
	notes[NUM_NOTES-1].isNew = false;
	notes[NUM_NOTES-1].isOn = false;
	notes[NUM_NOTES-1].midiNum = 60;
	notes[NUM_NOTES-1].velocity = 0;
	notes[NUM_NOTES-1].next = notes;
	notes[0].prev = notes+NUM_NOTES-1;
	curNote = notes;
	newNote = notes;
	polycv_receiver = new PolyCV_receiver_t;
	for (int i = 0; i <= AUDIO_OUT_MONO; i++) {
		cv_in_note_value[i] = 60;
		cv_in_gate_value[i] = 127;
	}
	cv_in_gate_connected_prev = false;
}

void dsp_t::reset(void) {

}

void dsp_t::init(dsp_t const *const prev) {
	// danger, never copy a pointer
	// copy the notes
	for (int i = 0; i < NUM_NOTES; i++) {
		note_copy(notes+i, prev->notes+i);
		if (prev->curNote == prev->notes+i) {
			curNote = notes+i;
		}
		if (prev->newNote == prev->notes+i) {
			newNote = notes+i;
		}
	}
	for (int i = 0; i <= AUDIO_OUT_MONO; i++) {
		cv_in_gate_value[i] = prev->cv_in_gate_value[i];
		cv_in_note_value[i] = prev->cv_in_note_value[i];
	}
	cv_in_gate_connected_prev = prev->cv_in_gate_connected_prev;
	polycv_receiver = prev->polycv_receiver;
}

void dsp_t::note(int startIndex, int midiNum, int velocity) {
	WriteDebug("index: %d, midiNum: %d, velocity: %d\n", startIndex, midiNum, velocity);
	if (startIndex > 63) {
		startIndex = 63;
	}
	if (velocity > 0) {
		// find an off note
		note_t *iter = curNote;
		do {
			if (!iter->isOn) {
				break;
			}
			iter = iter->next;
		} while (iter != curNote);
		newNote = iter;
		newNote->isNew = true;
		newNote->isOn = false;
		newNote->midiNum = midiNum;
		newNote->startIndex = startIndex;
		newNote->velocity = velocity;
	}
	else if (velocity == 0) {
		// turn off the correct notes
		note_t *iter = curNote;
		do {
			if (iter->midiNum == midiNum || midiNum == 0) {
				iter->isNew = false;
				iter->isOn = false;
				//WriteDebug("Turn off %d\n", midiNum);
			}
			iter = iter->prev;
		} while (iter != curNote);
	}
}

void dsp_t::transport(double play_position) {
	if (properties->osc1_mode == OSC1_MODE_LO && properties->osc1_freq_sync) {
		double osc1Freq = synced_frequency(properties->tempo, properties->osc1_freq_synced);
		double loop_time = 1/osc1Freq;
		double loop_beats = loop_time*properties->tempo/60;
		double beat = play_position/4/240/16;
		double sync1 = fmod(beat, loop_beats);
		if (sync1 < 0.005 && sync1_prev > 0.005) {
			for (int i = 0; i <= AUDIO_OUT_MONO; i++) {
				voices[i]->osc1_sync();
			}
		}
		sync1_prev = sync1;
	}
	if (properties->osc2_mode == OSC2_MODE_LO && properties->osc2_freq_sync) {
		double osc2Freq = synced_frequency(properties->tempo, properties->osc2_freq_synced);
		double loop_time = 1/osc2Freq;
		double loop_beats = loop_time*properties->tempo/60;
		double beat = play_position/4/240/16;
		double sync2 = fmod(beat, loop_beats);
		if (sync2 < 0.005 && sync2_prev > 0.005) {
			for (int i = 0; i <= AUDIO_OUT_MONO; i++) {
				voices[i]->osc2_sync();
			}
		}
		sync2_prev = sync2;
	}
}

void dsp_t::process(TJBox_AudioSample **input_buffers, TJBox_AudioSample **output_buffers, int batch_size) {
	if (properties->cv_in_gate_connected != cv_in_gate_connected_prev) {
		if (properties->cv_in_gate_connected) {
			for (int i = 0; i <= AUDIO_OUT_MONO; i++) {
				cv_in_gate_value[i] = 0;
			}
		}
		else {
			for (int i = 0; i <= AUDIO_OUT_MONO; i++) {
				cv_in_gate_value[i] = 127;
			}
		}
		cv_in_gate_connected_prev = properties->cv_in_gate_connected;
	}
	bool polygate_valid = false;
	if (properties->cv_in_gate_connected && properties->cv_in_gate_value < 0) {
		if (polycv_receiver->gate_handshake((TJBox_Float32)properties->cv_in_gate_value) == 1) {
			polygate_valid = true;
		}
	}
	else {
		polycv_receiver->reset_gate_handshake();
	}
	bool polynote_valid = false;
	if (properties->cv_in_note_connected && properties->cv_in_note_value < 0) {
		if (polycv_receiver->note_handshake((TJBox_Float32)properties->cv_in_note_value) == 1) {
			polynote_valid = true;
		}
	}
	else {
		polycv_receiver->reset_note_handshake();
	}
	if (polygate_valid && polynote_valid) {
		// PolyCV
		PolyCV_event_t my_event;
		polycv_receiver->receive_values((TJBox_Float32)properties->cv_in_note_value, (TJBox_Float32)properties->cv_in_gate_value);
		while (polycv_receiver->pop_event(&my_event)) {
			WriteDebug("receive event: %d, %d, %d\n", my_event.channel, my_event.note, my_event.gate);
			if (my_event.channel < AUDIO_OUT_MONO) {
				cv_in_note_value[my_event.channel] = my_event.note;
				cv_in_gate_value[my_event.channel] = my_event.gate;
			}
		}
	}
	else if (polynote_valid) {
		// PolyCV
		PolyCV_event_t my_event;
		polycv_receiver->receive_note_value((TJBox_Float32)properties->cv_in_note_value);
		while (polycv_receiver->pop_event(&my_event)) {
			WriteDebug("receive event: %d, %d, %d\n", my_event.channel, my_event.note, my_event.gate);
			if (my_event.channel < AUDIO_OUT_MONO) {
				cv_in_note_value[my_event.channel] = my_event.note;
			}
		}
	}
	else if (polygate_valid) {
		// PolyCV
		PolyCV_event_t my_event;
		polycv_receiver->receive_gate_value((TJBox_Float32)properties->cv_in_gate_value);
		while (polycv_receiver->pop_event(&my_event)) {
			WriteDebug("receive event: %d, %d, %d\n", my_event.channel, my_event.note, my_event.gate);
			if (my_event.channel < AUDIO_OUT_MONO) {
				cv_in_gate_value[my_event.channel] = my_event.gate;
			}
		}
	}
	if (properties->cv_in_gate_connected && properties->cv_in_gate_value >= 0) {
		cv_in_gate_value[AUDIO_OUT_MONO] = (int)(properties->cv_in_gate_value*127 + 0.5);
	}
	if (properties->cv_in_note_connected && properties->cv_in_note_value >= 0) {
		cv_in_note_value[AUDIO_OUT_MONO] = (int)(properties->cv_in_note_value*127.0 + 0.5);
	}
	for (int i = 0; i < batch_size; i++) {
		((data_t *const)properties)->tick(4);
		note_check(i);
		double osc1_volume = properties->osc1_volume_filtered*properties->osc1_volume_filtered*properties->osc1_volume_filtered;
		double osc2_volume = properties->osc2_volume_filtered*properties->osc2_volume_filtered*properties->osc2_volume_filtered;
		double noise_volume = properties->noise_volume_filtered*properties->noise_volume_filtered*properties->noise_volume_filtered;
		// Voice 1
		output_buffers[0][i] = 0.0;
		if (cv_in_gate_value[0] > 0 && (properties->audio_out_1_connected || properties->cv_out_1_connected)) {
			voices[0]->update_freqs(cv_in_note_value[0], properties->audio_out_1_tuning_value, 0.0);
			if (properties->osc1_output == OSC1_OUTPUT_ON) {
				output_buffers[0][i] = (TJBox_AudioSample)(osc1_volume*voices[0]->osc1_tick(input_buffers[AUDIO_IN_FM][i]));
			}
			if (properties->osc2_output == OSC2_OUTPUT_ON) {
				output_buffers[0][i] += (TJBox_AudioSample)(osc2_volume*voices[0]->osc2_tick(input_buffers[AUDIO_IN_FM][i]));
			}
			if (properties->noise_output == NOISE_OUTPUT_ON) {
				output_buffers[0][i] += (TJBox_AudioSample)(noise_volume*voices[0]->noise_tick());
			}
			output_buffers[0][i] *= (TJBox_AudioSample)(cv_in_gate_value[0]/127.0);
		}
		// Voice 2
		output_buffers[1][i] = 0.0;
		if (cv_in_gate_value[1] > 0 && (properties->audio_out_2_connected || properties->cv_out_2_connected)) {
			voices[1]->update_freqs(cv_in_note_value[1], properties->audio_out_2_tuning_value, 0.0);
			if (properties->osc1_output == OSC1_OUTPUT_ON) {
				output_buffers[1][i] = (TJBox_AudioSample)(osc1_volume*voices[1]->osc1_tick(input_buffers[AUDIO_IN_FM][i]));
			}
			if (properties->osc2_output == OSC2_OUTPUT_ON) {
				output_buffers[1][i] += (TJBox_AudioSample)(osc2_volume*voices[1]->osc2_tick(input_buffers[AUDIO_IN_FM][i]));
			}
			if (properties->noise_output == NOISE_OUTPUT_ON) {
				output_buffers[1][i] += (TJBox_AudioSample)(noise_volume*voices[1]->noise_tick());
			}
			output_buffers[1][i] *= (TJBox_AudioSample)(cv_in_gate_value[1]/127.0);
		}
		// Voice 3
		output_buffers[2][i] = 0.0;
		if (cv_in_gate_value[2] > 0 && (properties->audio_out_3_connected || properties->cv_out_3_connected)) {
			voices[2]->update_freqs(cv_in_note_value[2], properties->audio_out_3_tuning_value, 0.0);
			if (properties->osc1_output == OSC1_OUTPUT_ON) {
				output_buffers[2][i] = (TJBox_AudioSample)(osc1_volume*voices[2]->osc1_tick(input_buffers[AUDIO_IN_FM][i]));
			}
			if (properties->osc2_output == OSC2_OUTPUT_ON) {
				output_buffers[2][i] += (TJBox_AudioSample)(osc2_volume*voices[2]->osc2_tick(input_buffers[AUDIO_IN_FM][i]));
			}
			if (properties->noise_output == NOISE_OUTPUT_ON) {
				output_buffers[2][i] += (TJBox_AudioSample)(noise_volume*voices[2]->noise_tick());
			}
			output_buffers[2][i] *= (TJBox_AudioSample)(cv_in_gate_value[2]/127.0);
		}
		// Voice 4
		output_buffers[3][i] = 0.0;
		if (cv_in_gate_value[3] > 0 && (properties->audio_out_4_connected || properties->cv_out_4_connected)) {
			voices[3]->update_freqs(cv_in_note_value[3], properties->audio_out_4_tuning_value, 0.0);
			if (properties->osc1_output == OSC1_OUTPUT_ON) {
				output_buffers[3][i] = (TJBox_AudioSample)(osc1_volume*voices[3]->osc1_tick(input_buffers[AUDIO_IN_FM][i]));
			}
			if (properties->osc2_output == OSC2_OUTPUT_ON) {
				output_buffers[3][i] += (TJBox_AudioSample)(osc2_volume*voices[3]->osc2_tick(input_buffers[AUDIO_IN_FM][i]));
			}
			if (properties->noise_output == NOISE_OUTPUT_ON) {
				output_buffers[3][i] += (TJBox_AudioSample)(noise_volume*voices[3]->noise_tick());
			}
			output_buffers[3][i] *= (TJBox_AudioSample)(cv_in_gate_value[3]/127.0);
		}
		// Voice 5
		output_buffers[4][i] = 0.0;
		if (cv_in_gate_value[4] > 0 && (properties->audio_out_5_connected || properties->cv_out_5_connected)) {
			voices[4]->update_freqs(cv_in_note_value[4], properties->audio_out_5_tuning_value, 0.0);
			if (properties->osc1_output == OSC1_OUTPUT_ON) {
				output_buffers[4][i] = (TJBox_AudioSample)(osc1_volume*voices[4]->osc1_tick(input_buffers[AUDIO_IN_FM][i]));
			}
			if (properties->osc2_output == OSC2_OUTPUT_ON) {
				output_buffers[4][i] += (TJBox_AudioSample)(osc2_volume*voices[4]->osc2_tick(input_buffers[AUDIO_IN_FM][i]));
			}
			if (properties->noise_output == NOISE_OUTPUT_ON) {
				output_buffers[4][i] += (TJBox_AudioSample)(noise_volume*voices[4]->noise_tick());
			}
			output_buffers[4][i] *= (TJBox_AudioSample)(cv_in_gate_value[4]/127.0);
		}
		// Voice 6
		output_buffers[5][i] = 0.0;
		if (cv_in_gate_value[5] > 0 && (properties->audio_out_6_connected || properties->cv_out_6_connected)) {
			voices[5]->update_freqs(cv_in_note_value[5], properties->audio_out_6_tuning_value, 0.0);
			if (properties->osc1_output == OSC1_OUTPUT_ON) {
				output_buffers[5][i] = (TJBox_AudioSample)(osc1_volume*voices[5]->osc1_tick(input_buffers[AUDIO_IN_FM][i]));
			}
			if (properties->osc2_output == OSC2_OUTPUT_ON) {
				output_buffers[5][i] += (TJBox_AudioSample)(osc2_volume*voices[5]->osc2_tick(input_buffers[AUDIO_IN_FM][i]));
			}
			if (properties->noise_output == NOISE_OUTPUT_ON) {
				output_buffers[5][i] += (TJBox_AudioSample)(noise_volume*voices[5]->noise_tick());
			}
			output_buffers[5][i] *= (TJBox_AudioSample)(cv_in_gate_value[5]/127.0);
		}
		// Voice 7
		output_buffers[6][i] = 0.0;
		if (cv_in_gate_value[6] > 0 && (properties->audio_out_7_connected || properties->cv_out_7_connected)) {
			voices[6]->update_freqs(cv_in_note_value[6], properties->audio_out_7_tuning_value, 0.0);
			if (properties->osc1_output == OSC1_OUTPUT_ON) {
				output_buffers[6][i] = (TJBox_AudioSample)(osc1_volume*voices[6]->osc1_tick(input_buffers[AUDIO_IN_FM][i]));
			}	
			if (properties->osc2_output == OSC2_OUTPUT_ON) {
				output_buffers[6][i] += (TJBox_AudioSample)(osc2_volume*voices[6]->osc2_tick(input_buffers[AUDIO_IN_FM][i]));
			}
			if (properties->noise_output == NOISE_OUTPUT_ON) {
				output_buffers[6][i] += (TJBox_AudioSample)(noise_volume*voices[6]->noise_tick());
			}
			output_buffers[6][i] *= (TJBox_AudioSample)(cv_in_gate_value[6]/127.0);
		}
		// Voice 8
		output_buffers[7][i] = 0.0;
		if (cv_in_gate_value[7] > 0 && (properties->audio_out_8_connected || properties->cv_out_8_connected)) {
			voices[7]->update_freqs(cv_in_note_value[7], properties->audio_out_8_tuning_value, 0.0);
			if (properties->osc1_output == OSC1_OUTPUT_ON) {
				output_buffers[7][i] = (TJBox_AudioSample)(osc1_volume*voices[7]->osc1_tick(input_buffers[AUDIO_IN_FM][i]));
			}
			if (properties->osc2_output == OSC2_OUTPUT_ON) {
				output_buffers[7][i] += (TJBox_AudioSample)(osc2_volume*voices[7]->osc2_tick(input_buffers[AUDIO_IN_FM][i]));
			}
			if (properties->noise_output == NOISE_OUTPUT_ON) {
				output_buffers[7][i] += (TJBox_AudioSample)(noise_volume*voices[7]->noise_tick());
			}
			output_buffers[7][i] *= (TJBox_AudioSample)(cv_in_gate_value[7]/127.0);
		}
		// Voice Mono
		output_buffers[8][i] = 0.0;
		if ((curNote->isOn || cv_in_gate_value[8] > 0) && (properties->audio_out_mono_connected || properties->cv_out_mono_connected)) {
			if (curNote->isOn) {
				cv_in_note_value[AUDIO_OUT_MONO] = curNote->midiNum;
				cv_in_gate_value[AUDIO_OUT_MONO] = 127;
			}
			voices[8]->update_freqs(cv_in_note_value[AUDIO_OUT_MONO], 0.0, 2*(properties->pitch_bend_filtered - 0.5));
			if (properties->osc1_output == OSC1_OUTPUT_ON) {
				output_buffers[8][i] = (TJBox_AudioSample)(osc1_volume*voices[8]->osc1_tick(input_buffers[AUDIO_IN_FM][i]));
			}
			if (properties->osc2_output == OSC2_OUTPUT_ON) {
				output_buffers[8][i] += (TJBox_AudioSample)(osc2_volume*voices[8]->osc2_tick(input_buffers[AUDIO_IN_FM][i]));
			}
			if (properties->noise_output == NOISE_OUTPUT_ON) {
				output_buffers[8][i] += (TJBox_AudioSample)(noise_volume*voices[8]->noise_tick());
			}
			output_buffers[8][i] *= (TJBox_AudioSample)(cv_in_gate_value[AUDIO_OUT_MONO]/127.0);
		}
	}
	if (properties->polarity == POLARITY_BIPOLAR) {
		if (properties->cv_out_1_connected) {
			outputs->cv_out_1 = output_buffers[0][0];
		}
		if (properties->cv_out_2_connected) {
			outputs->cv_out_2 = output_buffers[1][0];
		}
		if (properties->cv_out_3_connected) {
			outputs->cv_out_3 = output_buffers[2][0];
		}
		if (properties->cv_out_4_connected) {
			outputs->cv_out_4 = output_buffers[3][0];
		}
		if (properties->cv_out_5_connected) {
			outputs->cv_out_5 = output_buffers[4][0];
		}
		if (properties->cv_out_6_connected) {
			outputs->cv_out_6 = output_buffers[5][0];
		}
		if (properties->cv_out_7_connected) {
			outputs->cv_out_7 = output_buffers[6][0];
		}
		if (properties->cv_out_8_connected) {
			outputs->cv_out_8 = output_buffers[7][0];
		}
		if (properties->cv_out_mono_connected) {
			outputs->cv_out_mono = output_buffers[8][0];
		}
	}
	else {
		double osc1_volume = properties->osc1_output*properties->osc1_volume_filtered*properties->osc1_volume_filtered*properties->osc1_volume_filtered;
		double osc2_volume = properties->osc2_output*properties->osc2_volume_filtered*properties->osc2_volume_filtered*properties->osc2_volume_filtered;
		double noise_volume = properties->noise_output*properties->noise_volume_filtered*properties->noise_volume_filtered*properties->noise_volume_filtered;
		if (properties->cv_out_1_connected) {
			outputs->cv_out_1 = 0.5*(osc1_volume + osc2_volume + noise_volume + output_buffers[0][0]);
		}
		if (properties->cv_out_2_connected) {
			outputs->cv_out_2 = 0.5*(osc1_volume + osc2_volume + noise_volume + output_buffers[1][0]);
		}
		if (properties->cv_out_3_connected) {
			outputs->cv_out_3 = 0.5*(osc1_volume + osc2_volume + noise_volume + output_buffers[2][0]);
		}
		if (properties->cv_out_4_connected) {
			outputs->cv_out_4 = 0.5*(osc1_volume + osc2_volume + noise_volume + output_buffers[3][0]);
		}
		if (properties->cv_out_5_connected) {
			outputs->cv_out_5 = 0.5*(osc1_volume + osc2_volume + noise_volume + output_buffers[4][0]);
		}
		if (properties->cv_out_6_connected) {
			outputs->cv_out_6 = 0.5*(osc1_volume + osc2_volume + noise_volume + output_buffers[5][0]);
		}
		if (properties->cv_out_7_connected) {
			outputs->cv_out_7 = 0.5*(osc1_volume + osc2_volume + noise_volume + output_buffers[6][0]);
		}
		if (properties->cv_out_8_connected) {
			outputs->cv_out_8 = 0.5*(osc1_volume + osc2_volume + noise_volume + output_buffers[7][0]);
		}
		if (properties->cv_out_mono_connected) {
			outputs->cv_out_mono = 0.5*(osc1_volume + osc2_volume + noise_volume + output_buffers[8][0]);
		}
	}
	if (properties->cv_out_gate_thru_connected) {
		outputs->cv_out_gate_thru = properties->cv_in_gate_value;
	}
	else {
		outputs->cv_out_gate_thru = 0;
	}
	if (properties->cv_out_note_thru_connected) {
		outputs->cv_out_note_thru = properties->cv_in_note_value;
	}
	else {
		outputs->cv_out_note_thru = 0;
	}
	outputs->osc1_led = 10*properties->osc1_output;
	outputs->osc2_led = 10*properties->osc2_output;
	outputs->noise_led = 10*properties->noise_output;
}

