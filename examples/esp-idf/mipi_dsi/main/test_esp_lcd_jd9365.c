/*
 * SPDX-FileCopyrightText: 2024 Espressif Systems (Shanghai) CO LTD
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include "esp_board_manager_includes.h"
#include "esp_err.h"
#include "esp_lcd_mipi_dsi.h"
#include "esp_log.h"

#if !CONFIG_ESP_BOARD_DEV_DISPLAY_LCD_SUB_DSI_SUPPORT
#error "Board Manager DSI display support is required"
#endif

static const char *TAG = "jd9365_test";

void app_main(void)
{
    ESP_LOGI(TAG, "Initialize LCD device");
    esp_err_t ret = esp_board_manager_init_device_by_name(ESP_BOARD_DEVICE_NAME_DISPLAY_LCD);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Failed to initialize display: %s", esp_err_to_name(ret));
        return;
    }

    dev_display_lcd_handles_t *lcd = NULL;
    dev_display_lcd_config_t *lcd_config = NULL;
    ESP_ERROR_CHECK(esp_board_manager_get_device_handle(ESP_BOARD_DEVICE_NAME_DISPLAY_LCD, (void **)&lcd));
    ESP_ERROR_CHECK(esp_board_manager_get_device_config(ESP_BOARD_DEVICE_NAME_DISPLAY_LCD, (void **)&lcd_config));
    ESP_ERROR_CHECK(lcd && lcd->panel_handle && lcd_config ? ESP_OK : ESP_ERR_INVALID_STATE);
    ESP_LOGI(TAG, "Display %s: %dx%d, %d bpp", lcd_config->chip, lcd_config->lcd_width, lcd_config->lcd_height,
             lcd_config->bits_per_pixel);

    // Backlight comes up at default_percent from board_devices.yaml
    ret = esp_board_manager_init_device_by_name(ESP_BOARD_DEVICE_NAME_LCD_BRIGHTNESS);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Failed to turn on display backlight: %s", esp_err_to_name(ret));
    }

    ESP_LOGI(TAG, "Show color bar pattern drawn by hardware");
    ret = esp_lcd_dpi_panel_set_pattern(lcd->panel_handle, MIPI_DSI_PATTERN_BAR_VERTICAL);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Failed to show color bar: %s", esp_err_to_name(ret));
    }
}
