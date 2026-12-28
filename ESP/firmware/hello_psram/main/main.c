/*
 * hello_psram: first program for the NULA DeepSleep ESP32-S3
 *
 * Prints the ESP-IDF version, chip info, flash size and PSRAM size,
 * then allocates 4 MB in PSRAM, writes a pattern and checks it.
 * Expected: Flash 8 MB, PSRAM 8.0 MB, "PSRAM test 4 MB: OK (0 errors)".
 */
#include <stdio.h>
#include <inttypes.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_chip_info.h"
#include "esp_flash.h"
#include "esp_psram.h"
#include "esp_heap_caps.h"
#include "esp_idf_version.h"
#include "esp_log.h"

static const char *TAG = "hello_psram";

static void print_chip_info(void)
{
    esp_chip_info_t chip;
    esp_chip_info(&chip);

    uint32_t flash_size = 0;
    esp_flash_get_size(NULL, &flash_size);

    ESP_LOGI(TAG, "ESP-IDF: %s", esp_get_idf_version());
    ESP_LOGI(TAG, "Chip: ESP32-S3, revision v%d.%d, %d cores",
             chip.revision / 100, chip.revision % 100, chip.cores);
    ESP_LOGI(TAG, "Flash: %" PRIu32 " MB", flash_size / (1024 * 1024));
}

static void print_memory_info(void)
{
    if (!esp_psram_is_initialized()) {
        ESP_LOGE(TAG, "PSRAM is NOT initialized! Check sdkconfig (CONFIG_SPIRAM_MODE_OCT).");
        return;
    }
    size_t psram = esp_psram_get_size();
    ESP_LOGI(TAG, "PSRAM: %zu B = %.1f MB", psram, psram / (1024.0 * 1024.0));
    ESP_LOGI(TAG, "Free internal RAM: %zu B",
             heap_caps_get_free_size(MALLOC_CAP_INTERNAL));
    ESP_LOGI(TAG, "Free PSRAM:        %zu B",
             heap_caps_get_free_size(MALLOC_CAP_SPIRAM));
}

/* Writes a pseudo-random pattern to 4 MB of PSRAM and checks it. */
static void psram_rw_test(void)
{
    const size_t bytes = 4 * 1024 * 1024;
    const size_t words = bytes / sizeof(uint32_t);

    uint32_t *buf = heap_caps_malloc(bytes, MALLOC_CAP_SPIRAM);
    if (buf == NULL) {
        ESP_LOGE(TAG, "Allocating 4 MB in PSRAM failed");
        return;
    }

    int64_t t0 = esp_log_timestamp();
    for (size_t i = 0; i < words; i++) {
        buf[i] = (uint32_t)i * 2654435761u;
    }
    size_t errors = 0;
    for (size_t i = 0; i < words; i++) {
        if (buf[i] != (uint32_t)i * 2654435761u) {
            errors++;
        }
    }
    int64_t t1 = esp_log_timestamp();

    ESP_LOGI(TAG, "PSRAM test 4 MB: %s (%zu errors, %" PRId64 " ms)",
             errors ? "FAILED" : "OK", errors, t1 - t0);
    heap_caps_free(buf);
}

void app_main(void)
{
    print_chip_info();
    print_memory_info();
    psram_rw_test();

    int n = 0;
    while (1) {
        ESP_LOGI(TAG, "still alive (%d)", n++);
        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}
