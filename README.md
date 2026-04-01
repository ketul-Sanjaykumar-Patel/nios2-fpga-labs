# Nios II FPGA Labs — Intel DE10 Board

> **MSc Embedded Systems — ISEP Paris (2026)**  
> Course: Electronic Microsystem IE.2409  
> Board: Intel DE10-Lite (MAX-10) / DE10-Standard (Cyclone V)  
> Toolchain: Quartus Prime 18.1 · Platform Designer · Nios II Eclipse

---

## Overview

Four progressive lab sessions exploring the full hardware–software co-design flow on an Intel FPGA:

| Lab | Topic | Key Concepts |
|-----|-------|-------------|
| [Lab 1](#lab-1--nios-ii-soc-system) | Nios II SoC from scratch | Platform Designer, Avalon bus, PIO, performance counter |
| [Lab 2](#lab-2--signaltap--avalon-bus) | SignalTap logic analyser | Avalon MM bus waveforms, custom IP_Mem |
| [Lab 3](#lab-3--custom-ip-integration) | Custom Verilog IP | IP_BGR, IP_TOGGLE, Avalon slave interface in Verilog |
| [Lab 4](#lab-4--video-camera--image-processing) | Camera image processing | Framebuffer, RGB→Greyscale, contrast enhancement, Hard IP |

---

## Repository Structure

```
nios2-fpga-labs/
│
├── Lab1_Nios2_SoC/
│   ├── hardware/
│   │   └── HARDWARE_NOTES.md        ← pin assignments, system topology
│   └── software/
│       ├── Test_1_LEDs_Switches/
│       │   └── Test_LedsSwitch.c    ← LED flash, binary counter, switch mirror
│       ├── Test_2_Performance/
│       │   └── Test_Perf.c          ← soft vs hard 8×8-bit multiply
│       └── Test_3_Division/
│           └── Test_Division.c      ← soft vs hard 16÷8-bit divide
│
├── Lab2_SignalTap/
│   ├── hardware/
│   │   └── SIGNALTAP_NOTES.md       ← SignalTap setup, trigger config
│   └── software/
│       └── Lab2_IPMem.c             ← Avalon write/read patterns for capture
│
├── Lab3_Custom_IP/
│   ├── hardware/
│   │   ├── verilog/
│   │   │   ├── IP_BGR.v             ← BGR pixel register, Avalon MM slave
│   │   │   └── IP_TOGGLE.v          ← programmable square-wave generator
│   │   └── IP_NOTES.md              ← register maps, integration steps
│   └── software/
│       └── LAB3_Test.c              ← IP_BGR + IP_TOGGLE driver and tests
│
├── Lab4_Video_Camera/
│   ├── hardware/                    ← (Quartus project files not tracked)
│   └── software/
│       ├── APP_CamParam.h           ← camera / display dimension constants
│       ├── CopyCam.c                ← baseline: left→right image copy
│       └── CopyCamV2.c              ← B&W, contrast enhancement (float + int)
│
└── docs/
    └── answers/                     ← (your lab report answers, not committed)
```

---

## Lab 1 — Nios II SoC System

### Goal
Build a complete soft-core microprocessor system on the FPGA using Intel Platform Designer, then program it in C.

### System Architecture

```
                    ┌─────────────────────────────────────┐
                    │         Avalon MM Bus                │
                    │                                      │
  ┌──────────┐      │  ┌──────────┐   ┌──────────────┐   │
  │ Nios II  │◄─────┼──│  On-chip │   │  JTAG UART   │   │
  │  /e  /f  │      │  │  Mem     │   │  (console)   │   │
  └──────────┘      │  │  128 KB  │   └──────────────┘   │
                    │  └──────────┘                        │
                    │  ┌──────────┐   ┌──────────────┐   │
                    │  │  LedPIO  │   │  SwitchPIO   │   │
                    │  │ 4b OUT   │   │  4b IN       │   │
                    │  └────┬─────┘   └──────┬───────┘   │
                    │       │                │            │
                    └───────┼────────────────┼────────────┘
                            ▼                ▼
                         4 LEDs          4 Switches
```

For LAB1-P2 (performance test), three extra PIOs connect to an **LPM_MULT** hard IP:

```
DATA1PIO (8b OUT) ──► dataa ─┐
                              ├─ LPM_MULT ──► result[15..0] ──► ResultPIO (16b IN)
DATA2PIO (8b OUT) ──► datab ─┘
```

### Key Results — Soft vs Hard Multiply (representative values)

| Configuration | 5 × 17 (cycles) | 127 × 17 (cycles) |
|---|---|---|
| Nios II/e — soft | ~150 | ~280 |
| Nios II/f — soft | ~8 | ~8 |
| Any — hard IP | ~5 | ~5 |
| Nios II/f + O3 — soft | ~4 | ~4 |

> **Key insight:** Nios II/e uses shift-and-add for multiplication — time is proportional to the number of set bits in the operand. Nios II/f has a hardware multiplier (`mul` instruction), making soft multiply data-independent and near-zero overhead.

---

## Lab 2 — SignalTap & Avalon Bus

### Goal
Integrate Intel's embedded logic analyser (SignalTap) to observe Avalon MM bus transactions in real time.

### What You See in SignalTap

**Write transaction** (`Do_write_data`, alternating 0x55 / 0xAA):
```
Clock:       ┐ ┌ ┐ ┌ ┐ ┌ ┐ ┌ ┐ ┌
chipselect:  ──┐     ┌──────┐
write:       ──┐ ┌┐  ┌┐
address:     ──X─0x10─X─0x10─X
writedata:   ──X──0x55─X─0xAA─X
```

**Key measurement:** Inter-write gap = **3–5 clock cycles = 60–100 ns** at 50 MHz.

### Trigger Configuration

```
Trigger condition: (chipselect = 1) AND (write = 1)
Sample depth:      1024 samples
Clock:             CLOCK (50 MHz board clock)
```

---

## Lab 3 — Custom IP Integration

### IP_BGR — Colour Channel Reader

Maps the Avalon MM bus directly to internal Verilog registers:

```verilog
// Simplified read logic
always @(*) begin
    if (Cpu_ChipSel && Cpu_Read)
        case (Cpu_Addrs)
            0: Cpu_DataRd = bgr_register;   // 0x00BBGGRR
            1: Cpu_DataRd = live_counter;   // 8-bit free-running
        endcase
end
```

### IP_TOGGLE — Programmable Square Wave

```
Period register [0] = 12 500 000  →  f = 50 MHz / 12.5M = 4 Hz (0.25 s)
High register   [1] =  6 250 000  →  50% duty cycle
Low  register   [2] =  6 250 000
Enable          [3] = 1
```

### Avalon Signal → Verilog Port Mapping

| Avalon Signal | IP Port | Direction |
|---|---|---|
| `address` | `Cpu_Addrs` | CPU → IP |
| `chipselect` | `Cpu_ChipSel` | CPU → IP |
| `write` | `Cpu_Write` | CPU → IP |
| `read` | `Cpu_Read` | CPU → IP |
| `writedata` | `Cpu_DataWr` | CPU → IP |
| `readdata` | `Cpu_DataRd` | IP → CPU |

---

## Lab 4 — Video Camera & Image Processing

### Goal
Process a live camera feed on Nios II, implementing increasingly optimised image processing algorithms and benchmarking them.

### Image Pipeline

```
Camera (832×484)
      │  BGR pixels → DRAM framebuffer
      ▼
  Left half of LCD  ←──── source pixels (FEN: 384×250)
      │
      │  My_Copy() / Convert_BlackAndWhite() / Improve_Contrast()
      ▼
  Right half of LCD ←──── processed pixels (DST_DEBPIX = +400 offset)
```

### Pixel Format

Pixels are stored as `uint32` in `0x00BBGGRR` format:
```c
b = (pixel >> 16) & 0xFF;
g = (pixel >>  8) & 0xFF;
r =  pixel        & 0xFF;
```

### Luminance Formula (BT.601)

```
Y = 0.299·R + 0.587·G + 0.114·B          // floating-point

Y = (77·R + 150·G + 29·B) >> 8           // Q8 fixed-point integer
    ↑ coefficients = round(coef × 256)
    77 + 150 + 29 = 256 = 2^8  ✓
```

### Contrast Enhancement

```
new_pixel = (Y − Y_min) × 255 / (Y_max − Y_min)
```
Implemented as two passes: one to find min/max, one to stretch.

### Performance Comparison (representative)

| Configuration | Images/sec |
|---|---|
| Nios II/e · Float · DRAM | ~0.5 |
| Nios II/e · Integer · DRAM | ~2 |
| Nios II/e · Integer · SRAM | ~4 |
| Nios II/f · Integer · SRAM | ~12 |
| Nios II/f · Hard IP · SRAM | ~25+ |

---

## Getting Started

### Prerequisites

- Intel Quartus Prime **18.1** (Standard or Lite edition)
- Nios II Software Build Tools for Eclipse (bundled with Quartus)
- DE10-Lite or DE10-Standard board + USB-Blaster cable

### Step-by-step Workflow

```
1. PLATFORM DESIGNER
   File → New → QSYS System
   Add components → Connect buses → Assign Base Addresses
   Generate HDL (Verilog)

2. QUARTUS II
   Project → Add/Remove Files → add MyProc.qip
   Insert → Symbol → MyProc.bsf
   Add I/O pins, name them, connect
   Processing → Start Compilation
   Assignments → Pin Planner → assign physical pins
   Compile again
   Tools → Programmer → Start (JTAG mode)

3. NIOS II ECLIPSE
   Tools → Nios II Software Build Tools for Eclipse
   File → Nios II Application and BSP from Template
   Select MyProc.sopcinfo, project name, Hello World template
   Replace hello_world.c with lab source file
   Run → Run As → Nios II Hardware
```

### Changing Processor Speed (Lab 1 Q3b / Lab 4 Q13)

In Platform Designer, double-click `Processor` → change **Nios II Core** from `/e` to `/f` → Save → Generate HDL → Update symbols in Quartus → Recompile → Reprogram board → Regenerate BSP in Eclipse.

### Moving Code to On-Chip SRAM (Lab 4 Q4)

In Eclipse: right-click `*_bsp` → Nios II → BSP Editor → Linker Script → set **all sections** to `Mem_OnChip` → Regenerate BSP. Execution speed improves dramatically because on-chip SRAM has zero wait states vs DRAM.

---

## Concepts Reference

### Nios II Variants

| | /e (Economy) | /f (Fast) |
|---|---|---|
| Pipeline | 1-stage | 5-stage |
| HW Multiplier | ✗ | ✓ |
| HW Barrel Shift | ✗ | ✓ |
| Branch Predictor | ✗ | ✓ |
| Typical multiply | ~150 cycles | ~4 cycles |

### Avalon MM Transaction

A single memory-mapped write:
1. CPU asserts `chipselect`, `write`, drives `address` and `writedata`
2. Peripheral samples on clock edge
3. If `waitrequest` not asserted → transaction completes in **1 cycle**

### Q8 Fixed-Point Arithmetic

Encode float `f` as integer `f × 256`, compute in integers, right-shift by 8 to recover:
```c
// 0.299 → 77,   0.587 → 150,   0.114 → 29   (sum = 256 = 2^8)
int lum = (77*r + 150*g + 29*b) >> 8;
```
Eliminates FPU dependency — critical on Nios II/e which has no hardware float unit.

---

## Author

**Ketul Sanjaykumar Patel**  
MSc Embedded Systems — ISEP Paris  
GitHub: [github.com/ketul-Sanjaykumar-Patel](https://github.com/ketul-Sanjaykumar-Patel)

---

## License

Source code in this repository is provided for educational reference.  
Lab documentation © ISEP / course instructors.
