#ifndef TAS2563_H
#define TAS2563_H

#include "driver/i2c.h"
#include "esp_err.h"
#include <stdbool.h>
#include <stdint.h>

// Public API for TAS2563 low-level control.

esp_err_t tas2563_bus_init(void);
esp_err_t tas2563_select_book_page(uint8_t book, uint8_t page);
esp_err_t tas2563_read_u8(uint8_t reg, uint8_t *val);
esp_err_t tas2563_write_u8(uint8_t reg, uint8_t val);

esp_err_t tas2563_init_sequence(void);
esp_err_t tas2563_get_device_id(uint8_t *dev_id);

// Volume (0x00..0xFF depending on mapping; verify effective range in your config)
esp_err_t tas2563_set_volume(uint8_t volume);
esp_err_t tas2563_get_volume(uint8_t *volume);

// Optional convenience
esp_err_t tas2563_set_mute(bool mute);

#endif // TAS2563_H
