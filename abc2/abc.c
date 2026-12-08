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
        a = 1;
    }

    Write_mcasp1_xmt(probka);
    Restart_mcasp1_if_error(); // This must be the last line of the ISR
}

void pierwszy_task(UArg arg0, UArg arg1)
{
   //printf("Start pierwszego zadania\n");
   Config_i2c_and_codec();
   n=0;

   Config_and_start_mcasp1();    // Keep these 4 lines together
   Clock_start(clock0);   // Comment out this line to disable the Clock
   Hwi_enableInterrupt(13);
    while(1)
    {

    }
}
