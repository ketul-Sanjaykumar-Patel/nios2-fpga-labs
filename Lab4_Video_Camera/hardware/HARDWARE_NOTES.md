# Lab 4 — Video Camera Hardware Notes

## System Architecture

```
┌─────────────┐    Avalon Bus 1    ┌─────────────┐
│  Nios II    │◄──────────────────►│    SRAM     │
│  Processor  │         │          │  (on-chip)  │
└─────────────┘    ┌────┴────┐     └─────────────┘
                   │ Bridge  │
                   └────┬────┘
                        │ Avalon Bus 2
           ┌────────────┼────────────┐
           ▼                         ▼
    ┌─────────────┐          ┌─────────────┐
    │    DRAM     │          │  CAM/Screen │
    │ (framebuf.) │          │   IP block  │
    └─────────────┘          └─────────────┘
```

## Framebuffer Layout

```
Address offset 0         → left image  (source, FEN_NBPIX × FEN_NBLIN pixels)
Address offset DST_DEBPIX → right image (processed output, +400 columns)
```

## Camera Parameters (APP_CamParam.h)

| Constant | Value | Meaning |
|---|---|---|
| `CAM_NBPIX` | 832 | Full sensor width (columns) |
| `CAM_NBLIN` | 484 | Full sensor height (rows) |
| `FEN_NBPIX` | 384 | Display window width |
| `FEN_NBLIN` | 250 | Display window height |
| `DST_DEBPIX` | 400 | Right-image column offset |

## Pixel Format

Each pixel is one `uint32` in `0x00BBGGRR` format:
- Bits [7:0]   = Red channel
- Bits [15:8]  = Green channel
- Bits [23:16] = Blue channel
- Bits [31:24] = 0 (unused)

## Exposure Setting

`EXPO_TIME` in `CopyCam.c` — range `0x0800` to `0x6000`, step `0x0100` or `0x1000`.
Adjust for ambient lighting conditions at your workstation.
