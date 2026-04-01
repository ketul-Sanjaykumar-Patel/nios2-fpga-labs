# Lab 1 — Hardware Notes

## Platform Designer (QSYS) System: `MyProc.qsys`

### Components

| Name | IP | Role |
|---|---|---|
| `Clk_Cpu` | Clock Source | 50 MHz system clock |
| `Processor` | Nios II/e → /f | 32-bit RISC soft-core CPU |
| `Mem` | On-Chip Memory | 128 KB instruction + data RAM |
| `jtag_uart_0` | JTAG UART | Console I/O via USB-Blaster |
| `LedPio` | PIO (4-bit, OUT) | Controls 4 on-board LEDs |
| `SwitchPIO` | PIO (4-bit, IN) | Reads 4 slide switches |
| `DATA1PIO` | PIO (8-bit, OUT) | Operand 1 to LPM_MULT |
| `DATA2PIO` | PIO (8-bit, OUT) | Operand 2 to LPM_MULT / numerator to LPM_DIVIDE |
| `ResultPIO` | PIO (16-bit, IN) | Result from hard IP |
| `PerfCounter` | Performance Counter | Cycle-accurate timing (3 sections) |

### Avalon Bus Connections

```
Clk_Cpu  ──clk──► all components
reset    ──────► all components
Processor.data_master ──► all slaves
Processor.instruction_master ──► Mem, jtag_uart_0
jtag_uart_0.irq ──► Processor.d_irq[0]
LedPio.external_connection ──► exported as "ledpio"
SwitchPIO.external_connection ──► exported as "switch"
DATA1PIO.external_connection ──► exported as "data1"
DATA2PIO.external_connection ──► exported as "data2"
ResultPIO.external_connection ──► exported as "mul_res"
```

### Pin Assignments

#### DE10-Lite (MAX-10)
| Signal | FPGA Pin |
|---|---|
| CLOCK | PIN_P11 |
| RESET | PIN_B8 |
| LED[3] | PIN_B10 |
| LED[2] | PIN_A10 |
| LED[1] | PIN_A9 |
| LED[0] | PIN_A8 |
| SW[3] | PIN_C10 |
| SW[2] | PIN_C11 |
| SW[1] | PIN_D12 |
| SW[0] | PIN_C12 |

#### DE10-SoC (Cyclone V)
| Signal | FPGA Pin |
|---|---|
| CLOCK | PIN_AF14 |
| RESET | PIN_AA15 |
| LED[3] | PIN_AD24 |
| LED[2] | PIN_AC23 |
| LED[1] | PIN_AB23 |
| LED[0] | PIN_AA24 |
| SW[3] | PIN_AC30 |
| SW[2] | PIN_AB28 |
| SW[1] | PIN_Y27 |
| SW[0] | PIN_AB30 |

### Processor Configuration

- Reset Vector → `Mem.s1` (offset `0x00000000`)
- Exception Vector → `Mem.s1` (offset `0x00000020`)
- For performance tests: switch **Nios II/e → Nios II/f** in Platform Designer processor settings
