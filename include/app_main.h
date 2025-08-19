#ifndef APP_MAIN_H
#define APP_MAIN_H

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/event_groups.h"

// Event bits to coordinate init between tasks
#define BIT_TAS_READY   (1 << 0)
#define BIT_I2S_READY   (1 << 1)

extern EventGroupHandle_t g_app_events;

void task_tas2563(void *arg);
void task_audio(void *arg);

#endif // APP_MAIN_H