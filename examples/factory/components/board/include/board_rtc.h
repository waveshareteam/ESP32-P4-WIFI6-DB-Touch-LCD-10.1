/*
 * SPDX-FileCopyrightText: 2026 Waveshare
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#pragma once

#include <time.h>
#include "driver/gpio.h"
#include "esp_err.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Initialize the on-board PCF85063ATL RTC via esp_board_manager.
 *
 * Acquires a reference to the configured I2C master bus and registers the
 * PCF85063A device on the bus.
 *
 * @return
 *    - ESP_OK: Success
 *    - ESP_ERR_NOT_SUPPORTED: PCF85063A driver component or board device unavailable
 *    - Others: Initialization failed
 */
esp_err_t board_rtc_init(void);

/**
 * @brief Deinitialize the PCF85063ATL RTC and release the I2C bus reference.
 *
 * @return
 *    - ESP_OK: Success
 *    - ESP_ERR_NOT_SUPPORTED: PCF85063A driver component unavailable
 *    - Others: Deinitialization failed
 */
esp_err_t board_rtc_deinit(void);

/**
 * @brief Read the current date and time from the PCF85063ATL RTC.
 *
 * @param[out] time_info Pointer to struct tm to receive the current RTC time
 * @return
 *    - ESP_OK: Success
 *    - ESP_ERR_INVALID_ARG: time_info is NULL
 *    - ESP_ERR_INVALID_STATE: RTC is not initialized
 *    - ESP_ERR_INVALID_RESPONSE: RTC returned out-of-range fields
 *    - ESP_ERR_NOT_SUPPORTED: PCF85063A driver component unavailable
 *    - Others: I2C read failed
 */
esp_err_t board_rtc_get_time(struct tm *time_info);

/**
 * @brief Set the PCF85063ATL RTC date and time.
 *
 * @param[in] time_info Pointer to struct tm containing the date and time to set
 * @return
 *    - ESP_OK: Success
 *    - ESP_ERR_INVALID_ARG: time_info is NULL or contains out-of-range fields
 *    - ESP_ERR_INVALID_STATE: RTC is not initialized
 *    - ESP_ERR_NOT_SUPPORTED: PCF85063A driver component unavailable
 *    - Others: I2C write failed
 */
esp_err_t board_rtc_set_time(const struct tm *time_info);

/**
 * @brief Get the RTC interrupt GPIO from the board configuration.
 */
esp_err_t board_rtc_get_int_gpio(gpio_num_t *int_gpio);

/**
 * @brief Initialize the RTC if needed, validate its time, and sync system time.
 *
 * @return
 *    - ESP_OK: System time updated from RTC
 *    - ESP_ERR_INVALID_RESPONSE: RTC time is out of valid range (e.g. year < 2024)
 *    - Others: RTC initialization or read failed
 */
esp_err_t board_rtc_sync_system_time(void);

#ifdef __cplusplus
}
#endif
