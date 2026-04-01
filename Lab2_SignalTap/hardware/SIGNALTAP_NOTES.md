# Lab 2 — SignalTap Setup Notes

## System: `System2M.qsys`

### Components

| Name | IP | Notes |
|---|---|---|
| `CLK_CPU` | Clock Source | 50 MHz |
| `NIOS2_CPU` | Nios II | Processor |
| `OnChip_Mem` | On-Chip Memory | 128 KB |
| `TST_IP` | IP_Mem (custom) | 256-word memory, 8-bit address |
| `jtag_uart_0` | JTAG UART | Console |

### IP_Mem Avalon Slave Interface

| Signal | Width | Direction |
|---|---|---|
| `address` | 8 | Input |
| `chipselect` | 1 | Input |
| `read` | 1 | Input |
| `write` | 1 | Input |
| `readdata` | 32 | Output |
| `writedata` | 32 | Input |

### SignalTap Configuration

```
Clock:         CLOCK (50 MHz)
Sample Depth:  1024
Trigger:       chipselect = HIGH  AND  write = HIGH
Signals:       IP_Mem:Tst_ip → chipselect, read, write,
                                address[7..0], readdata[31..0],
                                writedata[31..0]
```

### Avalon Bus Timing (observed in SignalTap)

A single write transaction takes **3–5 clock cycles** at 50 MHz = **60–100 ns**.

Read waveforms show:
- `chipselect` HIGH for duration of transaction
- `read`/`write` HIGH for exactly 1 clock cycle (single-cycle transfer)
- `address` stable before and during transaction
- `readdata` valid on the clock edge following `chipselect` + `read`
