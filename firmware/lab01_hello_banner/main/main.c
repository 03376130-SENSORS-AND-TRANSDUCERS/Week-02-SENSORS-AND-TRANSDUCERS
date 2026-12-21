#include <stdio.h>
#include <inttypes.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_chip_info.h"
#include "esp_flash.h"
#include "lab_banner.h"

void app_main(void)
{
    // พิมพ์ใบปะหน้าประจำตัวนักศึกษาและหมายเลขบอร์ด
    print_lab_banner();

    printf("Hello world!\n");

    esp_chip_info_t chip_info;
    uint32_t flash_size;
    esp_chip_info(&chip_info);
    printf("This is %s chip with %d CPU core(s), revision v%d.%d\n",
           CONFIG_IDF_TARGET,
           chip_info.cores,
           chip_info.revision / 100,
           chip_info.revision % 100);

    if (esp_flash_get_size(NULL, &flash_size) == ESP_OK) {
        printf("%" PRIu32 "MB external flash\n", flash_size / (uint32_t)(1024 * 1024));
    }

    while (1) {
        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}
