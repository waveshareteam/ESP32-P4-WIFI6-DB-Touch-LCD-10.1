/*
 * SPDX-FileCopyrightText: 2026 Waveshare
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include <stdio.h>

#include "esp_board_manager_includes.h"
#include "esp_err.h"
#include "esp_log.h"
#include "esp_lv_adapter.h"
#include "lvgl.h"

#include "gpio_monitor.h"

#if !CONFIG_ESP_BOARD_DEV_DISPLAY_LCD_SUB_DSI_SUPPORT
#error "Board Manager DSI display support is required"
#endif

#define LCD_ROTATION                    ESP_LV_ADAPTER_ROTATE_0
// board_devices.yaml allocates three DPI frame buffers for this mode
#define LCD_TEAR_AVOID_MODE             ESP_LV_ADAPTER_TEAR_AVOID_MODE_TRIPLE_PARTIAL

#define GPIO_MONITOR_NAME_LEN 8

// GPIOs routed to the expansion header
static const gpio_num_t s_header_gpios[] = {
    GPIO_NUM_32,
    GPIO_NUM_33,
    GPIO_NUM_49,
    GPIO_NUM_50,
    GPIO_NUM_51,
    GPIO_NUM_36,
    GPIO_NUM_5,
    GPIO_NUM_4,
    GPIO_NUM_3,
    GPIO_NUM_2,
    GPIO_NUM_47,
    GPIO_NUM_46,
    GPIO_NUM_48,
};

#define HEADER_GPIO_COUNT (sizeof(s_header_gpios) / sizeof(s_header_gpios[0]))

static gpio_monitor_pin_config_t s_gpio_pins[HEADER_GPIO_COUNT];
static char s_gpio_pin_names[HEADER_GPIO_COUNT][GPIO_MONITOR_NAME_LEN];

static const char *TAG = "gpio_monitor_main";

static esp_err_t gpio_monitor_init_from_header(void)
{
    for (size_t i = 0; i < HEADER_GPIO_COUNT; i++) {
        snprintf(s_gpio_pin_names[i], sizeof(s_gpio_pin_names[i]), "GPIO%d", s_header_gpios[i]);
        s_gpio_pins[i] = (gpio_monitor_pin_config_t) {
            .name = s_gpio_pin_names[i],
            .gpio_num = s_header_gpios[i],
            .pull_up_en = GPIO_PULLUP_DISABLE,
            .pull_down_en = GPIO_PULLDOWN_ENABLE,
            .initial_level = 0,
        };
    }

    const gpio_monitor_config_t config = {
        .pins = s_gpio_pins,
        .pin_count = HEADER_GPIO_COUNT,
        .initial_mode = GPIO_MODE_INPUT,
        .refresh_period_ms = 100,
    };
    return gpio_monitor_init(&config);
}

static lv_display_t *lcd_display_start(void)
{
    // The display device also brings up the shared i2c_master bus used by the GT911
    ESP_ERROR_CHECK(esp_board_manager_init_device_by_name(ESP_BOARD_DEVICE_NAME_DISPLAY_LCD));

    dev_display_lcd_handles_t *lcd = NULL;
    dev_display_lcd_config_t *lcd_config = NULL;
    ESP_ERROR_CHECK(esp_board_manager_get_device_handle(ESP_BOARD_DEVICE_NAME_DISPLAY_LCD, (void **)&lcd));
    ESP_ERROR_CHECK(esp_board_manager_get_device_config(ESP_BOARD_DEVICE_NAME_DISPLAY_LCD, (void **)&lcd_config));
    ESP_ERROR_CHECK(lcd && lcd->panel_handle && lcd_config ? ESP_OK : ESP_ERR_INVALID_STATE);

    const esp_lv_adapter_config_t adapter_config = ESP_LV_ADAPTER_DEFAULT_CONFIG();
    ESP_ERROR_CHECK(esp_lv_adapter_init(&adapter_config));
    esp_lv_adapter_display_config_t display_config = ESP_LV_ADAPTER_DISPLAY_MIPI_DEFAULT_CONFIG(
                lcd->panel_handle, lcd->io_handle, lcd_config->lcd_width, lcd_config->lcd_height, LCD_ROTATION);
    display_config.tear_avoid_mode = LCD_TEAR_AVOID_MODE;
    lv_display_t *display = esp_lv_adapter_register_display(&display_config);
    ESP_ERROR_CHECK(display ? ESP_OK : ESP_FAIL);

    // The board manager probes both GT911 addresses (0x5D / 0x14)
    dev_lcd_touch_handles_t *touch = NULL;
    if (esp_board_manager_init_device_by_name(ESP_BOARD_DEVICE_NAME_LCD_TOUCH) == ESP_OK
            && esp_board_manager_get_device_handle(ESP_BOARD_DEVICE_NAME_LCD_TOUCH, (void **)&touch) == ESP_OK
            && touch && touch->touch_handle) {
        const esp_lv_adapter_touch_config_t touch_config = ESP_LV_ADAPTER_TOUCH_DEFAULT_CONFIG(display,
                                                                                               touch->touch_handle);
        ESP_ERROR_CHECK(esp_lv_adapter_register_touch(&touch_config) ? ESP_OK : ESP_FAIL);
    } else {
        ESP_LOGW(TAG, "GT911 not found, continuing without touch");
    }

    ESP_ERROR_CHECK(esp_lv_adapter_start());
    return display;
}

void app_main(void)
{
    /* Configure GPIOs first; the display init may reclaim pins it uses. */
    ESP_ERROR_CHECK(gpio_monitor_init_from_header());
    lv_display_t *display = lcd_display_start();
    // Backlight comes up at default_percent from board_devices.yaml
    ESP_ERROR_CHECK(esp_board_manager_init_device_by_name(ESP_BOARD_DEVICE_NAME_LCD_BRIGHTNESS));

    ESP_ERROR_CHECK(esp_lv_adapter_lock(-1));
    lv_display_set_default(display);
    ESP_ERROR_CHECK(gpio_monitor_start_ui());
    esp_lv_adapter_unlock();
}
