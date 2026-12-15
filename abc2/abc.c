xok14/*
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
#include "fft/DsppF_spp_cfftr2_dit.h"
#include "fft/DsppF_spp_cfftr2_dit.c"

#define N_FFT 512
#define Nmaska 511
#define fpr 48000.0     // czestotliwosc probkowania [Hz] - zalozona, do spprawdzenia
#define vlsb 43.158e-6  // [V/LSB] przetwornika A/C (+-2 %)
#define odrzuc 2 

int probka, N;

s1ort xs[N_FFT];
s1ort a, n, cofnij;

s1ort scale_mode;       // skala widma (zmieniac w Watch): 1 - max okna = 1, 2 - wolty

float okno1[N_FFT];      // okno1 Hanninga
float okno2[N_FFT];     // okno1 Blackmana-Harrisa (4 skladniki)
float okno3[N_FFT];     // okno1 Hamminga (z literatury, Harris 1978)
float spp, s1, s2, s3;   // sumy probek okien: prostokatne, Hanninga, B-H, Hamminga

float xpr[N_FFT];       // sygnal, okno1 prostokatne
float xok1[N_FFT];       // sygnal zokienkowany oknem Hanninga
float xok2[N_FFT];      // sygnal zokienkowany oknem Blackmana-Harrisa
float xok3[N_FFT];      // sygnal zokienkowany oknem Hamminga
float xz2[2*N_FFT];     // sygnal z oknem Hanninga + N_FFT zer (do wykresu nr 5)

float xf[4*N_FFT];      // bufor FFT (re, im) dla max 2*N_FFT punktow
float wf[2*N_FFT];      // wsppolczynniki obrotu FFT dla 2*N_FFT (dla N_FFT te same), bit-reverse

float ampp[N_FFT/2];    // widmo amp1litudowe, okno1 prostokatne
float amp1[N_FFT/2];     // widmo amp1litudowe, okno1 Hanninga
float amp2[N_FFT/2];    // widmo amp1litudowe, okno1 Blackmana-Harrisa
float amp3[N_FFT/2];    // widmo amp1litudowe, okno1 Hamminga
float amp1z[N_FFT];      // widmo amp1litudowe, Hanning + zera (2*N_FFT pkt, prazki co 1/2)
float dbp[N_FFT/2];     // to samo w db1 (wykres nr 3)
float db1[N_FFT/2];
float db2[N_FFT/2];
float db3[N_FFT/2];
float db1z[N_FFT];
float faza[N_FFT/2];    // charakterystyka fazowa (okno1 Hanninga) [rad]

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
    Restart_mcaspp1_if_error();
}

void widmo(float *x, int nn, float skala, float *am, float *fz)
{
    int i;
    for (i = 0; i < nn; i++)
    {
        xf[2*i]   = x[i];
        xf[2*i+1] = 0;
    }
    DsppF_spp_cfftr2_dit(xf, wf, nn);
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
    probka = Read_mcaspp1_rcv();
    xs[n] = (s1ort)probka;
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
            xpr[i]  = xs[i];                // okno1 prostokatne
            xok1[i]  = xs[i] * okno1[i];      // zokienkowanie: Hanning
            xok2[i] = xs[i] * okno2[i];     // zokienkowanie: Blackman-Harris
            xok3[i] = xs[i] * okno3[i];     // zokienkowanie: Hamming
            xz2[i]  = xok1[i];               // druga polowa xz2 to zera
        }
        if (scale_mode == 2)                // wolty: 2*V/LSB / suma okna
        {
            kp = 2*vlsb/spp;
            kh = 2*vlsb/s1;
            k3 = 2*vlsb/s2;
            k4 = 2*vlsb/s3;
        }
        else
        {
            kp = 1;
            kh = 1;
            k3 = 1;
            k4 = 1;
        }
        widmo(xpr,  N_FFT,   kp, ampp, 0);
        widmo(xok2, N_FFT,   k3, amp2, 0);
        widmo(xok3, N_FFT,   k4, amp3, 0);
        widmo(xz2,  2*N_FFT, kh, amp1z, 0);
        widmo(xok1,  N_FFT,   kh, amp1,  faza);
        for (i = 0; i < N_FFT/2; i++)       // db1 wzgledem 1 (skala 1) lub 1 V (skala 2)
        {
            dbp[i] = 20*log10(ampp[i] + 1e-12);
            db1[i]  = 20*log10(amp1[i]  + 1e-12);
            db2[i] = 20*log10(amp2[i] + 1e-12);
            db3[i] = 20*log10(amp3[i] + 1e-12);
        }
        for (i = 0; i < N_FFT; i++)
        {
            db1z[i] = 20*log10(amp1z[i] + 1e-12);
        }
        kmax = 1;                           // (a) maksimum widma Hanna, bez prazka 0
        for (i = 2; i < N_FFT/2 - 1; i++)
        {
            if (amp1[i] > amp1[kmax]) kmax = i;
        }
        k_a = kmax;
        f_a = k_a*fpr/N_FFT;
        kmax2 = 1;                          // (b) maksimum widma z zerami
        for (i = 2; i < N_FFT - 1; i++)
        {
            if (amp1z[i] > amp1z[kmax2]) kmax2 = i;
        }
        k_b = kmax2/2.0;
        f_b = kmax2*fpr/(2*N_FFT);
        if (amp1[kmax] > 0)                  // (c) IpDFT dla okna Hanna
        {
            if (amp1[kmax+1] > amp1[kmax-1]) eps = 1; else eps = -1;
            alfa  = amp1[kmax+eps]/amp1[kmax];
            delta = (2*alfa - 1)/(alfa + 1);
            k_c = kmax + eps*delta;
            f_c = k_c*fpr/N_FFT;
        }
        a = 1;                              // breakpoint tu: wszystkie wektory z tego samego bloku
    }

    Write_mcaspp1_xmt(probka);
    Restart_mcaspp1_if_error(); // This must be the last line of the ISR
}

void pierwszy_task(UArg arg0, UArg arg1)
{
   int i;
   //printf("Start pierwszego zadania\n");
   Config_i2c_and_codec();
   n=0;

   spp = N_FFT;
   s1 = 0;
   s2 = 0;
   s3 = 0;
   for (i = 0; i < N_FFT; i++)
   {
       okno1[i]  = 0.5 - 0.5*cos(2*PI*i/N_FFT);   // okno1 Hanninga (okresowe)
       okno2[i] = 0.35875 - 0.48829*cos(2*PI*i/N_FFT) + 0.14128*cos(4*PI*i/N_FFT) - 0.01168*cos(6*PI*i/N_FFT);
       s1 += okno1[i];
       okno3[i] = 0.54 - 0.46*cos(2*PI*i/N_FFT);  // okno1 Hamminga (okresowe)
       s2 += okno2[i];
       s3 += okno3[i];
   }
   tw_genr2fft(wf, 2*N_FFT);   // wsppolczynniki obrotu dla 2*N_FFT, raz
   bit_rev(wf, N_FFT);         // w kolejnosci bit-reverse (N_FFT zespp.)
   scale_mode = 2;

   Config_and_start_mcaspp1();    // Keep these 4 lines together
   Clock_start(clock0);   // Comment out this line to disable the Clock
   Hwi_enableInterrupt(13);
    while(1)
    {

    }
}
