//----------------------------------------------------------
//  Test_Division.c
//  Lab 1 — Performance: Software vs Hardware Divider
//
//  Mirrors Test_Perf.c but replaces the LPM_MULT hard IP
//  with an LPM_DIVIDE hard IP:
//    DATA1PIO  (16-bit OUT) → numerator[15..0]
//    DATA2PIO  ( 8-bit OUT) → denominator[7..0]
//    RESULTPIO (16-bit IN)  ← quotient[15..0]
//
//  Compile with optimisation level 3 and debug OFF to
//  observe best-case soft performance.
//----------------------------------------------------------

#include <stdio.h>
#include "system.h"
#include "alt_types.h"
#include "altera_avalon_pio_regs.h"
#include "altera_avalon_performance_counter.h"

short my_soft_divide(short numerator, short denominator);
short my_hard_divide(short numerator, short denominator);

// Q8 test vectors
#define TEST_NUM_A   45
#define TEST_DEN_A    7
#define TEST_NUM_B  345
#define TEST_DEN_B   17

volatile short ResTab[1010];


int main()
{
    alt_u64 counter;
    int n, time;

    printf("\n+--- Hardware vs Software Division ---+\n\n");

    // -------------------------------------------------------
    // Software division
    // -------------------------------------------------------
    PERF_RESET(PERFCOUNTER_BASE);
    PERF_START_MEASURING(PERFCOUNTER_BASE);
    PERF_BEGIN(PERFCOUNTER_BASE, 1);
    for (n = 0; n < 1000; n++) {
        ResTab[n] = my_soft_divide(TEST_NUM_A, TEST_DEN_A);
    }
    PERF_END(PERFCOUNTER_BASE, 1);
    counter = perf_get_section_time((void*)PERFCOUNTER_BASE, 1);
    time = (int)((counter + 500) / 1000);
    printf(" Soft divide %3d/%2d : %lld cycles total / %d per call\n",
           TEST_NUM_A, TEST_DEN_A, counter, time);

    // -------------------------------------------------------
    // Hardware division
    // -------------------------------------------------------
    PERF_RESET(PERFCOUNTER_BASE);
    PERF_START_MEASURING(PERFCOUNTER_BASE);
    PERF_BEGIN(PERFCOUNTER_BASE, 1);
    for (n = 0; n < 1000; n++) {
        ResTab[n] = my_hard_divide(TEST_NUM_A, TEST_DEN_A);
    }
    PERF_END(PERFCOUNTER_BASE, 1);
    counter = perf_get_section_time((void*)PERFCOUNTER_BASE, 1);
    time = (int)((counter + 500) / 1000);
    printf(" Hard divide %3d/%2d : %lld cycles total / %d per call\n\n",
           TEST_NUM_A, TEST_DEN_A, counter, time);

    printf("+++ End +++\n\n");
    return 0;
}


short my_soft_divide(short numerator, short denominator)
{
    if (denominator == 0) return 0;
    return numerator / denominator;
}


// Hardware divider: write numerator (16-bit) and denominator (8-bit),
// read quotient (16-bit). Result available combinatorially.
short my_hard_divide(short numerator, short denominator)
{
    IOWR_ALTERA_AVALON_PIO_DATA(DATA1PIO_BASE, (alt_u16)numerator);
    IOWR_ALTERA_AVALON_PIO_DATA(DATA2PIO_BASE, (alt_u8)denominator);
    return (short)IORD_ALTERA_AVALON_PIO_DATA(RESULTPIO_BASE);
}
