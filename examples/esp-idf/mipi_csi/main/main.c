/*
 * SPDX-FileCopyrightText: 2024 Espressif Systems (Shanghai) CO LTD
 *
 * SPDX-License-Identifier: CC0-1.0
 */
#include <string.h>
#include <sys/ioctl.h>
#include <sys/param.h>

#include "esp_err.h"
#include "esp_log.h"
#include "esp_check.h"
#include "esp_cache.h"
#include "esp_heap_caps.h"
#include "esp_private/esp_cache_private.h"
#include "esp_timer.h"
#include "driver/ppa.h"
#include "app_video.h"

#include "esp_board_manager_includes.h"
#include "esp_lv_adapter.h"

#if !CONFIG_ESP_BOARD_DEV_DISPLAY_LCD_SUB_DSI_SUPPORT
#error "Board Manager DSI display support is required"
#endif

#define LCD_ROTATION ESP_LV_ADAPTER_ROTATE_90

// Sensor auto exposure target, 2~235, driver default 0x50, lower is darker.
// White balance is handled automatically by the IPA AWB in main/ov5647_custom.json.
#define CAMERA_AE_TARGET        0x54

#define CAMERA_BUF_NUM          3
#define FPS_REPORT_INTERVAL_US  (1000 * 1000)
static lv_display_t *s_display;
static uint32_t s_lcd_width;
static uint32_t s_lcd_height;


#define ALIGN_UP(num, align) (((num) + ((align) - 1)) & ~((align) - 1))

static void camera_video_frame_operation(
    uint8_t *camera_buf,
    uint8_t camera_buf_index,
    uint32_t camera_buf_hes,
    uint32_t camera_buf_ves,
    size_t camera_buf_len,
    void *user_data);

static const char *TAG = "app_main";

static ppa_client_handle_t ppa_srm_handle = NULL;
static size_t data_cache_line_size = 0;

static bool dummy_draw_enabled = true;
static bool dummy_mode_delay_flag = false;

static void camera_image_tune(int cam_fd)
{
    struct v4l2_ext_controls controls = {0};
    struct v4l2_ext_control control[1] = {0};

    controls.ctrl_class = V4L2_CID_CAMERA_CLASS;
    controls.count      = 1;
    controls.controls   = control;
    control[0].id       = V4L2_CID_EXPOSURE;
    control[0].value    = CAMERA_AE_TARGET;
    if (ioctl(cam_fd, VIDIOC_S_EXT_CTRLS, &controls) != 0) {
        ESP_LOGW(TAG, "failed to set AE target");
    }
}

