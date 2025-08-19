#include "i2s_audio.h"
#include "config.h"
#include "esp_log.h"
#include "driver/i2s_std.h"
#include "freertos/portmacro.h"
#include "app_main.h"
#include "tones.h"
#include <math.h>
#include <stdlib.h>

static const char *TAG = "I2S";
static i2s_chan_handle_t s_tx_chan = NULL;

esp_err_t i2s_audio_init(void) {
    i2s_chan_config_t chan_cfg = I2S_CHANNEL_DEFAULT_CONFIG(I2S_PORT, I2S_ROLE_MASTER);
    ESP_ERROR_CHECK(i2s_new_channel(&chan_cfg, &s_tx_chan, NULL));

    i2s_std_config_t std_cfg = {
        .clk_cfg = I2S_STD_CLK_DEFAULT_CONFIG(I2S_SAMPLE_RATE),
        .slot_cfg = I2S_STD_PHILIPS_SLOT_DEFAULT_CONFIG(I2S_SAMPLE_BITS, I2S_MONO_LEFT ? I2S_SLOT_MODE_MONO : I2S_SLOT_MODE_STEREO),
        .gpio_cfg = {
            .mclk = I2S_MCLK_PIN,
            .bclk = I2S_BCK_PIN,
            .ws   = I2S_WS_PIN,
            .dout = I2S_DO_PIN,
            .din  = I2S_GPIO_UNUSED,
            .invert_flags = {
                .mclk_inv = false,
                .bclk_inv = false,
                .ws_inv   = false,
            },
        },
    };

    ESP_ERROR_CHECK(i2s_channel_init_std_mode(s_tx_chan, &std_cfg));
    ESP_ERROR_CHECK(i2s_channel_enable(s_tx_chan));
    ESP_LOGI(TAG, "I2S initialized: %d Hz, %d-bit", I2S_SAMPLE_RATE, I2S_SAMPLE_BITS);
    return ESP_OK;
}

void i2s_play_tone_blocking(int freq_hz, int duration_ms) {
    const int samples_total = (I2S_SAMPLE_RATE * duration_ms) / 1000;
    const int chunk = 256; // stream in small chunks to avoid large allocations
    const float two_pi_f = 2.0f * 3.14159265358979323846f * (float)freq_hz / (float)I2S_SAMPLE_RATE;
    int written_total = 0;

    int16_t *buf = (int16_t *)malloc(sizeof(int16_t) * chunk);
    if (!buf) return;

    for (int n = 0; n < samples_total; ) {
        int this_chunk = (samples_total - n) > chunk ? chunk : (samples_total - n);
        for (int i = 0; i < this_chunk; ++i) {
            float s = sinf(two_pi_f * (float)(n + i));
            int16_t sample = (int16_t)(s * 32767.0f);
            buf[i] = sample;
        }
        size_t written = 0;
        i2s_channel_write(s_tx_chan, buf, this_chunk * sizeof(int16_t), &written, portMAX_DELAY);
        n += this_chunk;
        written_total += written;
    }
    free(buf);
    ESP_LOGD(TAG, "Tone %d Hz, %d ms written %d bytes", freq_hz, duration_ms, written_total);
}

void task_audio(void *arg) {
    (void)arg;
    ESP_ERROR_CHECK(i2s_audio_init());
    xEventGroupSetBits(g_app_events, BIT_I2S_READY);

    // Wait for TAS to be ready before playing (helps lab bring-up)
    xEventGroupWaitBits(g_app_events, BIT_TAS_READY, pdFALSE, pdTRUE, portMAX_DELAY);

    // Play demo tone list repeatedly
    while (1) {
        for (int i = 0; i < g_demo_tone_count; ++i) {
            i2s_play_tone_blocking(g_demo_tones[i].freq_hz, g_demo_tones[i].duration_ms);
            vTaskDelay(pdMS_TO_TICKS(DEMO_PAUSE_MS));
        }
    }
}
