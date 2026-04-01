//----------------------------------------------------------
//  Test_Perf.c
//  Lab 1 — Performance: Software vs Hardware Multiplier
//
//  Measures execution time of an 8×8-bit multiply using:
//    (a) the Nios II processor's own MUL unit  (soft)
//    (b) an external LPM_MULT hard IP via PIO  (hard)
//
//  The hardware IP is wired as:
//    DATA1PIO  (8-bit OUT) → dataa[7..0] of LPM_MULT
//    DATA2PIO  (8-bit OUT) → datab[7..0] of LPM_MULT
//    RESULTPIO (16-bit IN) ← result[15..0] of LPM_MULT
//----------------------------------------------------------

#include <stdio.h>
#include "system.h"
#include "alt_types.h"
#include "altera_avalon_pio_regs.h"
#include "altera_avalon_performance_counter.h"

short my_soft_multiply(short sval_1, short sval_2);
short my_hard_multiply(short data_1, short data_2);

#define DATA1  5
#define DATA2  17

// Volatile prevents the compiler from optimising away the loop
volatile short ResTab[1010];


int main()
{
    alt_u64 counter;
    int n, time;

    printf("\n\n");
    printf("+-------------------------------------------+\n");
    printf("+ Welcome in the wonderful world of NIOS II +\n");
    printf("+-------------------------------------------+\n\n");

    // -------------------------------------------------------
    // Measure software multiply
    // -------------------------------------------------------
    PERF_RESET(PERFCOUNTER_BASE);
    PERF_START_MEASURING(PERFCOUNTER_BASE);
    PERF_BEGIN(PERFCOUNTER_BASE, 1);
    for (n = 0; n < 1000; n++) {
        ResTab[n] = my_soft_multiply(DATA1, DATA2);
    }
    PERF_END(PERFCOUNTER_BASE, 1);
    counter = perf_get_section_time((void*)PERFCOUNTER_BASE, 1);
    time = (int)((counter + 500) / 1000);
    printf(" Soft multiply : %lld cycles total  /  %d cycles per call\n\n",
           counter, time);

    // -------------------------------------------------------
    // Measure hardware multiply
    // -------------------------------------------------------
    PERF_RESET(PERFCOUNTER_BASE);
    PERF_START_MEASURING(PERFCOUNTER_BASE);
    PERF_BEGIN(PERFCOUNTER_BASE, 1);
    for (n = 0; n < 1000; n++) {
        ResTab[n] = my_hard_multiply(DATA1, DATA2);
    }
    PERF_END(PERFCOUNTER_BASE, 1);
    counter = perf_get_section_time((void*)PERFCOUNTER_BASE, 1);
    time = (int)((counter + 500) / 1000);
    printf(" Hard multiply : %lld cycles total  /  %d cycles per call\n\n",
           counter, time);

    PERF_STOP_MEASURING(PERFCOUNTER_BASE);
    printf("+++ End of Performance Measurement +++\n\n");

    return 0;
}


// ------------------------------------------------------------
// Software multiply — uses the processor's MUL unit.
// On Nios II/e (no HW multiplier) this is done via
// shift-and-add; time varies with operand magnitude.
// On Nios II/f the compiler emits a single MUL instruction.
// ------------------------------------------------------------
short my_soft_multiply(short sval_1, short sval_2)
{
    return sval_1 * sval_2;
}


// ------------------------------------------------------------
// Hardware multiply — offloads to the LPM_MULT IP.
// Three PIO accesses (2 writes + 1 read) regardless of data.
// ------------------------------------------------------------
short my_hard_multiply(short data_1, short data_2)
{
    short result;

    // Write operand 1 → DATA1PIO (8-bit output PIO)
    IOWR_ALTERA_AVALON_PIO_DATA(DATA1PIO_BASE, (alt_u8)data_1);
    // Write operand 2 → DATA2PIO (8-bit output PIO)
    IOWR_ALTERA_AVALON_PIO_DATA(DATA2PIO_BASE, (alt_u8)data_2);
    // Read 16-bit product from RESULTPIO (input PIO)
    result = (short)IORD_ALTERA_AVALON_PIO_DATA(RESULTPIO_BASE);

    return result;
}
