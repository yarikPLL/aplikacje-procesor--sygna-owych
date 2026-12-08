#ifndef FFT_H_
#define FFT_H_

/*
 * Single-precision radix-2 complex FFT for the C66x DSP.
 *
 * DSPF_sp_cfftr2_dit is the reference C implementation from the TI DSPLIB
 * (see SPRU657B); tw_genr2fft and bit_rev come from the accompanying
 * utility.c. The routines keep their original TI names but are repackaged
 * as a regular compilation unit (the original files declared them static,
 * which forced #include-ing .c files).
 *
 * Usage for an N-point FFT (N = power of two, N >= 4):
 *
 *   float tw[N];                   // N/2 complex twiddle factors
 *   tw_genr2fft(tw, N);            // generate them ...
 *   bit_rev(tw, N / 2);            // ... in bit-reversed order (once)
 *
 *   DSPF_sp_cfftr2_dit(x, tw, N);  // x: N complex values (2N floats),
 *   bit_rev(x, N);                 // input in natural order, output
 *                                  // bit-reversed -> reorder afterwards
 */

/* In-place decimation-in-time radix-2 FFT.
 * x: N complex input samples in natural order (interleaved re, im),
 *    on return: spectrum in bit-reversed order,
 * w: N/2 complex twiddle factors in bit-reversed order,
 * n: FFT length in complex samples (power of two). */
void DSPF_sp_cfftr2_dit(float *x, const float *w, int n);

/* Generate n/2 complex twiddle factors W_n^k = e^(-j*2*pi*k/n) for an
 * n-point forward FFT (stored as cos, +sin pairs; the butterfly applies
 * the conjugation). Follow with bit_rev(w, n/2). */
void tw_genr2fft(float *w, int n);

/* Reorder n complex values (2n floats) in place into bit-reversed order. */
void bit_rev(float *x, int n);

#endif /* FFT_H_ */
