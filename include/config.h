#ifndef CONFIG_H
#define CONFIG_H

// ===== I2C configuration =====
#define I2C_MASTER_SCL_IO           22      // GPIO for I2C SCL (adjust per schematic)
#define I2C_MASTER_SDA_IO           21      // GPIO for I2C SDA (adjust per schematic)
#define I2C_MASTER_PORT             I2C_NUM_0
#define I2C_MASTER_FREQ_HZ          400000  // 400kHz
#define TAS2563_I2C_ADDR            0x4C    // Common for TAS2563 when ADR pin pulled appropriately. Verify on PCB.

// ===== I2S configuration =====
#define I2S_SAMPLE_RATE             48000   // Safe default for many audio chains
#define I2S_SAMPLE_BITS             16
#define I2S_PORT                    I2S_NUM_0
#define I2S_BCK_PIN                 26      // BCLK
#define I2S_WS_PIN                  25      // LRCLK/WS
#define I2S_DO_PIN                  27      // DOUT from ESP32 to amp
#define I2S_MCLK_PIN                I2S_GPIO_UNUSED // Use external MCLK if your TAS clocking requires it

// Slot mode/channel format
#define I2S_MONO_LEFT               1       // 1: mono-left; 0: stereo

// ===== Tasks / RTOS =====
#define STACK_SZ_APP_MAIN           4096
#define STACK_SZ_TAS_TASK           4096
#define STACK_SZ_AUDIO_TASK         6144
#define TASK_PRIO_APP_MAIN          5
#define TASK_PRIO_TAS               6
#define TASK_PRIO_AUDIO             6

// ===== Demo behavior =====
#define DEMO_INITIAL_VOLUME         0x50    // Mid-level. Scale per TAS datasheet mapping.
#define DEMO_VOLUME_STEP            0x10
#define DEMO_TONE_FREQ_HZ           440     // A4
#define DEMO_TONE_MS                800
#define DEMO_PAUSE_MS               200

#endif // CONFIG_H
