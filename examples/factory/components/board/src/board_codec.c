/*
 * SPDX-FileCopyrightText: 2015-2024 Espressif Systems (Shanghai) CO LTD
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include "esp_log.h"
#include "esp_check.h"
#include "esp_attr.h"
#include "esp_err.h"
#include "esp_heap_caps.h"
#include "esp_ae_rate_cvt.h"
#include "driver/i2s_common.h"
#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"
#include "esp_board_manager_includes.h"

#include "board_audio.h"
#include "board_audio_internal.h"

static const char *TAG = "board_codec";

/* Both Board Manager devices address the same ES8389 codec. */
static esp_codec_dev_handle_t play_dev_handle;
static esp_codec_dev_handle_t record_dev_handle;
static volatile uint32_t i2s_tx_underrun_count;

static bool _is_audio_init = false;
static bool s_capture_active = false;
static uint32_t s_capture_rate;
static uint32_t s_capture_bits;
static int _vloume_intensity = CODEC_DEFAULT_VOLUME;
/* Last output format opened on the codec, so dev_resume() restores the track's
 * sample rate instead of falling back to the default one. */
static uint32_t _out_rate = CODEC_DEFAULT_SAMPLE_RATE;
static uint32_t _out_bits = CODEC_DEFAULT_BIT_WIDTH;
static i2s_slot_mode_t _out_ch = CODEC_DEFAULT_CHANNEL;
/* Playback resampler, set while the requested rate differs from the rate the codec runs at.
 * Guarded by audio_out_mutex like play_dev_handle. */
#define BOARD_OUT_RESAMPLE_CHUNK_FRAMES     (512)
static esp_ae_rate_cvt_handle_t s_out_resampler;
static uint8_t *s_out_resample_buf;
static uint32_t s_out_resample_buf_frames;
static uint32_t s_out_frame_bytes;
static SemaphoreHandle_t audio_mutex;
static SemaphoreHandle_t audio_out_mutex;
static SemaphoreHandle_t audio_in_mutex;

static esp_err_t board_audio_lock(void);
static void output_resampler_release(void);
static void board_audio_unlock(void);
static esp_err_t board_audio_output_lock(void);
static void board_audio_output_unlock(void);

/**************************************************************************************************
 *
 * Extra Board Function
 *
 **************************************************************************************************/
esp_err_t board_audio_player_mute(AUDIO_PLAYER_MUTE_SETTING setting)
{
    // Volume saved when muting and restored when unmuting, so the codec always comes back
    // at the user volume even if its mute path touched the DAC volume register.

    ESP_RETURN_ON_ERROR(board_audio_output_lock(), TAG, "Lock player mute failed");
    esp_err_t ret = board_codec_mute_set(setting == AUDIO_PLAYER_MUTE ? true : false);

    // restore the voice volume upon unmuting
    if (ret == ESP_OK && setting == AUDIO_PLAYER_UNMUTE) {
        ret = esp_codec_dev_set_out_vol(play_dev_handle, _vloume_intensity);
    }
    board_audio_output_unlock();

    return ret;
}

/*
 * Lock order: audio_mutex (configuration) -> audio_out_mutex -> audio_in_mutex.
 * Blocking reads and writes take only their own direction lock, so a voice
 * capture loop cannot starve concurrent playback on the full-duplex bus.
 */
static esp_err_t board_audio_mutex_init(void)
{
    if (!audio_mutex) {
        audio_mutex = xSemaphoreCreateRecursiveMutex();
    }
    if (!audio_out_mutex) {
        audio_out_mutex = xSemaphoreCreateRecursiveMutex();
    }
    if (!audio_in_mutex) {
        audio_in_mutex = xSemaphoreCreateRecursiveMutex();
    }
    return audio_mutex && audio_out_mutex && audio_in_mutex ? ESP_OK : ESP_ERR_NO_MEM;
}

static esp_err_t board_audio_take(SemaphoreHandle_t mutex)
{
    return xSemaphoreTakeRecursive(mutex, portMAX_DELAY) == pdTRUE ? ESP_OK : ESP_ERR_TIMEOUT;
}

