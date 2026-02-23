#include "esp_log.h"
#include "esp_system.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include <stdio.h>

static const char *TAG = "repro";

#define MESSAGES_BEFORE_RESTART 300

static volatile int g_message_count = 0;

static void repro_burst_task(void *arg) {
  for (;;) {
    int n = __atomic_fetch_add(&g_message_count, 1, __ATOMIC_RELAXED);
    if (n >= MESSAGES_BEFORE_RESTART) {
      esp_restart();
    }
    ESP_LOGI(TAG, "msg %d val=%d ratio=%.6f addr=%p flag=%s extra=%d", n, n * 7, (double)n / (double)MESSAGES_BEFORE_RESTART, (void *)(uintptr_t)(n * 4),
             (n & 1) ? "odd" : "even", n ^ 0xABCD);
  }
}

void app_main(void) {
  ESP_LOGI(TAG, "binary log reproducer starting (will restart after %d messages)", MESSAGES_BEFORE_RESTART);

  for (int i = 0; i < 4; i++) {
    xTaskCreate(repro_burst_task, "burst", 4096, NULL, 5, NULL);
  }
}
