/*
 * abc.c
 *
 *  Created on:
 *      Author:
 */
#include <stdio.h>
#include <ti/sysbios/BIOS.h>    // for BIOS_start()
#include <ti/sysbios/knl/Clock.h>  // for Clock_start(clock0)
#include <xdc/cfg/global.h>  // for Hwi_enableInterrupt(13)

#include "codec/codec_v1_0.h"

#include "fft/utility.h"
#include "fft/utility.c"
#include "fft/DSPF_sp_cfftr2_dit.h"
#include "fft/DSPF_sp_cfftr2_dit.c"

#define N_FFT 512
#define Nmaska 511
#define fpr 48000.0     // czestotliwosc probkowania [Hz] - zalozona, do sprawdzenia
#define vlsb 43.158e-6  // [V/LSB] przetwornika A/C (+-2 %)
#define odrzuc 2 

int probka, N;

short xs[N_FFT];
short a, n, cofnij;

short scale_mode;       // skala widma (zmieniac w Watch): 1 - max okna = 1, 2 - wolty

float okno[N_FFT];      // okno Hanninga
float okno3[N_FFT];     // okno Blackmana-Harrisa (4 skladniki)
float okno4[N_FFT];     // okno Hamminga (z literatury, Harris 1978)
float sp, sh, s3, s4;   // sumy probek okien: prostokatne, Hanninga, B-H, Hamminga

float xpr[N_FFT];       // sygnal, okno prostokatne
float xok[N_FFT];       // sygnal zokienkowany oknem Hanninga
float xok3[N_FFT];      // sygnal zokienkowany oknem Blackmana-Harrisa
float xok4[N_FFT];      // sygnal zokienkowany oknem Hamminga
float xz2[2*N_FFT];     // sygnal z oknem Hanninga + N_FFT zer (do wykresu nr 5)

float xf[4*N_FFT];      // bufor FFT (re, im) dla max 2*N_FFT punktow
float wf[2*N_FFT];      // wspolczynniki obrotu FFT dla 2*N_FFT (dla N_FFT te same), bit-reverse

float ampp[N_FFT/2];    // widmo amplitudowe, okno prostokatne
float amp[N_FFT/2];     // widmo amplitudowe, okno Hanninga
float amp3[N_FFT/2];    // widmo amplitudowe, okno Blackmana-Harrisa
float amp4[N_FFT/2];    // widmo amplitudowe, okno Hamminga
float ampz[N_FFT];      // widmo amplitudowe, Hanning + zera (2*N_FFT pkt, prazki co 1/2)
float dbp[N_FFT/2];     // to samo w dB (wykres nr 3)
float db[N_FFT/2];
float db3[N_FFT/2];
float db4[N_FFT/2];
float dbz[N_FFT];
float faza[N_FFT/2];    // charakterystyka fazowa (okno Hanninga) [rad]

float f_a, f_b, f_c;    // czestotliwosc [Hz]: (a) maksimum, (b) maksimum z zerami, (c) IpDFT Hanna
float k_a, k_b, k_c;    // to samo jako nr prazka

int main(void)
{
    Pins_config();
    //printf("Start programu abc\n");
    BIOS_start();
    return (0);

}

void zegar_cykl()
{
    Restart_mcasp1_if_error();
}

void widmo(float *x, int nn, float skala, float *am, float *fz)
{
    int i;
    for (i = 0; i < nn; i++)
    {
        xf[2*i]   = x[i];
        xf[2*i+1] = 0;
    }
    DSPF_sp_cfftr2_dit(xf, wf, nn);
    bit_rev(xf, nn);                        // wynik FFT jest w kolejnosci bit-reverse
    for (i = 0; i < nn/2; i++)
    {
        am[i] = skala*sqrt(xf[2*i]*xf[2*i] + xf[2*i+1]*xf[2*i+1]);
        if (fz) fz[i] = atan2(xf[2*i+1], xf[2*i]);
    }
}