/* Reconfigures both directions. */
static esp_err_t board_audio_lock(void)
{
    ESP_RETURN_ON_ERROR(board_audio_mutex_init(), TAG, "Create audio mutex failed");
    ESP_RETURN_ON_ERROR(board_audio_take(audio_mutex), TAG, "Lock audio config failed");
    if (board_audio_take(audio_out_mutex) != ESP_OK) {
        xSemaphoreGiveRecursive(audio_mutex);
        return ESP_ERR_TIMEOUT;
    }
    if (board_audio_take(audio_in_mutex) != ESP_OK) {
        xSemaphoreGiveRecursive(audio_out_mutex);
        xSemaphoreGiveRecursive(audio_mutex);
        return ESP_ERR_TIMEOUT;
    }
    return ESP_OK;
}

static void board_audio_unlock(void)
{
    xSemaphoreGiveRecursive(audio_in_mutex);
    xSemaphoreGiveRecursive(audio_out_mutex);
    xSemaphoreGiveRecursive(audio_mutex);
}

/* Reconfigures the playback side only; capture keeps running. */
static esp_err_t board_audio_output_lock(void)
{
    ESP_RETURN_ON_ERROR(board_audio_mutex_init(), TAG, "Create audio mutex failed");
    ESP_RETURN_ON_ERROR(board_audio_take(audio_mutex), TAG, "Lock audio config failed");
    if (board_audio_take(audio_out_mutex) != ESP_OK) {
        xSemaphoreGiveRecursive(audio_mutex);
        return ESP_ERR_TIMEOUT;
    }
    return ESP_OK;
}

static void board_audio_output_unlock(void)
{
    xSemaphoreGiveRecursive(audio_out_mutex);
    xSemaphoreGiveRecursive(audio_mutex);
}

/* Data path locks: exclude reconfiguration of the same direction only. */
static esp_err_t board_audio_write_lock(void)
{
    ESP_RETURN_ON_ERROR(board_audio_mutex_init(), TAG, "Create audio mutex failed");
    return board_audio_take(audio_out_mutex);
}

static void board_audio_write_unlock(void)
{
    xSemaphoreGiveRecursive(audio_out_mutex);
}

static esp_err_t board_audio_read_lock(void)
{
    ESP_RETURN_ON_ERROR(board_audio_mutex_init(), TAG, "Create audio mutex failed");
    return board_audio_take(audio_in_mutex);
}

static void board_audio_read_unlock(void)
{
    xSemaphoreGiveRecursive(audio_in_mutex);
}

static void update_codec_result(esp_err_t *result, esp_err_t codec_result)
{
    if (*result == ESP_OK && codec_result != ESP_OK) {
        *result = codec_result;
    }
}

static esp_err_t board_audio_deinit(void)
{
    esp_err_t ret = ESP_OK;

    // Deleting the codec devices closes them; the board manager also releases I2S, I2C and the PA GPIO.
    play_dev_handle = NULL;
    record_dev_handle = NULL;
    output_resampler_release();
    update_codec_result(&ret, esp_board_manager_deinit_device_by_name(ESP_BOARD_DEVICE_NAME_AUDIO_ADC));
    update_codec_result(&ret, esp_board_manager_deinit_device_by_name(ESP_BOARD_DEVICE_NAME_AUDIO_DAC));
    _is_audio_init = false;
    s_capture_active = false;
    return ret;
}

static bool IRAM_ATTR i2s_tx_underrun_cb(i2s_chan_handle_t handle, i2s_event_data_t *event, void *user_ctx)
{
    i2s_tx_underrun_count++;
    return false;
}

uint32_t board_i2s_get_tx_underrun_count(void)
{
    return i2s_tx_underrun_count;
}

