/*
 * main.c — entry point and RTOS callbacks.
 *
 * Signal path: WM8960 codec (configured over I2C) <-> McASP1 (I2S).
 * Every received stereo frame is echoed back to the DAC (the original
 * "follower") and the left channel is captured into a buffer that
 * main_task analyses with the FFT (see spectrum.c).
 *
 * RTOS objects (task, interrupt, clock) are defined in app.cfg.
 */
#include <stdint.h>
#include <stdbool.h>

#include <ti/sysbios/BIOS.h>
#include <ti/sysbios/knl/Clock.h>
#include <ti/sysbios/knl/Task.h>
#include <xdc/cfg/global.h>

#include "codec/codec_v1_0.h"
#include "spectrum.h"

/* Capture buffer handshake: the ISR fills capture_buf while capture_ready
 * is false; main_task processes the block and re-arms the capture. */
static volatile int16_t capture_buf[FFT_SIZE];
static volatile uint16_t capture_idx = 0;
static volatile bool capture_ready = false;

int main(void)
{
    Pins_config();          /* codec pin mux: must run before BIOS_start() */
    BIOS_start();
    return 0;
}

/* McASP1 receive ISR (interrupt 13, event 94) — one stereo frame per call:
 * bits [31:16] are the left channel, [15:0] the right channel. */
void audio_rx_isr(void)
{
    uint32_t frame = Read_mcasp1_rcv();

    Write_mcasp1_xmt(frame);                    /* ADC -> DAC pass-through */

    if (!capture_ready) {
        capture_buf[capture_idx++] = (int16_t)(frame >> 16);
        if (capture_idx == FFT_SIZE) {
            capture_idx = 0;
            capture_ready = true;
        }
    }

    Restart_mcasp1_if_error();   /* must stay the last line of the ISR */
}

/* Clock callback (every 100 ms): recovers McASP1 after an error,
 * e.g. when the debugger suspended the core. */
void mcasp_watchdog_tick(void)
{
    Restart_mcasp1_if_error();
}

/* Initial task: bring up the audio path, then analyse captured blocks. */
void main_task(UArg arg0, UArg arg1)
{
    Config_i2c_and_codec();

    Config_and_start_mcasp1();          /* keep these three calls together */
    Clock_start(watchdogClock);
    Hwi_enableInterrupt(13);

    spectrum_init();

    while (1) {
        if (capture_ready) {
            spectrum_process((const int16_t *)capture_buf);
            capture_ready = false;      /* re-arm the capture */
        }
        Task_sleep(1);
    }
}
