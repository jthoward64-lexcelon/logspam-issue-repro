#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include <stdio.h>

static const char *TAG = "repro";

static void repro_burst_task(void *arg) {
  int counter = 0;
  for (;;) {
    /* Emit many log lines as fast as possible so the OS serial buffer fills
     * up and the monitor receives multiple frames in one read() call. */
    for (int i = 0; i < 50; i++) {
      ESP_LOGI(TAG, "burst message %d value=%d ratio=%.4f ptr=%p", counter, i, (float)i / 50.0f, (void *)(uintptr_t)i);
      counter++;
    }
    vTaskDelay(pdMS_TO_TICKS(10));
  }
}

void app_main(void) {
  ESP_LOGI(TAG, "starting binary log reproducer");

  TaskHandle_t h[4];
  xTaskCreate(repro_burst_task, "burst1", 4096, NULL, 5, &h[0]);
  xTaskCreate(repro_burst_task, "burst2", 4096, NULL, 5, &h[1]);
  xTaskCreate(repro_burst_task, "burst3", 4096, NULL, 5, &h[2]);
  xTaskCreate(repro_burst_task, "burst4", 4096, NULL, 5, &h[3]);
  vTaskDelay(pdMS_TO_TICKS(10000));
  for (int i = 0; i < 4; i++) {
    vTaskDelete(h[i]);
  }
  ESP_LOGI(TAG, "Done");
  while (1) {
    vTaskDelay(pdMS_TO_TICKS(1000));
  }
}