static esp_err_t board_i2s_tx_underrun_cb_register(void)
{
    i2s_chan_handle_t tx_chan = NULL;
    ESP_RETURN_ON_ERROR(esp_board_manager_get_periph_handle(ESP_BOARD_PERIPH_NAME_I2S_AUDIO_OUT, (void **)&tx_chan), TAG, "Get I2S TX handle failed");
    ESP_RETURN_ON_FALSE(tx_chan, ESP_ERR_INVALID_STATE, TAG, "I2S TX handle is NULL");

    // The board manager enables the channel when it creates it, and the I2S driver only accepts
    // event callbacks on a stopped channel. No codec stream is open yet, so a short stop is harmless.
    esp_err_t ret = i2s_channel_disable(tx_chan);
    ESP_RETURN_ON_FALSE(ret == ESP_OK || ret == ESP_ERR_INVALID_STATE, ret, TAG, "Stop I2S TX failed");
    const i2s_event_callbacks_t tx_callbacks = {
        .on_send_q_ovf = i2s_tx_underrun_cb,
    };
    ret = i2s_channel_register_event_callback(tx_chan, &tx_callbacks, NULL);
    esp_err_t enable_ret = i2s_channel_enable(tx_chan);
    ESP_RETURN_ON_ERROR(ret, TAG, "Register I2S TX callback failed");
    return enable_ret;
}

static esp_err_t board_audio_devices_init(void)
{
    dev_audio_codec_handles_t *dac = NULL;
    dev_audio_codec_handles_t *adc = NULL;
    esp_err_t ret = ESP_OK;

    ESP_GOTO_ON_ERROR(esp_board_manager_init_device_by_name(ESP_BOARD_DEVICE_NAME_AUDIO_DAC), fail, TAG, "Initialize audio_dac failed");
    ESP_GOTO_ON_ERROR(esp_board_manager_init_device_by_name(ESP_BOARD_DEVICE_NAME_AUDIO_ADC), fail, TAG, "Initialize audio_adc failed");
    ESP_GOTO_ON_ERROR(esp_board_manager_get_device_handle(ESP_BOARD_DEVICE_NAME_AUDIO_DAC, (void **)&dac), fail, TAG, "Get audio_dac handle failed");
    ESP_GOTO_ON_ERROR(esp_board_manager_get_device_handle(ESP_BOARD_DEVICE_NAME_AUDIO_ADC, (void **)&adc), fail, TAG, "Get audio_adc handle failed");
    ESP_GOTO_ON_FALSE(dac && dac->codec_dev && adc && adc->codec_dev, ESP_ERR_INVALID_STATE, fail, TAG, "Codec device handle is NULL");
    play_dev_handle = dac->codec_dev;
    record_dev_handle = adc->codec_dev;

    // The underrun counter is diagnostics only; playback works without it.
    if (board_i2s_tx_underrun_cb_register() != ESP_OK) {
        ESP_LOGW(TAG, "I2S TX underrun counter unavailable");
    }
    return ESP_OK;

fail:
    if (board_audio_deinit() != ESP_OK) {
        ESP_LOGE(TAG, "Clean up audio devices failed");
    }
    return ret;
}

esp_err_t board_i2s_read(void *audio_buffer, size_t len, size_t *bytes_read, uint32_t timeout_ms)
{
    (void)timeout_ms;
    if (bytes_read) {
        *bytes_read = 0;
    }
    ESP_RETURN_ON_FALSE(record_dev_handle && audio_buffer, ESP_ERR_INVALID_STATE, TAG, "Recorder is not initialized");

    ESP_RETURN_ON_ERROR(board_audio_read_lock(), TAG, "Lock audio input failed");
    esp_err_t ret = esp_codec_dev_read(record_dev_handle, audio_buffer, len);
    if (ret == ESP_OK && bytes_read) {
        *bytes_read = len;
    }
    board_audio_read_unlock();
    return ret;
}

