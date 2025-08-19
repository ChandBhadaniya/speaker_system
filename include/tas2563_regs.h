#ifndef TAS2563_REGS_H
#define TAS2563_REGS_H

// TAS2563 uses Book/Page addressing. We expose helpers + a subset of commonly used registers.
// IMPORTANT: Confirm these with the TAS2563 datasheet revision you're using.
// If your schematic ties certain pins or uses different book/page, update accordingly.

#define TAS2563_REG_BOOK            0x00
#define TAS2563_REG_PAGE            0x01

// Example: Common device ID location (placeholder; verify).
#define TAS2563_REG_DEVICE_ID       0x02   // TODO: confirm exact addr via datasheet. Some variants use book 0x00, page 0x00.

// Digital Volume Control (PCM path) — placeholder address.
#define TAS2563_REG_DVC_PCM         0x51   // TODO: confirm; some docs cite 0x4C..0x52 range for DVC/AGC.

// Soft reset, power, mute (placeholders — update with correct book/page/reg values as per datasheet)
#define TAS2563_REG_RESET           0x7F   // Writing specific key may soft reset
#define TAS2563_REG_PWR_CTRL        0x0D
#define TAS2563_REG_MUTE_CTRL       0x10

// Book/Page presets for common bank (adjust if needed)
#define TAS2563_BOOK_DEFAULT        0x00
#define TAS2563_PAGE_DEFAULT        0x00

#endif // TAS2563_REGS_H
