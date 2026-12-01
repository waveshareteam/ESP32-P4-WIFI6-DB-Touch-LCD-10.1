#include <Arduino.h>
#include <cstring>
#include <esp_cache.h>
#include <esp_display_panel.hpp>

using namespace esp_panel::drivers;

#ifndef LCD_RST
#define LCD_RST 31
#endif
#ifndef LCD_BL
#define LCD_BL 30
#endif
#ifndef LCD_BL_ON_LEVEL
#define LCD_BL_ON_LEVEL HIGH
#endif
#ifndef TOUCH_RST
#define TOUCH_RST 23
#endif
#ifndef TOUCH_INT
#define TOUCH_INT 52
#endif
#ifndef BOOT_PIN
#define BOOT_PIN 35
#endif

static constexpr int touch_i2c_sda_pin = 7;
static constexpr int touch_i2c_scl_pin = 8;

static constexpr uint16_t lcd_width = 800;
static constexpr uint16_t lcd_height = 1280;
static constexpr int lcd_color_bits = ESP_PANEL_LCD_COLOR_BITS_RGB565;
static constexpr int lcd_dsi_phy_ldo_id = 3;
static constexpr int lcd_dsi_lane_num = 2;
static constexpr int lcd_dsi_lane_rate_mbps = 1500;
static constexpr int lcd_dpi_clk_mhz = 60;

static constexpr uint8_t max_touch_points = 5;
static constexpr int brush_radius = 3;
static constexpr int jump_threshold_sq = 120 * 120;

static constexpr uint16_t rgb565_black = 0x0000;
static constexpr uint16_t brush_colors[max_touch_points] = {
    0x07FF, // Cyan
    0xF800, // Red
    0x07E0, // Green
    0xFFE0, // Yellow
    0xF81F, // Magenta
};

static LCD *lcd = nullptr;
static Touch *touch = nullptr;
static uint16_t *frame_buffer = nullptr;

static bool last_active[max_touch_points] = {};
static TouchPoint last_points[max_touch_points] = {};

static void sync_rows(int y_min, int y_max)
{
    if (frame_buffer == nullptr) {
        return;
    }
    if (y_min < 0) {
        y_min = 0;
    }
    if (y_max >= lcd_height) {
        y_max = lcd_height - 1;
    }
    if (y_min > y_max) {
        return;
    }

    const size_t row_bytes = static_cast<size_t>(lcd_width) * sizeof(uint16_t);
    uint8_t *start_addr = reinterpret_cast<uint8_t *>(frame_buffer) + static_cast<size_t>(y_min) * row_bytes;
    const size_t sync_bytes = static_cast<size_t>(y_max - y_min + 1) * row_bytes;
    esp_cache_msync(start_addr, sync_bytes, ESP_CACHE_MSYNC_FLAG_DIR_C2M | ESP_CACHE_MSYNC_FLAG_UNALIGNED);
}

static void clear_screen(uint16_t color)
{
    if (frame_buffer == nullptr) {
        return;
    }

    const size_t total_pixels = static_cast<size_t>(lcd_width) * lcd_height;
    if (color == 0) {
        memset(frame_buffer, 0, total_pixels * sizeof(uint16_t));
    } else {
        for (size_t i = 0; i < total_pixels; ++i) {
            frame_buffer[i] = color;
        }
    }
    sync_rows(0, lcd_height - 1);
}

static void draw_filled_circle(int cx, int cy, int radius, uint16_t color)
{
    const int r_sq = radius * radius;
    const int y_start = max(0, cy - radius);
    const int y_end = min(static_cast<int>(lcd_height) - 1, cy + radius);
    const int x_start = max(0, cx - radius);
    const int x_end = min(static_cast<int>(lcd_width) - 1, cx + radius);

    for (int y = y_start; y <= y_end; ++y) {
        const int dy = y - cy;
        uint16_t *row = frame_buffer + static_cast<size_t>(y) * lcd_width;
        for (int x = x_start; x <= x_end; ++x) {
            const int dx = x - cx;
            if ((dx * dx + dy * dy) <= r_sq) {
                row[x] = color;
            }
        }
    }
}

static void draw_thick_line(int x0, int y0, int x1, int y1, int radius, uint16_t color)
{
    const int min_y = min(y0, y1) - radius;
    const int max_y = max(y0, y1) + radius;

    int dx = abs(x1 - x0);
    int sx = (x0 < x1) ? 1 : -1;
    int dy = -abs(y1 - y0);
    int sy = (y0 < y1) ? 1 : -1;
    int err = dx + dy;

    while (true) {
        draw_filled_circle(x0, y0, radius, color);
        if (x0 == x1 && y0 == y1) {
            break;
        }
        const int e2 = 2 * err;
        if (e2 >= dy) {
            err += dy;
            x0 += sx;
        }
        if (e2 <= dx) {
            err += dx;
            y0 += sy;
        }
    }

    sync_rows(min_y, max_y);
}