esp_err_t board_i2s_write(void *audio_buffer, size_t len, size_t *bytes_written, uint32_t timeout_ms)
{
    (void)timeout_ms;
    if (bytes_written) {
        *bytes_written = 0;
    }
    ESP_RETURN_ON_FALSE(play_dev_handle && audio_buffer, ESP_ERR_INVALID_STATE, TAG, "Player is not initialized");

    ESP_RETURN_ON_ERROR(board_audio_write_lock(), TAG, "Lock audio output failed");
    esp_err_t ret = ESP_OK;
    if (!s_out_resampler) {
        ret = esp_codec_dev_write(play_dev_handle, audio_buffer, len);
        if (ret == ESP_OK && bytes_written) {
            *bytes_written = len;
        }
        board_audio_write_unlock();
        return ret;
    }

    // Convert in fixed chunks so the output buffer size stays bounded. The caller sees the
    // input byte count, as if the codec ran at the stream's own rate.
    const uint8_t *in = (const uint8_t *)audio_buffer;
    uint32_t frames_left = len / s_out_frame_bytes;
    size_t consumed = 0;
    while (frames_left > 0 && ret == ESP_OK) {
        uint32_t in_frames = frames_left > BOARD_OUT_RESAMPLE_CHUNK_FRAMES ? BOARD_OUT_RESAMPLE_CHUNK_FRAMES : frames_left;
        uint32_t out_frames = s_out_resample_buf_frames;
        if (esp_ae_rate_cvt_process(s_out_resampler, (esp_ae_sample_t)(in + consumed), in_frames,
                                    (esp_ae_sample_t)s_out_resample_buf, &out_frames) != ESP_AE_ERR_OK) {
            ret = ESP_FAIL;
            break;
        }
        if (out_frames > 0) {
            ret = esp_codec_dev_write(play_dev_handle, s_out_resample_buf, out_frames * s_out_frame_bytes);
        }
        if (ret == ESP_OK) {
            consumed += in_frames * s_out_frame_bytes;
            frames_left -= in_frames;
        }
    }
    if (bytes_written) {
        *bytes_written = consumed;
    }
    board_audio_write_unlock();
    return ret;
}

esp_err_t board_codec_output_stop(void)
{
    if (!play_dev_handle) {
        return ESP_OK;
    }
    ESP_RETURN_ON_ERROR(board_audio_output_lock(), TAG, "Lock playback codec failed");
    esp_err_t ret = esp_codec_dev_close(play_dev_handle);
    board_audio_output_unlock();
    return ret == ESP_CODEC_DEV_OK ? ESP_OK : ret;
}

/*
 * The ES8389 runs from BCLK (sys_cfg.no_mclk), and its driver looks up the clock
 * coefficients by BCLK = rate * bits * 4. Its table only has those entries for
 * 8/16/44.1/48 kHz at 16 or 32 bits, so every other format would fail on open.
 */
static bool codec_fs_supported(uint32_t rate, uint32_t bits_cfg)
{
    if (bits_cfg != 16 && bits_cfg != 32) {
        return false;
    }
    switch (rate) {
    case 8000:
    case 16000:
    case 44100:
    case 48000:
        return true;
    default:
        return false;
    }
}

/*
 * Rate the codec runs at for a requested playback rate. Rates outside the ES8389 table are
 * played at the rate of the same family (11.025 kHz or 4 kHz multiples) and resampled.
 * Returns 0 for a rate that cannot be played at all.
 */
static uint32_t codec_out_hw_rate(uint32_t rate)
{
    switch (rate) {
    case 8000:
    case 16000:
    case 44100:
    case 48000:
        return rate;
    case 11025:
    case 22050:
        return 44100;
    case 12000:
    case 24000:
    case 32000:
        return 48000;
    default:
        return 0;
    }
}

/* Caller holds the output lock. */
static void output_resampler_release(void)
{
    if (s_out_resampler) {
        esp_ae_rate_cvt_close(s_out_resampler);
        s_out_resampler = NULL;
    }
    if (s_out_resample_buf) {
        heap_caps_free(s_out_resample_buf);
        s_out_resample_buf = NULL;
    }
    s_out_resample_buf_frames = 0;
    s_out_frame_bytes = 0;
}