void przerwanie_rcv()
{
    int i, kmax, kmax2, eps;
    float kp, kh, k3, k4, alfa, delta;
    probka = Read_mcasp1_rcv();
    xs[n] = (short)probka;
    n++; n &= Nmaska;
    if (cofnij && (n == odrzuc))
    {
        n = 0;
        cofnij = 0;
    }
    else if (n == 0)
    {
        n = 0;
        cofnij = 1;
        for (i = 0; i < N_FFT; i++)
        {
            xpr[i]  = xs[i];                // okno prostokatne
            xok[i]  = xs[i] * okno[i];      // zokienkowanie: Hanning
            xok3[i] = xs[i] * okno3[i];     // zokienkowanie: Blackman-Harris
            xok4[i] = xs[i] * okno4[i];     // zokienkowanie: Hamming
            xz2[i]  = xok[i];               // druga polowa xz2 to zera
        }
        if (scale_mode == 2)                // wolty: 2*V/LSB / suma okna
        {
            kp = 2*vlsb/sp;
            kh = 2*vlsb/sh;
            k3 = 2*vlsb/s3;
            k4 = 2*vlsb/s4;
        }
        else
        {
            kp = 1;
            kh = 1;
            k3 = 1;
            k4 = 1;
        }
        widmo(xpr,  N_FFT,   kp, ampp, 0);
        widmo(xok3, N_FFT,   k3, amp3, 0);
        widmo(xok4, N_FFT,   k4, amp4, 0);
        widmo(xz2,  2*N_FFT, kh, ampz, 0);
        widmo(xok,  N_FFT,   kh, amp,  faza);
        for (i = 0; i < N_FFT/2; i++)       // dB wzgledem 1 (skala 1) lub 1 V (skala 2)
        {
            dbp[i] = 20*log10(ampp[i] + 1e-12);
            db[i]  = 20*log10(amp[i]  + 1e-12);
            db3[i] = 20*log10(amp3[i] + 1e-12);
            db4[i] = 20*log10(amp4[i] + 1e-12);
        }
        for (i = 0; i < N_FFT; i++)
        {
            dbz[i] = 20*log10(ampz[i] + 1e-12);
        }
        kmax = 1;                           // (a) maksimum widma Hanna, bez prazka 0
        for (i = 2; i < N_FFT/2 - 1; i++)
        {
            if (amp[i] > amp[kmax]) kmax = i;
        }
        k_a = kmax;
        f_a = k_a*fpr/N_FFT;
        kmax2 = 1;                          // (b) maksimum widma z zerami
        for (i = 2; i < N_FFT - 1; i++)
        {
            if (ampz[i] > ampz[kmax2]) kmax2 = i;
        }
        k_b = kmax2/2.0;
        f_b = kmax2*fpr/(2*N_FFT);
        if (amp[kmax] > 0)                  // (c) IpDFT dla okna Hanna
        {
            if (amp[kmax+1] > amp[kmax-1]) eps = 1; else eps = -1;
            alfa  = amp[kmax+eps]/amp[kmax];
            delta = (2*alfa - 1)/(alfa + 1);
            k_c = kmax + eps*delta;
            f_c = k_c*fpr/N_FFT;
        }
        a = 1;                              // breakpoint tu: wszystkie wektory z tego samego bloku
    }

    Write_mcasp1_xmt(probka);
    Restart_mcasp1_if_error(); // This must be the last line of the ISR
}

void pierwszy_task(UArg arg0, UArg arg1)
{
   int i;
   //printf("Start pierwszego zadania\n");
   Config_i2c_and_codec();
   n=0;

   sp = N_FFT;
   sh = 0;
   s3 = 0;
   s4 = 0;
   for (i = 0; i < N_FFT; i++)
   {
       okno[i]  = 0.5 - 0.5*cos(2*PI*i/N_FFT);   // okno Hanninga (okresowe)
       okno3[i] = 0.35875 - 0.48829*cos(2*PI*i/N_FFT) + 0.14128*cos(4*PI*i/N_FFT) - 0.01168*cos(6*PI*i/N_FFT);
       sh += okno[i];
       okno4[i] = 0.54 - 0.46*cos(2*PI*i/N_FFT);  // okno Hamminga (okresowe)
       s3 += okno3[i];
       s4 += okno4[i];
   }
   tw_genr2fft(wf, 2*N_FFT);   // wspolczynniki obrotu dla 2*N_FFT, raz
   bit_rev(wf, N_FFT);         // w kolejnosci bit-reverse (N_FFT zesp.)
   scale_mode = 2;

   Config_and_start_mcasp1();    // Keep these 4 lines together
   Clock_start(clock0);   // Comment out this line to disable the Clock
   Hwi_enableInterrupt(13);
    while(1)
    {

    }
}
