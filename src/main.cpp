#include <Arduino.h>
#include <ESP_Panel_Library.h>
#include <lvgl.h>
#include "lvgl_port_v8.h"
#include "ESP_Panel_Board_Supported.h"
#include "driver/gpio.h"
#include "assets/image_demo.h"
#include "assets/weather_icon_cloudy.h"

static volatile int32_t s_encoder_delta = 0;
static int s_hue = 0;
static lv_obj_t *s_label = nullptr;

static IRAM_ATTR void encoder_isr()
{
    const int a = gpio_get_level((gpio_num_t)GPIO_NUM_KNOB_PIN_A);
    const int b = gpio_get_level((gpio_num_t)GPIO_NUM_KNOB_PIN_B);
    s_encoder_delta += (a == b) ? 1 : -1;
}

void setup()
{
    Serial.begin(115200);
    Serial.println("Minimal scratch bring-up");

    // Initialize display hardware
    ESP_Panel *panel = new ESP_Panel();
    panel->init();
    panel->begin();

    // Bind panel to LVGL
    lvgl_port_init(panel->getLcd(), panel->getTouch());

    // Create simplest UI while holding LVGL mutex
    lvgl_port_lock(-1);
    s_label = lv_label_create(lv_scr_act());
    lv_label_set_text(s_label, "Hello MD50E");
    lv_obj_align(s_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_bg_color(lv_scr_act(), lv_color_hsv_to_rgb(s_hue, 100, 100), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(lv_scr_act(), LV_OPA_COVER, LV_PART_MAIN);

    lv_obj_t *img = lv_img_create(lv_scr_act());
    lv_img_set_src(img, &g_demo_image);
    lv_obj_align(img, LV_ALIGN_TOP_LEFT, 10, 10);

    lv_obj_t *weather_img = lv_img_create(lv_scr_act());
    lv_img_set_src(weather_img, &g_weather_icon_cloudy);
    lv_img_set_zoom(weather_img, 64); // quarter-size to fit the display
    lv_obj_align(weather_img, LV_ALIGN_CENTER, 0, 0);
    lvgl_port_unlock();

    pinMode(GPIO_NUM_KNOB_PIN_A, INPUT_PULLUP);
    pinMode(GPIO_NUM_KNOB_PIN_B, INPUT_PULLUP);
    attachInterrupt(digitalPinToInterrupt(GPIO_NUM_KNOB_PIN_A), encoder_isr, CHANGE);
}

void loop()
{
    int32_t delta = 0;
    noInterrupts();
    delta = s_encoder_delta;
    s_encoder_delta = 0;
    interrupts();

    if (delta != 0) {
        // Make the hue change a bit slower so small turns are visible
        s_hue = (s_hue + delta * 5) % 360;
        if (s_hue < 0) {
            s_hue += 360;
        }

        if (lvgl_port_lock(-1)) {
            lv_color_t color = lv_color_hsv_to_rgb(s_hue, 100, 100);
            lv_obj_set_style_bg_color(lv_scr_act(), color, LV_PART_MAIN);
            if (s_label != nullptr) {
                lv_label_set_text_fmt(s_label, "Hue: %03d", s_hue);
            }
            lvgl_port_unlock();
        }
    }

    delay(1);
}