void app_main(void)
{
    // The display device also brings up the MIPI LDO and the i2c_master bus the camera SCCB uses
    ESP_ERROR_CHECK(esp_board_manager_init_device_by_name(ESP_BOARD_DEVICE_NAME_DISPLAY_LCD));
    dev_display_lcd_handles_t *lcd = NULL;
    dev_display_lcd_config_t *lcd_config = NULL;
    ESP_ERROR_CHECK(esp_board_manager_get_device_handle(ESP_BOARD_DEVICE_NAME_DISPLAY_LCD, (void **)&lcd));
    ESP_ERROR_CHECK(esp_board_manager_get_device_config(ESP_BOARD_DEVICE_NAME_DISPLAY_LCD, (void **)&lcd_config));
    ESP_ERROR_CHECK(lcd && lcd->panel_handle && lcd_config ? ESP_OK : ESP_ERR_INVALID_STATE);
    s_lcd_width = lcd_config->lcd_width;
    s_lcd_height = lcd_config->lcd_height;

    // Backlight comes up at default_percent from board_devices.yaml
    ESP_ERROR_CHECK(esp_board_manager_init_device_by_name(ESP_BOARD_DEVICE_NAME_LCD_BRIGHTNESS));

    const esp_lv_adapter_config_t adapter_config = ESP_LV_ADAPTER_DEFAULT_CONFIG();
    ESP_ERROR_CHECK(esp_lv_adapter_init(&adapter_config));
    esp_lv_adapter_display_config_t display_config = ESP_LV_ADAPTER_DISPLAY_MIPI_DEFAULT_CONFIG(
                lcd->panel_handle, lcd->io_handle, s_lcd_width, s_lcd_height, LCD_ROTATION);
    s_display = esp_lv_adapter_register_display(&display_config);
    ESP_ERROR_CHECK(s_display ? ESP_OK : ESP_FAIL);
    ESP_ERROR_CHECK(esp_lv_adapter_start());
    ESP_ERROR_CHECK(esp_lv_adapter_set_dummy_draw(s_display, dummy_draw_enabled));

    ppa_client_config_t ppa_srm_config = {
        .oper_type = PPA_OPERATION_SRM,
    };
    ESP_ERROR_CHECK(ppa_register_client(&ppa_srm_config, &ppa_srm_handle));

    ESP_ERROR_CHECK(esp_cache_get_alignment(MALLOC_CAP_SPIRAM, &data_cache_line_size));

    // The camera device runs esp_video_init() on the shared i2c_master bus and MIPI LDO
    ESP_ERROR_CHECK(esp_board_manager_init_device_by_name(ESP_BOARD_DEVICE_NAME_CAMERA));
    dev_camera_handle_t *camera = NULL;
    ESP_ERROR_CHECK(esp_board_manager_get_device_handle(ESP_BOARD_DEVICE_NAME_CAMERA, (void **)&camera));
    ESP_ERROR_CHECK(camera && camera->dev_path ? ESP_OK : ESP_ERR_INVALID_STATE);

    int video_cam_fd0 = app_video_open(camera->dev_path, APP_VIDEO_FMT);
    if (video_cam_fd0 < 0)
    {
        ESP_LOGE(TAG, "video cam open failed");
        return;
    }
    camera_image_tune(video_cam_fd0);

    ESP_LOGI(TAG, "Using LVGL adapter managed frame buffers");
    // 3 buffers so the camera can keep capturing while one frame is copied and one waits for display
    void *camera_buf[CAMERA_BUF_NUM];
    for (int i = 0; i < CAMERA_BUF_NUM; i++)
    {
        camera_buf[i] = heap_caps_aligned_calloc(
            data_cache_line_size,
            1,
            app_video_get_buf_size(),
            MALLOC_CAP_SPIRAM);
        ESP_ERROR_CHECK(camera_buf[i] ? ESP_OK : ESP_ERR_NO_MEM);
    }
    ESP_ERROR_CHECK(app_video_set_bufs(video_cam_fd0, CAMERA_BUF_NUM, (void *)camera_buf));

    ESP_ERROR_CHECK(app_video_register_frame_operation_cb(camera_video_frame_operation));

    ESP_ERROR_CHECK(app_video_stream_task_start(video_cam_fd0, 0, NULL));

}

