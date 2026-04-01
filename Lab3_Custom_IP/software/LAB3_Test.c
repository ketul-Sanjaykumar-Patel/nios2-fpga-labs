//----------------------------------------------------------
//  LAB3_Test.c
//  Lab 3 — Custom IP Integration: IP_BGR + IP_TOGGLE
//
//  Demonstrates:
//    1. Reading from the IP_BGR custom component
//       (address 1 returns a live hardware counter value)
//    2. Writing colour-channel data to IP_BGR address 0
//    3. Controlling IP_TOGGLE to generate a programmable
//       square wave on the LEDS output pins
//
//  System clock assumed: 50 MHz
//----------------------------------------------------------

#include <stdio.h>
#include <system.h>

void my_delay(int nbloop);
void test_ip_bgr(void);
void test_ip_toggle(void);


int main()
{
    printf("Hello from Nios II — Lab 3 Custom IP\n\n");

    test_ip_bgr();
    test_ip_toggle();

    return 0;
}


// ------------------------------------------------------------
// IP_BGR tests
// ------------------------------------------------------------
void test_ip_bgr(void)
{
    unsigned int *pAdrs = (unsigned int*)IP_BGR1_BASE;
    int value, byte;

    // --- Q2A: Read address 1 — expect ~119 or 120 -----------
    // Address 1 of IP_BGR returns the lower 8 bits of a free-
    // running hardware counter clocked at 50 MHz.  The CPU
    // samples it mid-count, so the value hovers around 119–120
    // (the number of clock cycles in the Avalon read path).
    printf("--- IP_BGR address 1 (live counter) ---\n");
    for (int i = 0; i < 5; i++) {
        value = *(pAdrs + 1);
        byte  = value & 0xFF;
        printf("  Raw: 0x%08X  Low byte: %d\n", value, byte);
        my_delay(2);
    }

    // --- Q2B: Write 0x00223344 to address 0 -----------------
    // Pixel format = 0x00_BB_GG_RR
    //   Blue  = 0x22, Green = 0x33, Red = 0x44
    printf("\n--- IP_BGR write 0x00223344 → address 0 ---\n");
    *(pAdrs + 0) = 0x00223344;
    value = *(pAdrs + 0);
    printf("  Readback: 0x%08X\n\n", value);
}


// ------------------------------------------------------------
// IP_TOGGLE tests
//
// Register map (from IP_TOGGLE.v):
//   address 0 → total period   (clock cycles)
//   address 1 → high duration  (clock cycles)
//   address 2 → low  duration  (clock cycles)
//   address 3 → enable         (1 = run, 0 = stop)
// ------------------------------------------------------------
void test_ip_toggle(void)
{
    unsigned int *pTog = (unsigned int*)IP_TOGGLE1_BASE;

    // --- Q7: Toggle at 0.25 s period, 50% duty cycle --------
    // 50 MHz × 0.25 s = 12 500 000 cycles total
    printf("--- IP_TOGGLE: 0.25 s period, 50%% duty ---\n");
    *(pTog + 0) = 12500000;   // period
    *(pTog + 1) =  6250000;   // high time
    *(pTog + 2) =  6250000;   // low  time
    *(pTog + 3) = 1;           // enable
    my_delay(10);

    // --- Q8: 0.1 s high, 0.9 s low (10% duty) ---------------
    printf("--- IP_TOGGLE: 10%% duty (0.1s ON / 0.9s OFF) ---\n");
    *(pTog + 0) = 50000000;   // period = 1 s
    *(pTog + 1) =  5000000;   // high = 0.1 s
    *(pTog + 2) = 45000000;   // low  = 0.9 s
    // enable already set
    my_delay(20);

    // --- Q9: Read back high/low period counters --------------
    // (requires IP_TOGGLE.v modified to expose counters at
    //  addresses 1 and 2 as read-only values)
    unsigned int high_count = *(pTog + 1);
    unsigned int low_count  = *(pTog + 2);
    printf("High periods elapsed: %u\n", high_count);
    printf("Low  periods elapsed: %u\n", low_count);

    // Disable toggle
    *(pTog + 3) = 0;
}


// ------------------------------------------------------------
// Blocking software delay (~nbloop × 1 000 000 cycles)
// ------------------------------------------------------------
void my_delay(int nbloop)
{
    volatile int cnt;
    while (nbloop--) {
        for (cnt = 0; cnt < 1000000; cnt++)
            ;
    }
}
