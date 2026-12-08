/*
 * Radix-2 DIT complex FFT and helpers.
 *
 * Adapted from Texas Instruments DSPLIB example sources
 * (DSPF_sp_cfftr2_dit reference C code and utility.c):
 *   Copyright (c) 2002-2003 Texas Instruments, Incorporated.
 * Changes: functions made external (were static), twiddle/loop index
 * types widened to int, no algorithmic modifications.
 */
#include <math.h>

#include "fft.h"

void DSPF_sp_cfftr2_dit(float *x, const float *w, int n)
{
    int n2, ie, ia, i, j, k, m;
    float rtemp, itemp, c, s;

    n2 = n;
    ie = 1;

    for (k = n; k > 1; k >>= 1) {
        n2 >>= 1;
        ia = 0;
        for (j = 0; j < ie; j++) {
            c = w[2 * j];
            s = w[2 * j + 1];
            for (i = 0; i < n2; i++) {
                m = ia + n2;
                rtemp     = c * x[2 * m]     + s * x[2 * m + 1];
                itemp     = c * x[2 * m + 1] - s * x[2 * m];
                x[2 * m]     = x[2 * ia]     - rtemp;
                x[2 * m + 1] = x[2 * ia + 1] - itemp;
                x[2 * ia]     = x[2 * ia]     + rtemp;
                x[2 * ia + 1] = x[2 * ia + 1] + itemp;
                ia++;
            }
            ia += n2;
        }
        ie <<= 1;
    }
}

void tw_genr2fft(float *w, int n)
{
    int i;
    const double e = 2.0 * 3.14159265358979323846 / n;

    for (i = 0; i < (n >> 1); i++) {
        w[2 * i]     = (float)cos(i * e);
        w[2 * i + 1] = (float)sin(i * e);
    }
}

void bit_rev(float *x, int n)
{
    int i, j, k;
    float rtemp, itemp;

    j = 0;
    for (i = 1; i < (n - 1); i++) {
        k = n >> 1;
        while (k <= j) {
            j -= k;
            k >>= 1;
        }
        j += k;
        if (i < j) {
            rtemp      = x[j * 2];
            x[j * 2]   = x[i * 2];
            x[i * 2]   = rtemp;
            itemp        = x[j * 2 + 1];
            x[j * 2 + 1] = x[i * 2 + 1];
            x[i * 2 + 1] = itemp;
        }
    }
}