static void camera_video_frame_operation(
    uint8_t *camera_buf,
    uint8_t camera_buf_index,
    uint32_t camera_buf_hes,
    uint32_t camera_buf_ves,
    size_t camera_buf_len,
    void *user_data)
{
    if (!dummy_draw_enabled || dummy_mode_delay_flag)
    {
        return;
    }

    (void)camera_buf_index;
    (void)camera_buf_len;
    (void)user_data;

    const uint32_t display_width = s_lcd_width;
    const uint32_t display_height = s_lcd_height;

    if (display_height == 0)
    {
        ESP_LOGE(TAG, "Display height is zero!");
        return;
    }

    // Cover-fill the 800x1280 native panel using 1/16-step quantized PPA scaling.
    const uint32_t PPA_SCALE_STEPS = 16;
    const uint64_t need_w = (uint64_t)display_width * PPA_SCALE_STEPS;
    const uint64_t need_h = (uint64_t)display_height * PPA_SCALE_STEPS;
    uint32_t steps = MAX((uint32_t)((need_w + camera_buf_hes - 1) / camera_buf_hes),
                         (uint32_t)((need_h + camera_buf_ves - 1) / camera_buf_ves));
    if (steps == 0) {
        steps = 1;
    }

    uint32_t in_block_w = 0;
    uint32_t in_block_h = 0;
    for (uint32_t s = steps; s <= steps + 16; s++) {
        uint32_t kw = (uint32_t)((need_w + s - 1) / s);
        uint32_t kh = (uint32_t)((need_h + s - 1) / s);
        if (((uint64_t)kw * s / PPA_SCALE_STEPS) == display_width &&
            ((uint64_t)kh * s / PPA_SCALE_STEPS) == display_height &&
            kw <= camera_buf_hes && kh <= camera_buf_ves) {
            steps = s;
            in_block_w = kw;
            in_block_h = kh;
            break;
        }
    }
    if (in_block_w == 0) {
        in_block_w = MIN((uint32_t)(need_w / steps), camera_buf_hes);
        in_block_h = MIN((uint32_t)(need_h / steps), camera_buf_ves);
    }
    const float scale = (float)steps / (float)PPA_SCALE_STEPS;
    const uint32_t draw_w = (uint32_t)((uint64_t)in_block_w * steps / PPA_SCALE_STEPS);
    const uint32_t draw_h = (uint32_t)((uint64_t)in_block_h * steps / PPA_SCALE_STEPS);
    const size_t bytes_per_pixel = APP_VIDEO_FMT == APP_VIDEO_FMT_RGB565 ? 2 : 3;
    const size_t frame_buffer_size = ALIGN_UP(display_width * display_height * bytes_per_pixel,
                                              data_cache_line_size);

    void *lcd_frame_buffer = esp_lv_adapter_dummy_draw_get_free_buf(s_display);
    if (lcd_frame_buffer == NULL)
    {
        ESP_LOGE(TAG, "No free LCD frame buffer");
        return;
    }

    if (draw_w < display_width || draw_h < display_height)
    {
        memset(lcd_frame_buffer, 0, frame_buffer_size);
        esp_err_t cache_ret = esp_cache_msync(lcd_frame_buffer,
                                              frame_buffer_size,
                                              ESP_CACHE_MSYNC_FLAG_DIR_C2M);
        if (cache_ret != ESP_OK)
        {
            ESP_LOGE(TAG, "LCD frame buffer cache sync failed: %s", esp_err_to_name(cache_ret));
            return;
        }
    }

    ppa_srm_oper_config_t srm_config = {
        .in.buffer = camera_buf,
        .in.pic_w = camera_buf_hes,
        .in.pic_h = camera_buf_ves,
        .in.block_w = in_block_w,
        .in.block_h = in_block_h,
        .in.block_offset_x = (camera_buf_hes - in_block_w) / 2,
        .in.block_offset_y = (camera_buf_ves - in_block_h) / 2,
        .in.srm_cm = APP_VIDEO_FMT == APP_VIDEO_FMT_RGB565 ? PPA_SRM_COLOR_MODE_RGB565 : PPA_SRM_COLOR_MODE_RGB888,

        .out.buffer = lcd_frame_buffer,
        .out.buffer_size = frame_buffer_size,
        .out.pic_w = display_width,
        .out.pic_h = display_height,
        .out.block_offset_x = (display_width - draw_w) / 2,
        .out.block_offset_y = (display_height - draw_h) / 2,
        .out.srm_cm = APP_VIDEO_FMT == APP_VIDEO_FMT_RGB565 ? PPA_SRM_COLOR_MODE_RGB565 : PPA_SRM_COLOR_MODE_RGB888,

        .rotation_angle = PPA_SRM_ROTATION_ANGLE_0,
        .scale_x = scale,
        .scale_y = scale,
        .mirror_x = 0,
        .mirror_y = 0,
        .rgb_swap = 0,
        .byte_swap = 0,
        .mode = PPA_TRANS_MODE_BLOCKING,
    };

    int64_t t_ppa = esp_timer_get_time();
    esp_err_t ret = ppa_do_scale_rotate_mirror(ppa_srm_handle, &srm_config);
    if (ret != ESP_OK)
    {
        ESP_LOGE(TAG, "PPA SRM failed: %d", ret);
        return;
    }
    int64_t t_flush = esp_timer_get_time();

    if (dummy_draw_enabled && !dummy_mode_delay_flag)
    {
        ret = esp_lv_adapter_dummy_draw_flush_buf(s_display, lcd_frame_buffer);

        if (ret != ESP_OK)
        {
            ESP_LOGE(TAG, "Dummy draw flush failed: %s", esp_err_to_name(ret));
        }
    }
    int64_t t_end = esp_timer_get_time();

    // Report frame rate and where the time goes once per second
    static int64_t s_report_start = 0;
    static uint32_t s_frames = 0;
    static int64_t s_ppa_us = 0;
    static int64_t s_flush_us = 0;
    if (s_report_start == 0) {
        s_report_start = t_ppa;
    }
    s_frames++;
    s_ppa_us += t_flush - t_ppa;
    s_flush_us += t_end - t_flush;
    if (t_end - s_report_start >= FPS_REPORT_INTERVAL_US) {
        ESP_LOGI(TAG, "fps: %.1f, ppa: %.1f ms, flush: %.1f ms",
                 s_frames * 1000000.0f / (t_end - s_report_start),
                 s_ppa_us / 1000.0f / s_frames, s_flush_us / 1000.0f / s_frames);
        s_report_start = t_end;
        s_frames = 0;
        s_ppa_us = 0;
        s_flush_us = 0;
    }
}
