#include <Arduino.h>
#include <esp_display_panel.hpp>
#include <lvgl.h>
#include "src/demos/lv_demos.h"
#include "lvgl_v8_port.h"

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

static constexpr int touch_i2c_sda_pin = 7;
static constexpr int touch_i2c_scl_pin = 8;

static constexpr uint16_t lcd_width = 800;
static constexpr uint16_t lcd_height = 1280;
static constexpr int lcd_color_bits = ESP_PANEL_LCD_COLOR_BITS_RGB565;
static constexpr int lcd_dsi_phy_ldo_id = 3;
static constexpr int lcd_dsi_lane_num = 2;
static constexpr int lcd_dsi_lane_rate_mbps = 1500;
static constexpr int lcd_dpi_clk_mhz = 60;

static BacklightPWM_LEDC *backlight = nullptr;
static LCD *lcd = nullptr;
static Touch *touch = nullptr;

static bool init_panel()
{
    backlight = new BacklightPWM_LEDC(LCD_BL, LCD_BL_ON_LEVEL);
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

    Serial.println("Initializing display and touch");
    if (!init_panel()) {
        return;
    }

    Serial.println("Initializing LVGL");
    if (!lvgl_port_init(lcd, touch)) {
        Serial.println("LVGL port initialization failed");
        return;
    }

    Serial.println("Starting LVGL benchmark");
    lvgl_port_lock(-1);
    lv_demo_benchmark();
    lvgl_port_unlock();
}

void loop()
{
    delay(1000);
}
