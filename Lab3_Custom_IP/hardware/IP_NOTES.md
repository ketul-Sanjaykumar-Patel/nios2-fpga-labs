# Lab 3 — Custom IP Integration Notes

## IP_BGR — Colour Channel Reader

### Verilog Module: `IP_BGR.v`

An Avalon MM slave that exposes a BGR pixel register
and a live hardware counter to the CPU.

### Avalon Signal Mapping

| Verilog Port | Avalon Bus Signal | Direction |
|---|---|---|
| `Cpu_Addrs` | `address` | Input |
| `Cpu_ChipSel` | `chipselect` | Input |
| `Cpu_Write` | `write` | Input |
| `Cpu_Read` | `read` | Input |
| `Cpu_DataWr` | `writedata` | Input |
| `Cpu_DataRd` | `readdata` | Output |

### Register Map

| Address | Read | Write |
|---|---|---|
| 0 | BGR pixel register | Store BGR value (0x00BBGGRR) |
| 1 | Live 8-bit hardware counter | — |

### Platform Designer Integration

1. `File → New → Verilog HDL File` → paste `IP_BGR.v` → save
2. `File → Create/Update → Create Symbol File`
3. Open Platform Designer → IP Catalog → Project → New Component
4. Files tab: add `IP_BGR.v` → Analyze Synthesize Files
5. Signals & Interfaces tab: assign Avalon MM Slave signals
6. Connect to `Processor.data_master` only (no instruction master)
7. Assign Base Address → Generate HDL → Update symbol in Quartus

---

## IP_TOGGLE — Programmable Square Wave Generator

### Verilog Module: `IP_TOGGLE.v`

Generates a software-controlled square wave on `Out_Led[3..0]`.

### Register Map

| Address | Write | Read |
|---|---|---|
| 0 | Total period (clock cycles) | Period value |
| 1 | High duration (clock cycles) | High-state elapsed count* |
| 2 | Low duration (clock cycles) | Low-state elapsed count* |
| 3 | Enable (1=run, 0=stop) | Enable state |

\* Read of counters requires the Q9 Verilog modification.

### Timing Examples at 50 MHz

| Desired Period | Register 0 Value |
|---|---|
| 0.25 s | 12 500 000 |
| 0.50 s | 25 000 000 |
| 1.00 s | 50 000 000 |

### Platform Designer Integration

Same procedure as IP_BGR, but also:
- Add a **vconduit** interface for `Out_Led[3..0]`
- Export conduit → appears as new output pin in Quartus schematic
- Assign to LED pins via Pin Planner
