# Quartus + Nios II Setup Guide

Quick reference for the full hardware–software build cycle used in all four labs.

---

## 1. Create a Quartus Project

```
File → New Project Wizard
  Directory : D:\A2\<Your_Name>\<LabName>\
  Project   : Lab1Soc   (no spaces, no accents)
  Device    : MAX-10   →  10M50DAF484C7G        (DE10-Lite)
              Cyclone V → 5CSXFC6D6F31C6N       (DE10-SoC)
```

After wizard: `File → New → Block Diagram/Schematic File` → Save as `<ProjectName>.bdf`.

---

## 2. Build the SoC in Platform Designer

`Tools → Platform Designer`

### Minimum component set

| IP | Configuration |
|---|---|
| Nios II (Classic) | Choose /e or /f; Reset + Exception → Mem.s1 |
| On-Chip Memory | 128 KB, uncheck "Initialize" |
| JTAG UART | Default |
| PIO | Width 4, Output → LedPio |
| Performance Counter | 3 sections |

### Connections

1. Clock `clk` → all components
2. Reset `reset` → all components
3. `data_master` → all components
4. `instruction_master` → Memory + JTAG UART
5. IRQ → JTAG UART
6. Export: double-click `Export` column on LedPio → type `ledpio`

`System → Assign Base Addresses` → `File → Save as MyProc.qsys` → `Generate HDL`

---

## 3. Add SoC to Quartus Schematic

```
Project → Add/Remove Files → browse to MyProc/synthesis/MyProc.qip → Add → Apply
```

In schematic window:
- Right-click → Insert → Symbol → navigate to project folder → select `MyProc.bsf`
- Add Input pins: CLOCK, RESET, SW[3..0]
- Add Output pins: LED[3..0]
- Connect and rename pins
- Save

---

## 4. Compile and Assign Pins

`Processing → Start Compilation`

After success:

`Assignments → Pin Planner` → enter location for each pin (see `HARDWARE_NOTES.md`)

Save → Compile again.

---

## 5. Program the FPGA

`Tools → Programmer`

- Hardware Setup → USB-Blaster (Lite) or DE-SoC (Standard)
- Mode: JTAG
- Check `Program/Configure`
- Click **Start** → wait for "100% Successful"

---

## 6. Nios II Eclipse — Create Software Project

`Tools → Nios II Software Build Tools for Eclipse`

```
File → New → Nios II Application and BSP from Template
  SOPC Information File : browse to MyProc.sopcinfo
  Project Name          : Test_1
  Template              : Hello World
```

Replace `hello_world.c` content with your lab source file.

`Run → Run As → 3 Nios II Hardware`

If console shows nothing:
1. Run Configurations → Target Connection
2. Refresh Connections
3. Apply → Run

---

## 7. Regenerate BSP After Hardware Changes

Whenever you modify the Platform Designer system:
1. Regenerate HDL in Platform Designer
2. Update symbol in Quartus (right-click component → Update Symbol)
3. Recompile Quartus
4. Reprogram FPGA (**free JTAG** first by disconnecting Eclipse)
5. In Eclipse: right-click `*_bsp` → Nios II → Generate BSP
6. Re-run your software project

---

## 8. Move Code to On-Chip SRAM

Eclipse → right-click `*_bsp` → Nios II → BSP Editor → **Linker Script** tab:

Set **all** linker sections (`.text`, `.data`, `.bss`, `.stack`, `.heap`) → `Mem_OnChip`

Click **Generate BSP**. This eliminates DRAM latency and can improve loop performance by 2–4×.

---

## 9. Enable Compiler Optimisation (Lab 1 Q7)

Eclipse → right-click project → Properties → Nios II Application Properties:
- Debug level: **Off**
- Optimisation level: **Level 3**
- Apply → rebuild project

---

## 10. Performance Counter API

```c
#include "altera_avalon_performance_counter.h"

PERF_RESET(PERFCOUNTER_BASE);
PERF_START_MEASURING(PERFCOUNTER_BASE);
PERF_BEGIN(PERFCOUNTER_BASE, 1);     // start section 1

    /* ... code to measure ... */

PERF_END(PERFCOUNTER_BASE, 1);       // stop section 1
PERF_STOP_MEASURING(PERFCOUNTER_BASE);

alt_u64 cycles = perf_get_section_time((void*)PERFCOUNTER_BASE, 1);
printf("Cycles: %lld\n", cycles);
```