/* Caller holds the output lock. */
static esp_err_t output_resampler_setup(uint32_t src_rate, uint32_t dest_rate, uint32_t bits_cfg, i2s_slot_mode_t ch)
{
    output_resampler_release();
    if (src_rate == dest_rate) {
        return ESP_OK;
    }

    esp_ae_rate_cvt_cfg_t cfg = {
        .src_rate = src_rate,
        .dest_rate = dest_rate,
        .channel = (uint8_t)ch,
        .bits_per_sample = (uint8_t)bits_cfg,
        .complexity = 2,
        .perf_type = ESP_AE_RATE_CVT_PERF_TYPE_SPEED,
    };
    ESP_RETURN_ON_FALSE(esp_ae_rate_cvt_open(&cfg, &s_out_resampler) == ESP_AE_ERR_OK && s_out_resampler,
                        ESP_FAIL, TAG, "Open playback resampler failed");

    uint32_t max_out_frames = 0;
    if (esp_ae_rate_cvt_get_max_out_sample_num(s_out_resampler, BOARD_OUT_RESAMPLE_CHUNK_FRAMES, &max_out_frames) !=
            ESP_AE_ERR_OK || max_out_frames == 0) {
        output_resampler_release();
        ESP_LOGE(TAG, "Get playback resampler output size failed");
        return ESP_FAIL;
    }
    s_out_frame_bytes = (uint32_t)ch * (bits_cfg / 8);
    s_out_resample_buf = heap_caps_malloc(max_out_frames * s_out_frame_bytes, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
    if (!s_out_resample_buf) {
        output_resampler_release();
        ESP_LOGE(TAG, "Allocate playback resampler buffer failed");
        return ESP_ERR_NO_MEM;
    }
    s_out_resample_buf_frames = max_out_frames;
    ESP_LOGI(TAG, "Playback resampled %lu Hz -> %lu Hz", (unsigned long)src_rate, (unsigned long)dest_rate);
    return ESP_OK;
}

esp_err_t board_codec_set_fs(uint32_t rate, uint32_t bits_cfg, i2s_slot_mode_t ch)
{
    ESP_RETURN_ON_FALSE(play_dev_handle && record_dev_handle, ESP_ERR_INVALID_STATE, TAG, "Codec is not initialized");
    const uint32_t hw_rate = codec_out_hw_rate(rate);
    ESP_RETURN_ON_FALSE(hw_rate && codec_fs_supported(hw_rate, bits_cfg), ESP_ERR_NOT_SUPPORTED, TAG,
                        "ES8389 cannot play %lu Hz / %lu-bit", (unsigned long)rate, (unsigned long)bits_cfg);
    ESP_RETURN_ON_ERROR(board_audio_output_lock(), TAG, "Lock playback reconfiguration failed");
    // Both directions share the ES8389 and I2S clocks. Do not retune playback
    // to a different format while capture is active.
    if (s_capture_active && (hw_rate != s_capture_rate || bits_cfg != s_capture_bits || ch != I2S_SLOT_MODE_STEREO)) {
        board_audio_output_unlock();
        return ESP_ERR_INVALID_STATE;
    }
    esp_err_t ret = board_codec_output_stop();
    if (ret != ESP_OK) {
        board_audio_output_unlock();
        ESP_LOGE(TAG, "Close playback codec failed: %s", esp_err_to_name(ret));
        return ret;
    }

    esp_codec_dev_sample_info_t output_fs = {
        .sample_rate = hw_rate,
        .channel = ch,
        .bits_per_sample = bits_cfg,
    };

    ret = output_resampler_setup(rate, hw_rate, bits_cfg, ch);
    if (ret == ESP_OK) {
        ret = esp_codec_dev_open(play_dev_handle, &output_fs);
    }
    if (ret == ESP_OK) {
        ret = esp_codec_dev_set_out_mute(play_dev_handle, false);
    }
    if (ret == ESP_OK) {
        // Keep the requested rate, so dev_resume() sets up the resampler again
        _out_rate = rate;
        _out_bits = bits_cfg;
        _out_ch = ch;
    }
    if (ret != ESP_OK) {
        output_resampler_release();
        (void)esp_codec_dev_close(play_dev_handle);
    }
    board_audio_output_unlock();
    return ret;
}

esp_err_t board_audio_get_mic_layout(board_mic_layout_t *layout)
{
    ESP_RETURN_ON_FALSE(layout, ESP_ERR_INVALID_ARG, TAG, "Invalid layout pointer");
    dev_audio_codec_config_t *adc_cfg = NULL;
    ESP_RETURN_ON_ERROR(esp_board_manager_get_device_config(ESP_BOARD_DEVICE_NAME_AUDIO_ADC, (void **)&adc_cfg), TAG,
                        "Get audio_adc config failed");
    ESP_RETURN_ON_FALSE(adc_cfg && adc_cfg->codec_adc_cfg.label && adc_cfg->codec_adc_cfg.label[0] != '\0',
                        ESP_ERR_NOT_SUPPORTED, TAG, "Microphone layout label is missing");

    board_mic_layout_t parsed = {
        .echo_ref_channel_index = -1,
    };

    const char *p = adc_cfg->codec_adc_cfg.label;
    uint8_t slot_idx = 0;
    while (*p != '\0') {
        while (*p == ' ' || *p == '\t' || *p == ',') {
            p++;
        }
        if (*p == '\0') {
            break;
        }
        const char *start = p;
        while (*p != '\0' && *p != ',') {
            p++;
        }
        size_t len = (size_t)(p - start);
        while (len > 0 && (start[len - 1] == ' ' || start[len - 1] == '\t')) {
            len--;
        }
        if (len > 0 && slot_idx < 16) {
            if ((len == 2 && strncmp(start, "RE", 2) == 0) ||
                    (len == 3 && strncmp(start, "REF", 3) == 0) ||
                    (len == 3 && strncmp(start, "AEC", 3) == 0)) {
                parsed.echo_ref_channel_index = (int8_t)slot_idx;
                parsed.echo_ref_mask |= (uint16_t)(1U << slot_idx);
            } else if (parsed.mic_num < BOARD_MIC_MAX_NUM &&
                       !(len == 2 && strncmp(start, "NA", 2) == 0)) {
                const uint8_t idx = parsed.mic_num;
                const size_t copy_len = len < 2 ? len : 2;
                parsed.mic_channel_index[idx] = slot_idx;
                memcpy(parsed.mic_label[idx], start, copy_len);
                parsed.mic_label[idx][copy_len] = '\0';
                parsed.mic_mask |= (uint16_t)(1U << slot_idx);
                parsed.mic_num++;
            }
            slot_idx++;
        }
    }

    ESP_RETURN_ON_FALSE(parsed.mic_num > 0, ESP_ERR_NOT_SUPPORTED, TAG,
                        "No microphone channels in label '%s'", adc_cfg->codec_adc_cfg.label);
    *layout = parsed;
    return ESP_OK;
}

esp_err_t board_codec_set_voice_fs(uint32_t rate, uint32_t bits_cfg)
{
    const uint8_t record_channels = CODEC_VOICE_INPUT_CHANNELS;
    board_mic_layout_t mic_layout = {};
    ESP_RETURN_ON_ERROR(board_audio_get_mic_layout(&mic_layout), TAG, "Get microphone layout failed");

    ESP_RETURN_ON_FALSE(play_dev_handle && record_dev_handle, ESP_ERR_INVALID_STATE, TAG, "Codec is not initialized");
    ESP_RETURN_ON_FALSE(codec_fs_supported(rate, bits_cfg), ESP_ERR_NOT_SUPPORTED, TAG, "ES8389 cannot clock %lu Hz / %lu-bit", (unsigned long)rate, (unsigned long)bits_cfg);
    ESP_RETURN_ON_ERROR(board_audio_lock(), TAG, "Lock voice codec reconfiguration failed");
    esp_err_t ret = board_codec_dev_stop();
    if (ret != ESP_OK) {
        board_audio_unlock();
        ESP_LOGE(TAG, "Close codec devices failed: %s", esp_err_to_name(ret));
        return ret;
    }
    // Voice playback writes at the codec rate, no resampling
    output_resampler_release();

    esp_codec_dev_sample_info_t output_fs = {
        .sample_rate = rate,
        .channel = I2S_SLOT_MODE_STEREO,
        .bits_per_sample = bits_cfg,
    };
    esp_codec_dev_sample_info_t input_fs = {
        .sample_rate = rate,
        .channel = record_channels,
        .bits_per_sample = bits_cfg,
    };

    ret = esp_codec_dev_open(play_dev_handle, &output_fs);
    if (ret == ESP_OK) {
        ret = esp_codec_dev_set_out_mute(play_dev_handle, false);
    }
    if (ret != ESP_OK) {
        (void)board_codec_dev_stop();
        board_audio_unlock();
        return ret;
    }

    ret = esp_codec_dev_open(record_dev_handle, &input_fs);
    if (ret == ESP_OK) {
        ret = esp_codec_dev_set_in_gain(record_dev_handle, CODEC_DEFAULT_ADC_VOLUME);
    }
    if (ret != ESP_OK) {
        (void)board_codec_dev_stop();
    } else {
        s_capture_active = true;
        s_capture_rate = rate;
        s_capture_bits = bits_cfg;
        _out_rate = rate;
        _out_bits = bits_cfg;
        _out_ch = I2S_SLOT_MODE_STEREO;
    }
    board_audio_unlock();
    return ret;
}

esp_err_t board_codec_volume_set(int volume, int *volume_set)
{
    ESP_RETURN_ON_ERROR(board_audio_output_lock(), TAG, "Lock codec volume failed");
    if (!play_dev_handle) {
        board_audio_output_unlock();
        return ESP_ERR_INVALID_STATE;
    }
    esp_err_t ret = esp_codec_dev_set_out_vol(play_dev_handle, volume);
    if (ret == ESP_OK) {
        _vloume_intensity = volume;
        if (volume_set != NULL) {
            *volume_set = volume;
        }
    }
    board_audio_output_unlock();
    ESP_RETURN_ON_ERROR(ret, TAG, "Set Codec volume failed");

    ESP_LOGI(TAG, "Setting volume: %d", volume);

    return ESP_OK;
}

int board_codec_volume_get(void)
{
    return _vloume_intensity;
}

esp_err_t board_codec_mute_set(bool enable)
{
    ESP_RETURN_ON_ERROR(board_audio_output_lock(), TAG, "Lock codec mute failed");
    esp_err_t ret = play_dev_handle ? esp_codec_dev_set_out_mute(play_dev_handle, enable) : ESP_ERR_INVALID_STATE;
    board_audio_output_unlock();
    return ret;
}

esp_err_t board_codec_dev_stop(void)
{
    ESP_RETURN_ON_ERROR(board_audio_lock(), TAG, "Lock codec stop failed");
    esp_err_t ret = ESP_OK;
    if (record_dev_handle) {
        esp_err_t input_ret = esp_codec_dev_close(record_dev_handle);
        if (input_ret == ESP_OK) {
            s_capture_active = false;
        }
        update_codec_result(&ret, input_ret);
    }
    if (play_dev_handle) {
        update_codec_result(&ret, esp_codec_dev_close(play_dev_handle));
    }
    output_resampler_release();

    board_audio_unlock();
    return ret;
}

esp_err_t board_codec_dev_resume(void)
{
    /* Re-apply the format that was opened last. Reopening with the default
     * format made a resumed 44.1 kHz track play back at the wrong pitch. */
    return board_codec_set_fs(_out_rate, _out_bits, _out_ch);
}

esp_err_t board_codec_init(void)
{
    ESP_RETURN_ON_ERROR(board_audio_lock(), TAG, "Lock codec initialization failed");
    if (_is_audio_init) {
        board_audio_unlock();
        return ESP_OK;
    }

    esp_err_t ret = board_audio_devices_init();
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Initialize audio codec devices failed: %s", esp_err_to_name(ret));
        board_audio_unlock();
        return ret;
    }

    ret = board_codec_set_fs(CODEC_DEFAULT_SAMPLE_RATE, CODEC_DEFAULT_BIT_WIDTH, CODEC_DEFAULT_CHANNEL);
    if (ret != ESP_OK) {
        goto cleanup;
    }
    _is_audio_init = true;
    board_audio_unlock();
    return ESP_OK;

cleanup:
    if (board_audio_deinit() != ESP_OK) {
        ESP_LOGE(TAG, "Clean up codec initialization failed");
    }
    board_audio_unlock();
    return ret;
}
