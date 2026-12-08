#ifndef SPECTRUM_H_
#define SPECTRUM_H_

#include <stdint.h>

/*
 * Spectrum analysis of the captured audio block (lab 3-4):
 * FFT of the input signal with the DSPLIB routine DSPF_sp_cfftr2_dit
 * and the amplitude spectrum for the CCS graph windows.
 *
 * Planned extensions (lab 5-7): time windows, zero padding, IpDFT.
 */

/* ---- analysis parameters ------------------------------------------------ */

#define FFT_SIZE       1024                       /* samples per block (2^r) */
#define NUM_BINS       (FFT_SIZE / 2)             /* displayed spectrum bins */

/* Codec sample rate; verify with a known generator frequency and adjust
 * if the codec is clocked differently. */
#define SAMPLE_RATE_HZ 48000.0f
#define BIN_WIDTH_HZ   (SAMPLE_RATE_HZ / FFT_SIZE)

/* ---- outputs for the CCS Graph / Watch windows -------------------------- */

/* Graph: time-domain input signal, left channel [LSB].
 * (View -> Graph -> Single Time: float, length FFT_SIZE) */
extern float signal_time[FFT_SIZE];

/* Graph: amplitude spectrum |F(k)| of the raw (rectangular-window) signal.
 * No 1/N scaling — directly comparable with the built-in CCS graph
 * View -> Graph -> FFT Magnitude of signal_time. */
extern float spectrum_mag[NUM_BINS];

/* Watch: position of the spectrum maximum, for a quick check against the
 * signal generator setting. */
extern volatile float peak_bin;      /* bin number of the maximum */
extern volatile float peak_hz;       /* the same converted to Hz   */

/* Generate the twiddle factors; call once before spectrum_process(). */
void spectrum_init(void);

/* Analyse one block of FFT_SIZE samples captured from the ADC. */
void spectrum_process(const int16_t *samples);

#endif /* SPECTRUM_H_ */
