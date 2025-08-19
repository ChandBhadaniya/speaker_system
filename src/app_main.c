#include "app_main.h"
#include "config.h"
#include "tas2563.h"
#include "i2s_audio.h"
#include "tones.h"
#include "esp_log.h"

static const char *TAG = "APP";
EventGroupHandle_t g_app_events = NULL;

void app_main(void) {
    ESP_LOGI(TAG, "speaker_system starting (ESP-IDF v5.5)");
    g_app_events = xEventGroupCreate();

    xTaskCreate(task_tas2563,  "tas2563",  STACK_SZ_TAS_TASK,   NULL, TASK_PRIO_TAS,   NULL);
    xTaskCreate(task_audio,    "audio",    STACK_SZ_AUDIO_TASK, NULL, TASK_PRIO_AUDIO, NULL);
}