static bool init_display()
{
    BacklightPWM_LEDC *backlight = new BacklightPWM_LEDC(LCD_BL, LCD_BL_ON_LEVEL);
    if (!backlight->begin() || !backlight->on()) {
        Serial.println("Backlight initialization failed");
        return false;
    }

    BusDSI::Config bus_config = {
        .host = BusDSI::HostFullConfig{
            .bus_id = 0,
            .num_data_lanes = lcd_dsi_lane_num,
            .phy_clk_src = MIPI_DSI_PHY_PLLREF_CLK_SRC_DEFAULT,
            .lane_bit_rate_mbps = lcd_dsi_lane_rate_mbps,
        },
        .refresh_panel = BusDSI::RefreshPanelPartialConfig{
            .dpi_clock_freq_mhz = lcd_dpi_clk_mhz,
            .bits_per_pixel = lcd_color_bits,
            .h_size = lcd_width,
            .v_size = lcd_height,
            .hsync_pulse_width = 20,
            .hsync_back_porch = 20,
            .hsync_front_porch = 40,
            .vsync_pulse_width = 4,
            .vsync_back_porch = 10,
            .vsync_front_porch = 30,
        },
        .phy_ldo = BusDSI::PHY_LDO_PartialConfig{
            .chan_id = lcd_dsi_phy_ldo_id,
        },
    };
    LCD::Config lcd_config = {
        .device = LCD::DevicePartialConfig{
            .reset_gpio_num = LCD_RST,
            .bits_per_pixel = lcd_color_bits,
        },
        .vendor = LCD::VendorPartialConfig{
            .hor_res = lcd_width,
            .ver_res = lcd_height,
        },
    };

    lcd = new LCD_JD9365(bus_config, lcd_config);
    if (!lcd->begin()) {
        Serial.println("LCD initialization failed");
        return false;
    }
    if (lcd->getBasicAttributes().basic_bus_spec.isFunctionValid(LCD::BasicBusSpecification::FUNC_DISPLAY_ON_OFF)) {
        lcd->setDisplayOnOff(true);
    }

    frame_buffer = static_cast<uint16_t *>(lcd->getFrameBufferByIndex(0));
    if (frame_buffer == nullptr) {
        Serial.println("Failed to get LCD frame buffer");
        return false;
    }

    clear_screen(rgb565_black);
    return true;
}

static bool init_touch()
{
    BusI2C::ControlPanelFullConfig touch_io_config = ESP_PANEL_TOUCH_I2C_CONTROL_PANEL_CONFIG(GT911);
    BusI2C *touch_bus = new BusI2C(touch_i2c_scl_pin, touch_i2c_sda_pin, touch_io_config);
    touch = new TouchGT911(touch_bus, lcd_width, lcd_height, TOUCH_RST, TOUCH_INT);
    if (!touch->init() || !touch->begin()) {
        Serial.println("GT911 touch initialization failed");
        return false;
    }
    return true;
}

void setup()
{
    Serial.begin(115200);
    delay(500);

    Serial.println("ESP32_Display_Panel touch draw example");
    pinMode(BOOT_PIN, INPUT_PULLUP);

    if (!init_display()) {
        return;
    }
    if (!init_touch()) {
        return;
    }

    Serial.println("Ready: draw on the screen with your finger, press BOOT (Key2) to clear");
}

void loop()
{
    if (lcd == nullptr || touch == nullptr || frame_buffer == nullptr) {
        delay(1000);
        return;
    }

    if (digitalRead(BOOT_PIN) == LOW) {
        clear_screen(rgb565_black);
        memset(last_active, 0, sizeof(last_active));
        Serial.println("Canvas cleared");
        delay(250);
    }

    TouchPoint points[max_touch_points];
    const int count = touch->readPoints(points, max_touch_points, 0);
    if (count < 0) {
        delay(10);
        return;
    }

    for (int i = 0; i < count && i < max_touch_points; ++i) {
        const int x = constrain(points[i].x, 0, static_cast<int>(lcd_width) - 1);
        const int y = constrain(points[i].y, 0, static_cast<int>(lcd_height) - 1);
        const uint16_t color = brush_colors[i];

        if (last_active[i]) {
            const int dx = x - last_points[i].x;
            const int dy = y - last_points[i].y;
            if ((dx * dx + dy * dy) <= jump_threshold_sq) {
                draw_thick_line(last_points[i].x, last_points[i].y, x, y, brush_radius, color);
            } else {
                draw_filled_circle(x, y, brush_radius, color);
                sync_rows(y - brush_radius, y + brush_radius);
            }
        } else {
            draw_filled_circle(x, y, brush_radius, color);
            sync_rows(y - brush_radius, y + brush_radius);
        }

        last_points[i].x = x;
        last_points[i].y = y;
        last_active[i] = true;
    }

    for (int i = count; i < max_touch_points; ++i) {
        last_active[i] = false;
    }

    delay(10);
}
