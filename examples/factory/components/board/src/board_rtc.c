/*
 * SPDX-FileCopyrightText: 2026 Waveshare
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include <stdbool.h>
#include <stdint.h>
#include <string.h>
#include <sys/time.h>
#include "driver/i2c_master.h"
#include "esp_board_manager_includes.h"
#include "esp_check.h"
#include "board_rtc.h"

#if __has_include("gen_board_device_custom.h")
#include "gen_board_device_custom.h"
#else
typedef struct {
    const char *name;
    const char *type;
    const char *chip;
    int8_t       i2c_addr;
    int8_t       int_gpio_num;
    uint8_t      peripheral_count;
    const char  *peripheral_names[4];
} dev_custom_rtc_config_t;
#endif

#if __has_include("pcf85063a.h")
#include "pcf85063a.h"

#define BOARD_RTC_DEV_NAME        "rtc"
#define BOARD_RTC_I2C_PERIPH_NAME ESP_BOARD_PERIPH_NAME_I2C_MASTER

static const char *TAG = "board_rtc";

static pcf85063a_dev_t s_rtc_dev;
static const char *s_i2c_periph_name;
static bool s_rtc_initialized;

esp_err_t board_rtc_init(void)
{
    if (s_rtc_initialized) {
        return ESP_OK;
    }

    if (!esp_board_manager_check_name(BOARD_RTC_DEV_NAME)) {
        ESP_LOGW(TAG, "Device %s is not configured in board manager", BOARD_RTC_DEV_NAME);
        return ESP_ERR_NOT_SUPPORTED;
    }

    dev_custom_rtc_config_t *cfg = NULL;
    esp_err_t ret = esp_board_manager_get_device_config(BOARD_RTC_DEV_NAME, (void **)&cfg);
    if (ret != ESP_OK) {
        ESP_LOGW(TAG, "Get %s config failed (%s), using defaults", BOARD_RTC_DEV_NAME, esp_err_to_name(ret));
    }

    const char *periph_name = (cfg && cfg->peripheral_count > 0 && cfg->peripheral_names[0])
                            ? cfg->peripheral_names[0]
                            : BOARD_RTC_I2C_PERIPH_NAME;
    const uint8_t i2c_addr = (cfg && cfg->i2c_addr > 0) ? (uint8_t)cfg->i2c_addr : PCF85063A_ADDRESS;

    void *bus_handle = NULL;
    ESP_RETURN_ON_ERROR(esp_board_periph_ref_handle(periph_name, &bus_handle), TAG,
                        "Acquire %s handle failed", periph_name);
    if (!bus_handle) {
        (void)esp_board_periph_unref_handle(periph_name);
        return ESP_ERR_INVALID_STATE;
    }

    memset(&s_rtc_dev, 0, sizeof(s_rtc_dev));
    ret = pcf85063a_init(&s_rtc_dev, (i2c_master_bus_handle_t)bus_handle, i2c_addr);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Initialize PCF85063A at 0x%02X failed (%s)", i2c_addr, esp_err_to_name(ret));
        (void)esp_board_periph_unref_handle(periph_name);
        memset(&s_rtc_dev, 0, sizeof(s_rtc_dev));
        return ret;
    }

    s_i2c_periph_name = periph_name;
    s_rtc_initialized = true;
    return ESP_OK;
}

esp_err_t board_rtc_deinit(void)
{
    if (!s_rtc_initialized) {
        return ESP_OK;
    }

    esp_err_t rm_ret = ESP_OK;
    if (s_rtc_dev.dev_handle) {
        rm_ret = i2c_master_bus_rm_device(s_rtc_dev.dev_handle);
    }

    const char *periph_name = s_i2c_periph_name ? s_i2c_periph_name : BOARD_RTC_I2C_PERIPH_NAME;
    s_rtc_initialized = false;
    s_i2c_periph_name = NULL;
    memset(&s_rtc_dev, 0, sizeof(s_rtc_dev));

    esp_err_t unref_ret = esp_board_periph_unref_handle(periph_name);
    return rm_ret != ESP_OK ? rm_ret : unref_ret;
}

esp_err_t board_rtc_get_time(struct tm *time_info)
{
    ESP_RETURN_ON_FALSE(time_info, ESP_ERR_INVALID_ARG, TAG, "Invalid time_info pointer");
    ESP_RETURN_ON_FALSE(s_rtc_initialized, ESP_ERR_INVALID_STATE, TAG, "RTC is not initialized");

    pcf85063a_datetime_t dt = {0};
    ESP_RETURN_ON_ERROR(pcf85063a_get_time_date(&s_rtc_dev, &dt), TAG, "Read PCF85063A time failed");

    if (dt.year < 1970 || dt.year > 2099 || dt.month < 1 || dt.month > 12 ||
            dt.day < 1 || dt.day > 31 || dt.dotw > 6 ||
            dt.hour > 23 || dt.min > 59 || dt.sec > 59) {
        return ESP_ERR_INVALID_RESPONSE;
    }

    *time_info = (struct tm) {
        .tm_year = dt.year - 1900,
        .tm_mon = dt.month - 1,
        .tm_mday = dt.day,
        .tm_wday = dt.dotw,
        .tm_hour = dt.hour,
        .tm_min = dt.min,
        .tm_sec = dt.sec,
        .tm_isdst = -1,
    };
    return ESP_OK;
}

esp_err_t board_rtc_set_time(const struct tm *time_info)
{
    ESP_RETURN_ON_FALSE(time_info, ESP_ERR_INVALID_ARG, TAG, "Invalid time_info pointer");
    ESP_RETURN_ON_FALSE(s_rtc_initialized, ESP_ERR_INVALID_STATE, TAG, "RTC is not initialized");

    if (time_info->tm_year < 70 || time_info->tm_year > 199 ||
            time_info->tm_mon < 0 || time_info->tm_mon > 11 ||
            time_info->tm_mday < 1 || time_info->tm_mday > 31 ||
            time_info->tm_wday < 0 || time_info->tm_wday > 6 ||
            time_info->tm_hour < 0 || time_info->tm_hour > 23 ||
            time_info->tm_min < 0 || time_info->tm_min > 59 ||
            time_info->tm_sec < 0 || time_info->tm_sec > 59) {
        return ESP_ERR_INVALID_ARG;
    }

    pcf85063a_datetime_t dt = {
        .year = (uint16_t)(time_info->tm_year + 1900),
        .month = (uint8_t)(time_info->tm_mon + 1),
        .day = (uint8_t)time_info->tm_mday,
        .dotw = (uint8_t)time_info->tm_wday,
        .hour = (uint8_t)time_info->tm_hour,
        .min = (uint8_t)time_info->tm_min,
        .sec = (uint8_t)time_info->tm_sec,
    };
    return pcf85063a_set_time_date(&s_rtc_dev, dt);
}

esp_err_t board_rtc_get_int_gpio(gpio_num_t *int_gpio)
{
    ESP_RETURN_ON_FALSE(int_gpio, ESP_ERR_INVALID_ARG, TAG, "Invalid int_gpio pointer");
    dev_custom_rtc_config_t *cfg = NULL;
    ESP_RETURN_ON_ERROR(esp_board_manager_get_device_config(BOARD_RTC_DEV_NAME, (void **)&cfg),
                        TAG, "Get %s config failed", BOARD_RTC_DEV_NAME);
    ESP_RETURN_ON_FALSE(cfg, ESP_ERR_INVALID_STATE, TAG, "Invalid %s config", BOARD_RTC_DEV_NAME);
    *int_gpio = (gpio_num_t)cfg->int_gpio_num;
    return ESP_OK;
}

esp_err_t board_rtc_sync_system_time(void)
{
    ESP_RETURN_ON_ERROR(board_rtc_init(), TAG, "Initialize RTC failed");

    struct tm rtc_tm = {0};
    ESP_RETURN_ON_ERROR(board_rtc_get_time(&rtc_tm), TAG, "Read RTC time failed");

    const int year = rtc_tm.tm_year + 1900;
    if (year < 2024 || year > 2099) {
        ESP_LOGW(TAG, "RTC time year %d is out of valid range, skip system time sync", year);
        return ESP_ERR_INVALID_RESPONSE;
    }

    struct tm tm_copy = rtc_tm;
    time_t epoch = mktime(&tm_copy);
    if (epoch < 0) {
        ESP_LOGW(TAG, "Convert RTC time to epoch failed");
        return ESP_ERR_INVALID_RESPONSE;
    }

    struct timeval tv = {
        .tv_sec = epoch,
        .tv_usec = 0,
    };
    if (settimeofday(&tv, NULL) != 0) {
        ESP_LOGW(TAG, "settimeofday failed");
        return ESP_FAIL;
    }

    ESP_LOGI(TAG, "System time synced from RTC: %04d-%02d-%02d %02d:%02d:%02d",
             year, rtc_tm.tm_mon + 1, rtc_tm.tm_mday,
             rtc_tm.tm_hour, rtc_tm.tm_min, rtc_tm.tm_sec);
    return ESP_OK;
}

#else

esp_err_t board_rtc_init(void)
{
    return ESP_ERR_NOT_SUPPORTED;
}

esp_err_t board_rtc_deinit(void)
{
    return ESP_ERR_NOT_SUPPORTED;
}

esp_err_t board_rtc_get_time(struct tm *time_info)
{
    if (time_info) {
        memset(time_info, 0, sizeof(*time_info));
    }
    return ESP_ERR_NOT_SUPPORTED;
}

esp_err_t board_rtc_set_time(const struct tm *time_info)
{
    (void)time_info;
    return ESP_ERR_NOT_SUPPORTED;
}

esp_err_t board_rtc_get_int_gpio(gpio_num_t *int_gpio)
{
    (void)int_gpio;
    return ESP_ERR_NOT_SUPPORTED;
}

esp_err_t board_rtc_sync_system_time(void)
{
    return ESP_ERR_NOT_SUPPORTED;
}

#endif
