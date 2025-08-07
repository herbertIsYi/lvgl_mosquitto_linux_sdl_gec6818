#include "lvgl/lvgl.h"
#include "lvgl/demos/lv_demos.h"
#include "layer.h"
#include "cJSON.h"
#include "mqtt_client.h"
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <time.h>

// 全局样式和图片声明
lv_style_t style_chs;
int style_chs_inited = 0;

//各个设备开关
int light_state = 0;        // 灯
int fan_state = 0;          // 风扇
int air_state = 0;          // 空调
int waterheater_state = 0;       // 热水器

//设备的全局变量
lv_obj_t *label_light;
lv_obj_t *label_fan;
lv_obj_t *label_air;
lv_obj_t *label_waterheater;
lv_obj_t *slider_waterheater;

//点击事件声明
static void btn_aircondition_cb(lv_event_t *e);
static void btn_waterheater_cb(lv_event_t *e);
static void btn_fengshan_cb(lv_event_t *e);
static void btn_seeklight_cb(lv_event_t *e);
static void slider_waterheater_event_cb(lv_event_t * e);

// 核心: 全局中文字体样式，仅初始化一次
static void ensure_chs_style() {
    if (!style_chs_inited)
    {
        lv_font_t *font = lv_freetype_font_create("/home/gec/lv_port_linux_sdl_gec6818/simkai.ttf",
        LV_FREETYPE_FONT_RENDER_MODE_BITMAP, 25, LV_FREETYPE_FONT_STYLE_NORMAL);
        lv_style_init(&style_chs);
        lv_style_set_text_font(&style_chs, font);
        lv_style_set_text_color(&style_chs, lv_color_white());
        style_chs_inited = 1;
    }
}

//各项点击事件
static void btn_aircondition_cb(lv_event_t *e) {
    air_state = !air_state;
    refresh_labels();
}
static void btn_waterheater_cb(lv_event_t *e) {
    waterheater_state = !waterheater_state;
    refresh_labels();
}
static void btn_fengshan_cb(lv_event_t *e) {
    fan_state = !fan_state;
    refresh_labels();
}
static void btn_seeklight_cb(lv_event_t *e) {
    light_state = !light_state;       // 进行切换状态
    refresh_labels();                 // 刷新界面
}
static void slider_waterheater_event_cb(lv_event_t * e)
{
    int temp = lv_slider_get_value(lv_event_get_target(e));
    
    // 显示当前温度到滑块上
    static char buf[16];
    snprintf(buf, sizeof(buf), "%d℃", temp);
    lv_obj_t *label = lv_obj_get_child(lv_event_get_target(e), 0);
    lv_label_set_text(label, buf);

    // 通过MQTT发送新温度
    publish_waterheater_temp(temp); // 实现见下文
}

//切换状态
void refresh_labels() {
    lv_label_set_text(label_light, light_state ? "灯/开" : "灯/关");
    lv_label_set_text(label_fan, fan_state ? "风扇/开" : "风扇/关");
    lv_label_set_text(label_air, air_state ? "空调/开" : "空调/关");
    lv_label_set_text(label_waterheater, waterheater_state ? "热水器/开" : "热水器/关");
}

//主界面
void main_page()
{
    //初始化界面
    lv_obj_t *new_scr = lv_obj_create(NULL);
    lv_scr_load(new_scr);
    ensure_chs_style();

    int btn_w = 120, btn_h = 40, margin = 40;
    int base_x = 80, base_y = 20; // 距离左侧和底部距离

    // 灯按钮
    lv_obj_t *btn_light = lv_btn_create(new_scr);
    lv_obj_set_size(btn_light, btn_w, btn_h);
    lv_obj_set_pos(btn_light, base_x, base_y);
    label_light = lv_label_create(btn_light);
    lv_obj_add_style(label_light, &style_chs, 0);
    lv_label_set_text(label_light, "灯/关");
    lv_obj_center(label_light);
    //灯事件
    lv_obj_add_event_cb(btn_light, btn_seeklight_cb, LV_EVENT_CLICKED, NULL);

    // 风扇按钮
    lv_obj_t *btn_fan = lv_btn_create(new_scr);
    lv_obj_set_size(btn_fan, btn_w, btn_h);
    lv_obj_set_pos(btn_fan, base_x + (btn_w + margin) * 1, base_y);
    label_fan = lv_label_create(btn_fan);
    lv_obj_add_style(label_fan, &style_chs, 0);
    lv_label_set_text(label_fan, "风扇/关");
    lv_obj_center(label_fan);
    //风扇事件
    lv_obj_add_event_cb(btn_fan, btn_fengshan_cb, LV_EVENT_CLICKED, NULL);

    // 空调按钮
    lv_obj_t *btn_air = lv_btn_create(new_scr);
    lv_obj_set_size(btn_air, btn_w, btn_h);
    lv_obj_set_pos(btn_air, base_x + (btn_w + margin) * 2, base_y);
    label_air = lv_label_create(btn_air);
    lv_obj_add_style(label_air, &style_chs, 0);
    lv_label_set_text(label_air, "空调/关");
    lv_obj_center(label_air);
    //空调事件
    lv_obj_add_event_cb(btn_air, btn_aircondition_cb, LV_EVENT_CLICKED, NULL);

    // 热水器按钮
    lv_obj_t *btn_waterheater = lv_btn_create(new_scr);
    lv_obj_set_size(btn_waterheater, btn_w, btn_h);
    lv_obj_set_pos(btn_waterheater, base_x + (btn_w + margin) * 3, base_y);
    label_waterheater = lv_label_create(btn_waterheater);
    lv_obj_add_style(label_waterheater, &style_chs, 0);
    lv_label_set_text(label_waterheater, "热水器/关");
    lv_obj_center(label_waterheater);
    //热水器事件
    lv_obj_add_event_cb(btn_waterheater, btn_waterheater_cb, LV_EVENT_CLICKED, NULL);

    //滑块对象
    // 滑块
    slider_waterheater = lv_slider_create(new_scr);
    lv_obj_set_width(slider_waterheater, 200);
    lv_obj_set_pos(slider_waterheater, base_x + (btn_w + margin) * 3, base_y + btn_h + 30); // 在热水器下方
    lv_slider_set_range(slider_waterheater, 30, 80);
    lv_slider_set_value(slider_waterheater, 45, LV_ANIM_OFF);

    // 温度标签（在滑块上）
    lv_obj_t *slider_label = lv_label_create(slider_waterheater);
    lv_obj_add_style(slider_label, &style_chs, 0);
    lv_label_set_text(slider_label, "45℃");
    lv_obj_align(slider_label, LV_ALIGN_CENTER, 0, 0);
    //温度事件
    lv_obj_add_event_cb(slider_waterheater, slider_waterheater_event_cb, LV_EVENT_VALUE_CHANGED, NULL);
}