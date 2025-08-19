#ifndef I2S_AUDIO_H
#define I2S_AUDIO_H

#include "esp_err.h"

esp_err_t i2s_audio_init(void);
void i2s_play_tone_blocking(int freq_hz, int duration_ms);

#endif // I2S_AUDIO_H
