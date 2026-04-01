//----------------------------------------------------------
//  Lab2_IPMem.c
//  Lab 2 — SignalTap / Avalon Bus Observation
//
//  Exercises the custom TST_IP (IP_Mem instance) on the
//  Avalon MM bus so SignalTap can capture the bus waveforms.
//
//  Avalon bus signals visible in SignalTap:
//    chipselect  — HIGH when processor selects TST_IP
//    write       — HIGH on write transactions
//    read        — HIGH on read transactions
//    address     — target register inside TST_IP
//    writedata   — 32-bit data being written
//    readdata    — 32-bit data returned by TST_IP
//----------------------------------------------------------

#include <stdio.h>
#include "system.h"

void Do_write_data(int offset);
int  Do_read_data(int offset);
void Do_write_buffer(int offset);

int   value;
int  *pTable;


int main()
{
    printf("-----------------------------------------\n");
    printf("Welcome in the wonderful world of NIOS II\n");
    printf("-----------------------------------------\n\n");

    // Point to the base address of the custom IP
    pTable = (int*)TST_IP_BASE;
    int offset = 0x10;

    while (1) {
        // Q4 — Observe alternating writes in SignalTap
        Do_write_data(offset);

        // Q7 — Uncomment to observe a READ transaction
        // value = Do_read_data(offset);

        // Q8 — Uncomment to observe 256 consecutive writes
        // Do_write_buffer(offset);
    }

    return value;
}


// ------------------------------------------------------------
// Q4 — Continuously write 0x55 then 0xAA at <offset>.
//      SignalTap trigger: chipselect=1 AND write=1.
//      You will see writedata toggle 0x55 ↔ 0xAA every
//      ~3–5 clock cycles (one Avalon MM write transaction).
// ------------------------------------------------------------
void Do_write_data(int offset)
{
    while (1) {
        *(pTable + offset) = 0x055;
        *(pTable + offset) = 0x0AA;
    }
}


// ------------------------------------------------------------
// Q6 — Write a specific pattern at a specific address.
//      Change the constants to match Q6 requirement:
//        address  = 0x56
//        data     = 0xAA55AA55
// ------------------------------------------------------------
void Do_write_specific(void)
{
    *(pTable + 0x56) = 0xAA55AA55;
}


// ------------------------------------------------------------
// Q7 — Read one word and return it.
//      SignalTap will show read=1, chipselect=1,
//      address stable, and readdata carrying the stored value.
// ------------------------------------------------------------
int Do_read_data(int offset)
{
    int val;
    val = *(pTable + offset);
    printf("Read @ offset 0x%02X : 0x%08X\n", offset, val);
    return val;
}


// ------------------------------------------------------------
// Q8 — Write values <offset>..<offset>+255 at successive
//      addresses. Produces a burst of 256 write transactions
//      visible in SignalTap with monotonically increasing
//      address and writedata.
// ------------------------------------------------------------
void Do_write_buffer(int offset)
{
    int i;
    for (i = 0; i < 256; i++) {
        *(pTable + offset + i) = offset + i;
    }
}
