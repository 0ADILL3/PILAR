#ifndef EEZ_LVGL_UI_SCREENS_H
#define EEZ_LVGL_UI_SCREENS_H

#include <lvgl.h>

#ifdef __cplusplus
extern "C" {
#endif

// Screens

enum ScreensEnum {
    _SCREEN_ID_FIRST = 1,
    SCREEN_ID_MAIN = 1,
    _SCREEN_ID_LAST = 1
};

typedef struct _objects_t {
    lv_obj_t *main;
    lv_obj_t *tabs;
    lv_obj_t *home_tab;
    lv_obj_t *home_start_button;
    lv_obj_t *obj0;
    lv_obj_t *home_stop_button;
    lv_obj_t *obj1;
    lv_obj_t *obj2;
    lv_obj_t *home_pyrolysis_temp_label;
    lv_obj_t *home_separator_liquid_level_label;
    lv_obj_t *home_distillation_temp_label;
    lv_obj_t *home_separator_gas_sensor_2_label;
    lv_obj_t *pyrolysis_tab;
    lv_obj_t *obj3;
    lv_obj_t *pyrolysis_temp_bar;
    lv_obj_t *pyrolysis_temp_label;
    lv_obj_t *obj4;
    lv_obj_t *pyrolysis_flame_sensor_1_label;
    lv_obj_t *pyrolysis_water_pump_1_label;
    lv_obj_t *pyrolysis_gas_valve_1_label;
    lv_obj_t *pyrolysis_gas_valve_1_bar;
    lv_obj_t *separator_tab;
    lv_obj_t *obj5;
    lv_obj_t *separator_liquid_level_label;
    lv_obj_t *separator_liquid_level_bar;
    lv_obj_t *obj6;
    lv_obj_t *separator_flame_sensor_2_label;
    lv_obj_t *separator_gas_sensor_1_label;
    lv_obj_t *separator_gas_sensor_2_label;
    lv_obj_t *separator_viscosity_sensor_label;
    lv_obj_t *separator_oil_valve_1_label;
    lv_obj_t *separator_oil_valve_2_label;
    lv_obj_t *separator_oil_pump_label;
    lv_obj_t *distillation_tab;
    lv_obj_t *obj7;
    lv_obj_t *distillation_temp_bar;
    lv_obj_t *distillation_temp_label;
    lv_obj_t *obj8;
    lv_obj_t *distillation_flame_sensor_3_label;
    lv_obj_t *distillation_water_pump_2_label;
    lv_obj_t *distillation_gas_valve_2_label;
    lv_obj_t *distillation_gas_valve_2_bar;
    lv_obj_t *distillation_active_output_label;
    lv_obj_t *header;
    lv_obj_t *title;
    lv_obj_t *status;
    lv_obj_t *footer;
    lv_obj_t *home_button;
    lv_obj_t *obj9;
    lv_obj_t *pyrolysis_button;
    lv_obj_t *obj10;
    lv_obj_t *separator_button;
    lv_obj_t *obj11;
    lv_obj_t *distillation_button;
    lv_obj_t *obj12;
} objects_t;

extern objects_t objects;

void create_screen_main();
void tick_screen_main();

void tick_screen_by_id(enum ScreensEnum screenId);
void tick_screen(int screen_index);

void create_screens();

#ifdef __cplusplus
}
#endif

#endif /*EEZ_LVGL_UI_SCREENS_H*/