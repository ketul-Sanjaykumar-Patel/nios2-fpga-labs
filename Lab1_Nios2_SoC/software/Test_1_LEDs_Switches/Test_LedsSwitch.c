//----------------------------------------------------------
//  Test_LedsSwitch.c
//  Lab 1 — Nios II SoC on DE10 FPGA
//
//  Demonstrates LED control and switch reading via
//  Altera Avalon PIO peripherals on the Avalon MM bus.
//----------------------------------------------------------

#include "system.h"
#include <stdio.h>
#include "alt_types.h"
#include "altera_avalon_pio_regs.h"

void Tempo(int nbwait);
void Test_LedsFlash(void);
void Test_CountBinary(void);
void Test_Switchs(void);

// Tune DELAY1 for ~0.5s ON / 0.5s OFF at your clock speed.
// At 50 MHz with Nios II/e: ~5 000 000 gives roughly 0.5 s.
#define DELAY1  5000000
// DELAY2 used for binary count / switch read: ~1–2 s
#define DELAY2  10000000


int main()
{
    printf("------------------------------------------\n");
    printf("Welcome in the wonderful world of NIOS II \n");
    printf("------------------------------------------\n\n");

    while (1) {
        Test_LedsFlash();
    //  Test_CountBinary();
    //  Test_Switchs();
    }
    return 0;
}


// ------------------------------------------------------------
// Busy-wait delay
// ------------------------------------------------------------
void Tempo(int nbwait)
{
    while (nbwait > 0) {
        nbwait--;
    }
}


// ------------------------------------------------------------
// Q1 — Flash all LEDs on/off with DELAY1 period
// ------------------------------------------------------------
void Test_LedsFlash(void)
{
    IOWR_ALTERA_AVALON_PIO_DATA(LEDPIO_BASE, 0xFF);
    Tempo(DELAY1);
    IOWR_ALTERA_AVALON_PIO_DATA(LEDPIO_BASE, 0x00);
    Tempo(DELAY1);
}


// ------------------------------------------------------------
// Q2 — Display a binary counter on the 4 LEDs
//       Each increment is visible for DELAY2 cycles.
// ------------------------------------------------------------
void Test_CountBinary(void)
{
    static int count = 0;
    IOWR_ALTERA_AVALON_PIO_DATA(LEDPIO_BASE, count & 0x0F);
    count++;
    Tempo(DELAY2);
}


// ------------------------------------------------------------
// Q3 — Read 4 switches and mirror their state to the LEDs.
//       Also prints the value to the JTAG UART console.
// ------------------------------------------------------------
void Test_Switchs(void)
{
    int value;
    value = IORD_ALTERA_AVALON_PIO_DATA(SWITCHPIO_BASE);
    IOWR_ALTERA_AVALON_PIO_DATA(LEDPIO_BASE, value & 0x0F);
    printf("Switch value: %d (0x%X)\n", value, value);
    Tempo(DELAY2);
}
