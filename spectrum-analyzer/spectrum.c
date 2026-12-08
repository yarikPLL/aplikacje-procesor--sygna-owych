#include <math.h>

#include "spectrum.h"
#include "fft.h"

float signal_time[FFT_SIZE];
float spectrum_mag[NUM_BINS];

volatile float peak_bin = 0.0f;
volatile float peak_hz  = 0.0f;

static float twiddles[FFT_SIZE];        /* FFT_SIZE/2 complex factors */
static float work[2 * FFT_SIZE];        /* interleaved re/im work buffer */

void spectrum_init(void)
{
    tw_genr2fft(twiddles, FFT_SIZE);
    bit_rev(twiddles, FFT_SIZE / 2);
}

void spectrum_process(const int16_t *samples)
{
    int k, k_max;

    for (k = 0; k < FFT_SIZE; k++) {
        signal_time[k] = (float)samples[k];
        work[2 * k]     = signal_time[k];   /* real input, zero imaginary */
        work[2 * k + 1] = 0.0f;
    }

    DSPF_sp_cfftr2_dit(work, twiddles, FFT_SIZE);
    bit_rev(work, FFT_SIZE);                /* output back to natural order */

    for (k = 0; k < NUM_BINS; k++) {
        float re = work[2 * k];
        float im = work[2 * k + 1];
        spectrum_mag[k] = sqrtf(re * re + im * im);
    }

    /* Spectrum maximum; bins 0-2 skipped to ignore the DC component. */
    k_max = 3;
    for (k = 4; k < NUM_BINS - 1; k++) {
        if (spectrum_mag[k] > spectrum_mag[k_max]) {
            k_max = k;
        }
    }
    peak_bin = (float)k_max;
    peak_hz  = k_max * BIN_WIDTH_HZ;
}
