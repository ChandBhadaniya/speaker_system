#include "tas2563.h"
#include "tas2563_regs.h"
#include "config.h"
#include "esp_log.h"
#include "app_main.h"

static const char *TAG = "TAS2563";

static bool s_bus_inited = false;

static esp_err_t i2c_master_write_bytes(uint8_t dev_addr, const uint8_t *data, size_t len) {
    i2c_cmd_handle_t cmd = i2c_cmd_link_create();
    i2c_master_start(cmd);
    i2c_master_write_byte(cmd, (dev_addr << 1) | I2C_MASTER_WRITE, true);
    i2c_master_write(cmd, (uint8_t *)data, len, true);
    i2c_master_stop(cmd);
    esp_err_t ret = i2c_master_cmd_begin(I2C_MASTER_PORT, cmd, pdMS_TO_TICKS(1000));
    i2c_cmd_link_delete(cmd);
    return ret;
}

static esp_err_t i2c_master_write_read(uint8_t dev_addr, const uint8_t *wdata, size_t wlen, uint8_t *rdata, size_t rlen) {
    i2c_cmd_handle_t cmd = i2c_cmd_link_create();
    i2c_master_start(cmd);
    i2c_master_write_byte(cmd, (dev_addr << 1) | I2C_MASTER_WRITE, true);
    if (wlen) i2c_master_write(cmd, (uint8_t *)wdata, wlen, true);
    i2c_master_start(cmd);
    i2c_master_write_byte(cmd, (dev_addr << 1) | I2C_MASTER_READ, true);
    if (rlen == 1) {
        i2c_master_read_byte(cmd, rdata, I2C_MASTER_LAST_NACK);
    } else {
        i2c_master_read(cmd, rdata, rlen, I2C_MASTER_LAST_NACK);
    }
    i2c_master_stop(cmd);
    esp_err_t ret = i2c_master_cmd_begin(I2C_MASTER_PORT, cmd, pdMS_TO_TICKS(1000));
    i2c_cmd_link_delete(cmd);
    return ret;
}

esp_err_t tas2563_bus_init(void) {
    if (s_bus_inited) return ESP_OK;
    i2c_config_t conf = {
        .mode = I2C_MODE_MASTER,
        .sda_io_num = I2C_MASTER_SDA_IO,
        .scl_io_num = I2C_MASTER_SCL_IO,
        .sda_pullup_en = GPIO_PULLUP_ENABLE,
        .scl_pullup_en = GPIO_PULLUP_ENABLE,
        .master.clk_speed = I2C_MASTER_FREQ_HZ,
    };
    ESP_ERROR_CHECK(i2c_param_config(I2C_MASTER_PORT, &conf));
    ESP_ERROR_CHECK(i2c_driver_install(I2C_MASTER_PORT, conf.mode, 0, 0, 0));
    s_bus_inited = true;
    return ESP_OK;
}

esp_err_t tas2563_select_book_page(uint8_t book, uint8_t page) {
    uint8_t b[2] = { TAS2563_REG_BOOK, book };
    i2c_master_write_bytes(TAS2563_I2C_ADDR, b, sizeof(b));
    uint8_t p[2] = { TAS2563_REG_PAGE, page };
    return i2c_master_write_bytes(TAS2563_I2C_ADDR, p, sizeof(p));
}

esp_err_t tas2563_read_u8(uint8_t reg, uint8_t *val) {
    return i2c_master_write_read(TAS2563_I2C_ADDR, &reg, 1, val, 1);
}

esp_err_t tas2563_write_u8(uint8_t reg, uint8_t val) {
    uint8_t b[2] = { reg, val };
    return i2c_master_write_bytes(TAS2563_I2C_ADDR, b, sizeof(b));
}

esp_err_t tas2563_init_sequence(void) {
    ESP_ERROR_CHECK_WITHOUT_ABORT(tas2563_bus_init());

    // Switch to default book/page where the basic control regs live.
    ESP_ERROR_CHECK(tas2563_select_book_page(TAS2563_BOOK_DEFAULT, TAS2563_PAGE_DEFAULT));

    // Optional: soft reset (confirm key if required by datasheet)
    // ESP_ERROR_CHECK(tas2563_write_u8(TAS2563_REG_RESET, 0x01));
    // vTaskDelay(pdMS_TO_TICKS(2));

    // Optional: power-up / unmute path (update register map when confirmed)
    // tas2563_write_u8(TAS2563_REG_PWR_CTRL, 0x01);
    // tas2563_write_u8(TAS2563_REG_MUTE_CTRL, 0x00);

    // Probe by reading device ID
    uint8_t id = 0;
    ESP_ERROR_CHECK(tas2563_get_device_id(&id));
    ESP_LOGI(TAG, "TAS2563 Device ID: 0x%02X", id);

    return ESP_OK;
}

esp_err_t tas2563_get_device_id(uint8_t *dev_id) {
    // Ensure correct book/page first
    ESP_ERROR_CHECK(tas2563_select_book_page(TAS2563_BOOK_DEFAULT, TAS2563_PAGE_DEFAULT));
    return tas2563_read_u8(TAS2563_REG_DEVICE_ID, dev_id);
}

esp_err_t tas2563_set_volume(uint8_t volume) {
    // Ensure correct book/page first
    ESP_ERROR_CHECK(tas2563_select_book_page(TAS2563_BOOK_DEFAULT, TAS2563_PAGE_DEFAULT));
    ESP_ERROR_CHECK_WITHOUT_ABORT(tas2563_write_u8(TAS2563_REG_DVC_PCM, volume));
    return ESP_OK;
}

esp_err_t tas2563_get_volume(uint8_t *volume) {
    ESP_ERROR_CHECK(tas2563_select_book_page(TAS2563_BOOK_DEFAULT, TAS2563_PAGE_DEFAULT));
    return tas2563_read_u8(TAS2563_REG_DVC_PCM, volume);
}

esp_err_t tas2563_set_mute(bool mute) {
    // Placeholder; update with actual mute register/bit
    (void)mute;
    return ESP_OK;
}

static void verify_volume(uint8_t expected) {
    uint8_t rd = 0xFF;
    if (tas2563_get_volume(&rd) == ESP_OK) {
        if (rd == expected) {
            ESP_LOGI(TAG, "Volume verify OK: 0x%02X", rd);
        } else {
            ESP_LOGW(TAG, "Volume mismatch: wrote 0x%02X, read 0x%02X", expected, rd);
        }
    } else {
        ESP_LOGE(TAG, "Failed to read back volume");
    }
}

void task_tas2563(void *arg) {
    (void)arg;
    ESP_ERROR_CHECK(tas2563_init_sequence());

    // Signal TAS ready
    xEventGroupSetBits(g_app_events, BIT_TAS_READY);

    // Initial volume and periodic ramp for demonstration
    uint8_t vol = DEMO_INITIAL_VOLUME;
    ESP_ERROR_CHECK(tas2563_set_volume(vol));
    verify_volume(vol);

    while (1) {
        vTaskDelay(pdMS_TO_TICKS(DEMO_TONE_MS + DEMO_PAUSE_MS));
        vol = (uint8_t)(vol + DEMO_VOLUME_STEP);
        if (vol < DEMO_VOLUME_STEP) vol = DEMO_VOLUME_STEP; // overflow guard
        if (vol > 0xF0) vol = 0x20;                          // wrap range
        if (tas2563_set_volume(vol) == ESP_OK) {
            verify_volume(vol);
        }
    }
}
