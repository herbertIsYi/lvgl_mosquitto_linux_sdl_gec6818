#ifndef LAYER_H
#define LAYER_H
#include "lvgl/lvgl.h"

// 全局样式和图片声明
extern lv_style_t style_chs;
extern int style_chs_inited;

// 各个设备开关
extern int light_state;        // 灯
extern int fan_state;          // 风扇
extern int air_state;          // 空调
extern int waterheater_state;  // 热水器

// 设备的全局变量
extern lv_obj_t *label_light;
extern lv_obj_t *label_fan;
extern lv_obj_t *label_air;
extern lv_obj_t *label_waterheater;
extern lv_obj_t *slider_waterheater;

//各个方法
static void ensure_chs_style();
void main_page();
void refresh_labels();

#endif