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
#define odrzuc 2 

int probka, N;

short xs[N_FFT];
short a, n, cofnij;

float okno[N_FFT];      // okno Hanninga
float xok[N_FFT];       // sygnal zokienkowany (xs * okno)
float xf[2*N_FFT];      // bufor FFT (re, im): zokienkowane probki -> po FFT widmo
float wf[N_FFT];        // wspolczynniki obrotu FFT (N/2 zesp.), kolejnosc bit-reverse
float amp[N_FFT/2];     // charakterystyka amplitudowa (prazki 0..N/2-1)
float faza[N_FFT/2];    // charakterystyka fazowa [rad]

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

void przerwanie_rcv()
{
    int i;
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
            xok[i]    = xs[i] * okno[i];    // zokienkowanie
            xf[2*i]   = xok[i];
            xf[2*i+1] = 0;
        }
        DSPF_sp_cfftr2_dit(xf, wf, N_FFT);
        bit_rev(xf, N_FFT);                 // wynik FFT jest w kolejnosci bit-reverse
        for (i = 0; i < N_FFT/2; i++)
        {
            amp[i]  = sqrt(xf[2*i]*xf[2*i] + xf[2*i+1]*xf[2*i+1]);
            faza[i] = atan2(xf[2*i+1], xf[2*i]);
        }
        a = 1;                              // breakpoint tu: xs, xok, amp, faza z tego samego bloku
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

   for (i = 0; i < N_FFT; i++)
   {
       okno[i] = 0.5 - 0.5*cos(2*PI*i/N_FFT);   // okno Hanninga
   }
   tw_genr2fft(wf, N_FFT);     // wspolczynniki obrotu, raz
   bit_rev(wf, N_FFT/2);       // w kolejnosci bit-reverse (N/2 zesp.)

   Config_and_start_mcasp1();    // Keep these 4 lines together
   Clock_start(clock0);   // Comment out this line to disable the Clock
   Hwi_enableInterrupt(13);
    while(1)
    {

    }
}
