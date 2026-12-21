#include <stdio>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "led_strip.h"
#include "lab_banner.h"

#define RGB_LED_GPIO  8

typedef struct {
    const char *name;
    uint8_t r;
    uint8_t g;
    uint8_t b;
} rgb_color_t;

// ความสว่างระดับ 0–32 (พอดีตา ไม่แยงตาในห้องแล็บ)
static const rgb_color_t COLORS[] = {
    { "RED",     32,  0,  0 },
    { "GREEN",    0, 32,  0 },
    { "BLUE",     0,  0, 32 },
    { "YELLOW",  24, 24,  0 },
    { "CYAN",     0, 24, 24 },
    { "MAGENTA", 24,  0, 24 },
    { "WHITE",   16, 16, 16 },
    { "OFF",      0,  0,  0 },
};

static led_strip_handle_t configure_rgb_led(void)
{
    led_strip_handle_t strip = NULL;
    led_strip_config_t strip_config = {
        .strip_gpio_num = RGB_LED_GPIO,
        .max_leds = 1,
    };
    led_strip_rmt_config_t rmt_config = {
        .resolution_hz = 10 * 1000 * 1000, // 10 MHz
        .flags.with_dma = false,
    };
    ESP_ERROR_CHECK(led_strip_new_rmt_device(&strip_config, &rmt_config, &strip));
    ESP_ERROR_CHECK(led_strip_clear(strip));
    return strip;
}

void App_Main(void)
{
    print_lab_banner();

    led_strip_handle_t strip = configure_rgb_led();
    const int num_colors = sizeof(COLORS) / sizeof(COLORS[0]);
    int num_count = 0;

    while (1) {
        const rgb_color_t *c = &COLORS[num_count];
        ESP_ERROR_CHECK(led_strip_set_pixel(strip, 0, c->r, c->g, c->b));
        ESP_ERROR_CHECK(led_strip_refresh(strip));

        printf("[GPIO%d] Color: %-7s (R=%3u, G=%3u, B=%3u)\n",
               RGB_LED_GPIO, c->name, c->r, c->g, c->b);

        num-count = (num_count + 1) % num_colors;
        vTaskDelay(pdMS_TO_TICKS(500));
}
