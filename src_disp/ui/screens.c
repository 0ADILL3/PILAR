#include <string.h>

#include "screens.h"
#include "images.h"
#include "fonts.h"
#include "actions.h"
#include "vars.h"
#include "styles.h"
#include "ui.h"

#include <string.h>

objects_t objects;

//
// Event handlers
//

lv_obj_t *tick_value_change_obj;

static void event_handler_cb_main_tabs(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    if (event == LV_EVENT_VALUE_CHANGED) {
        lv_obj_t *ta = lv_event_get_target(e);
        if (tick_value_change_obj != ta) {
            int32_t value = lv_tabview_get_tab_act(ta);
            set_var_active_page(value);
        }
    }
}

static void event_handler_cb_main_pyrolysis_temp_bar(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    if (event == LV_EVENT_VALUE_CHANGED) {
        lv_obj_t *ta = lv_event_get_target(e);
        if (tick_value_change_obj != ta) {
            int32_t value = lv_arc_get_value(ta);
            set_var_pyrolysis_temp(value);
        }
    }
}

static void event_handler_cb_main_distillation_temp_bar(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    if (event == LV_EVENT_VALUE_CHANGED) {
        lv_obj_t *ta = lv_event_get_target(e);
        if (tick_value_change_obj != ta) {
            int32_t value = lv_arc_get_value(ta);
            set_var_distillation_temp(value);
        }
    }
}

//
// Screens
//

void create_screen_main() {
    lv_obj_t *obj = lv_obj_create(0);
    objects.main = obj;
    lv_obj_set_pos(obj, 0, 0);
    lv_obj_set_size(obj, 800, 480);
    lv_obj_add_flag(obj, LV_OBJ_FLAG_SCROLL_WITH_ARROW);
    {
        lv_obj_t *parent_obj = obj;
        {
            // Tabs
            lv_obj_t *obj = lv_tabview_create(parent_obj, LV_DIR_BOTTOM, 0);
            objects.tabs = obj;
            lv_obj_set_pos(obj, 2, 60);
            lv_obj_set_size(obj, 796, 360);
            lv_obj_add_event_cb(obj, event_handler_cb_main_tabs, LV_EVENT_ALL, 0);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xffffff), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // Home_Tab
                    lv_obj_t *obj = lv_tabview_add_tab(parent_obj, "Home Tab");
                    objects.home_tab = obj;
                    lv_obj_clear_flag(obj, LV_OBJ_FLAG_SCROLLABLE|LV_OBJ_FLAG_SCROLL_CHAIN_HOR);
                    add_style_tab_card(obj);
                    {
                        lv_obj_t *parent_obj = obj;
                        {
                            lv_obj_t *obj = lv_obj_create(parent_obj);
                            lv_obj_set_pos(obj, 13, -10);
                            lv_obj_set_size(obj, 720, 160);
                            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                            add_style_container_4_card(obj);
                            {
                                lv_obj_t *parent_obj = obj;
                                {
                                    // Home_Start_Button
                                    lv_obj_t *obj = lv_btn_create(parent_obj);
                                    objects.home_start_button = obj;
                                    lv_obj_set_pos(obj, 61, 15);
                                    lv_obj_set_size(obj, 240, 120);
                                    lv_obj_add_event_cb(obj, action_home_start_button_pressed, LV_EVENT_PRESSED, (void *)0);
                                    lv_obj_add_event_cb(obj, action_home_start_button_released, LV_EVENT_RELEASED, (void *)0);
                                    add_style_button_1_card(obj);
                                    lv_obj_set_style_bg_grad_color(obj, lv_color_hex(0x00ff00), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_radius(obj, 15, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_border_width(obj, 5, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_bg_color(obj, lv_color_hex(0xb9f6ca), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    {
                                        lv_obj_t *parent_obj = obj;
                                        {
                                            lv_obj_t *obj = lv_label_create(parent_obj);
                                            objects.obj0 = obj;
                                            lv_obj_set_pos(obj, 0, 0);
                                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                            lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                                            lv_obj_set_style_text_font(obj, &lv_font_montserrat_42, LV_PART_MAIN | LV_STATE_DEFAULT);
                                            lv_obj_set_style_text_color(obj, lv_color_hex(0x000000), LV_PART_MAIN | LV_STATE_DEFAULT);
                                            lv_label_set_text_static(obj, "START");
                                        }
                                    }
                                }
                                {
                                    // Home_Stop_Button
                                    lv_obj_t *obj = lv_btn_create(parent_obj);
                                    objects.home_stop_button = obj;
                                    lv_obj_set_pos(obj, 397, 15);
                                    lv_obj_set_size(obj, 240, 120);
                                    lv_obj_add_event_cb(obj, action_home_stop_button_pressed, LV_EVENT_PRESSED, (void *)0);
                                    lv_obj_add_event_cb(obj, action_home_stop_button_released, LV_EVENT_RELEASED, (void *)0);
                                    add_style_button_1_card(obj);
                                    lv_obj_set_style_bg_grad_color(obj, lv_color_hex(0xff0000), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_radius(obj, 15, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_border_width(obj, 5, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_bg_color(obj, lv_color_hex(0xffe0b2), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    {
                                        lv_obj_t *parent_obj = obj;
                                        {
                                            lv_obj_t *obj = lv_label_create(parent_obj);
                                            objects.obj1 = obj;
                                            lv_obj_set_pos(obj, 0, 0);
                                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                            lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                                            lv_obj_set_style_text_font(obj, &lv_font_montserrat_42, LV_PART_MAIN | LV_STATE_DEFAULT);
                                            lv_obj_set_style_text_color(obj, lv_color_hex(0x000000), LV_PART_MAIN | LV_STATE_DEFAULT);
                                            lv_label_set_text_static(obj, "STOP");
                                        }
                                    }
                                }
                            }
                        }
                        {
                            lv_obj_t *obj = lv_obj_create(parent_obj);
                            objects.obj2 = obj;
                            lv_obj_set_pos(obj, 13, 160);
                            lv_obj_set_size(obj, 720, 160);
                            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                            add_style_container_4_card(obj);
                            lv_obj_set_style_bg_grad_color(obj, lv_color_hex(0xb9f6ca), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_bg_color(obj, lv_color_hex(0xffffff), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_border_width(obj, 5, LV_PART_MAIN | LV_STATE_DEFAULT);
                            {
                                lv_obj_t *parent_obj = obj;
                                {
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    lv_obj_set_pos(obj, 20, 0);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_20, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text_static(obj, "Overview");
                                }
                                {
                                    // Home_Pyrolysis_Temp_Label
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.home_pyrolysis_temp_label = obj;
                                    lv_obj_set_pos(obj, 20, 30);
                                    lv_obj_set_size(obj, 320, 48);
                                    add_style_label_1_card(obj);
                                    lv_label_set_text_static(obj, "Pyrolysis Temp          : 350 C");
                                }
                                {
                                    // Home_Separator_Liquid_Level_Label
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.home_separator_liquid_level_label = obj;
                                    lv_obj_set_pos(obj, 366, 90);
                                    lv_obj_set_size(obj, 320, 48);
                                    add_style_label_1_card(obj);
                                    lv_label_set_text_static(obj, "Liquid Level                  : 70%");
                                }
                                {
                                    // Home_Distillation_Temp_Label
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.home_distillation_temp_label = obj;
                                    lv_obj_set_pos(obj, 20, 90);
                                    lv_obj_set_size(obj, 320, 48);
                                    add_style_label_1_card(obj);
                                    lv_label_set_text_static(obj, "Distillation Temp      : 150 C");
                                }
                                {
                                    // Home_Separator_Gas_Sensor_2_Label
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.home_separator_gas_sensor_2_label = obj;
                                    lv_obj_set_pos(obj, 366, 30);
                                    lv_obj_set_size(obj, 320, 48);
                                    add_style_label_1_card(obj);
                                    lv_label_set_text_static(obj, "Gas Leak   : 300 ppm (SAFE)");
                                }
                            }
                        }
                    }
                }
                {
                    // Pyrolysis_Tab
                    lv_obj_t *obj = lv_tabview_add_tab(parent_obj, "Pyrolysis Tab");
                    objects.pyrolysis_tab = obj;
                    lv_obj_clear_flag(obj, LV_OBJ_FLAG_SCROLLABLE|LV_OBJ_FLAG_SCROLL_CHAIN_HOR);
                    add_style_tab_card(obj);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0xffffff), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_grad_dir(obj, LV_GRAD_DIR_VER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_grad_color(obj, lv_color_hex(0xb9f6ca), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_border_color(obj, lv_color_hex(0x000000), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_border_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_border_width(obj, 5, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_border_side(obj, LV_BORDER_SIDE_BOTTOM|LV_BORDER_SIDE_LEFT|LV_BORDER_SIDE_RIGHT, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_shadow_width(obj, 50, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_shadow_ofs_x(obj, 5, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_shadow_ofs_y(obj, 5, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_shadow_color(obj, lv_color_hex(0x000000), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_shadow_opa(obj, 150, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_radius(obj, 25, LV_PART_MAIN | LV_STATE_DEFAULT);
                    {
                        lv_obj_t *parent_obj = obj;
                        {
                            lv_obj_t *obj = lv_obj_create(parent_obj);
                            objects.obj3 = obj;
                            lv_obj_set_pos(obj, 0, -5);
                            lv_obj_set_size(obj, 320, 320);
                            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                            add_style_container_4_card(obj);
                            lv_obj_set_style_bg_grad_color(obj, lv_color_hex(0xb9f6ca), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_bg_color(obj, lv_color_hex(0xffffff), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_border_width(obj, 5, LV_PART_MAIN | LV_STATE_DEFAULT);
                            {
                                lv_obj_t *parent_obj = obj;
                                {
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    lv_obj_set_pos(obj, 15, 15);
                                    lv_obj_set_size(obj, 280, 220);
                                    add_style_label_1_card(obj);
                                    lv_label_set_text_static(obj, "Pyrolysis Reactor");
                                    {
                                        lv_obj_t *parent_obj = obj;
                                        {
                                            // Pyrolysis_Temp_Bar
                                            lv_obj_t *obj = lv_arc_create(parent_obj);
                                            objects.pyrolysis_temp_bar = obj;
                                            lv_obj_set_pos(obj, 47, 33);
                                            lv_obj_set_size(obj, 180, 180);
                                            lv_arc_set_range(obj, 0, 600);
                                            lv_obj_add_event_cb(obj, event_handler_cb_main_pyrolysis_temp_bar, LV_EVENT_ALL, 0);
                                            {
                                                lv_obj_t *parent_obj = obj;
                                                {
                                                    // Pyrolysis_Temp_Label
                                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                                    objects.pyrolysis_temp_label = obj;
                                                    lv_obj_set_pos(obj, 44, 62);
                                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_32, LV_PART_MAIN | LV_STATE_DEFAULT);
                                                    lv_label_set_text_static(obj, "350 C");
                                                }
                                            }
                                        }
                                    }
                                }
                                {
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    lv_obj_set_pos(obj, 15, 250);
                                    lv_obj_set_size(obj, 280, 48);
                                    add_style_label_1_card(obj);
                                    lv_label_set_text_static(obj, "Target Temp  : 600 C");
                                }
                            }
                        }
                        {
                            lv_obj_t *obj = lv_obj_create(parent_obj);
                            objects.obj4 = obj;
                            lv_obj_set_pos(obj, 345, -5);
                            lv_obj_set_size(obj, 400, 320);
                            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                            add_style_container_4_card(obj);
                            lv_obj_set_style_bg_grad_color(obj, lv_color_hex(0xb9f6ca), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_bg_color(obj, lv_color_hex(0xffffff), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_border_width(obj, 5, LV_PART_MAIN | LV_STATE_DEFAULT);
                            {
                                lv_obj_t *parent_obj = obj;
                                {
                                    // Pyrolysis_Flame_Sensor_1_Label
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.pyrolysis_flame_sensor_1_label = obj;
                                    lv_obj_set_pos(obj, 15, 15);
                                    lv_obj_set_size(obj, 360, 48);
                                    add_style_label_1_card(obj);
                                    lv_label_set_text_static(obj, "Flame Sensor                 : ON");
                                }
                                {
                                    // Pyrolysis_Water_Pump_1_Label
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.pyrolysis_water_pump_1_label = obj;
                                    lv_obj_set_pos(obj, 15, 90);
                                    lv_obj_set_size(obj, 360, 48);
                                    add_style_label_1_card(obj);
                                    lv_label_set_text_static(obj, "Water Pump                   : ON");
                                }
                                {
                                    // Pyrolysis_Gas_Valve_1_Label
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.pyrolysis_gas_valve_1_label = obj;
                                    lv_obj_set_pos(obj, 15, 165);
                                    lv_obj_set_size(obj, 360, 120);
                                    add_style_label_1_card(obj);
                                    lv_obj_set_style_bg_grad_color(obj, lv_color_hex(0xff6d00), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text_static(obj, "Gas Valve                        : 60%");
                                    {
                                        lv_obj_t *parent_obj = obj;
                                        {
                                            // Pyrolysis_Gas_Valve_1_Bar
                                            lv_obj_t *obj = lv_bar_create(parent_obj);
                                            objects.pyrolysis_gas_valve_1_bar = obj;
                                            lv_obj_set_pos(obj, 17, 40);
                                            lv_obj_set_size(obj, 320, 48);
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
                {
                    // Separator_Tab
                    lv_obj_t *obj = lv_tabview_add_tab(parent_obj, "Separator Tab");
                    objects.separator_tab = obj;
                    lv_obj_clear_flag(obj, LV_OBJ_FLAG_SCROLLABLE|LV_OBJ_FLAG_SCROLL_CHAIN_HOR);
                    add_style_tab_card(obj);
                    {
                        lv_obj_t *parent_obj = obj;
                        {
                            lv_obj_t *obj = lv_obj_create(parent_obj);
                            objects.obj5 = obj;
                            lv_obj_set_pos(obj, 0, -5);
                            lv_obj_set_size(obj, 320, 320);
                            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                            add_style_container_4_card(obj);
                            lv_obj_set_style_bg_grad_color(obj, lv_color_hex(0xb9f6ca), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_bg_color(obj, lv_color_hex(0xffffff), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_border_width(obj, 5, LV_PART_MAIN | LV_STATE_DEFAULT);
                            {
                                lv_obj_t *parent_obj = obj;
                                {
                                    // Separator_Liquid_Level_Label
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.separator_liquid_level_label = obj;
                                    lv_obj_set_pos(obj, 15, 15);
                                    lv_obj_set_size(obj, 280, 280);
                                    add_style_label_1_card(obj);
                                    lv_label_set_text_static(obj, "Liquid Level 70%");
                                    {
                                        lv_obj_t *parent_obj = obj;
                                        {
                                            // Separator_Liquid_Level_Bar
                                            lv_obj_t *obj = lv_bar_create(parent_obj);
                                            objects.separator_liquid_level_bar = obj;
                                            lv_obj_set_pos(obj, 37, 27);
                                            lv_obj_set_size(obj, 200, 240);
                                        }
                                    }
                                }
                            }
                        }
                        {
                            lv_obj_t *obj = lv_obj_create(parent_obj);
                            objects.obj6 = obj;
                            lv_obj_set_pos(obj, 345, -5);
                            lv_obj_set_size(obj, 400, 320);
                            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                            add_style_container_4_card(obj);
                            lv_obj_set_style_bg_grad_color(obj, lv_color_hex(0xb9f6ca), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_bg_color(obj, lv_color_hex(0xffffff), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_border_width(obj, 5, LV_PART_MAIN | LV_STATE_DEFAULT);
                            {
                                lv_obj_t *parent_obj = obj;
                                {
                                    // Separator_Flame_Sensor_2_Label
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.separator_flame_sensor_2_label = obj;
                                    lv_obj_set_pos(obj, 210, 15);
                                    lv_obj_set_size(obj, 165, 48);
                                    add_style_label_1_card(obj);
                                    lv_label_set_text_static(obj, "Flame ON");
                                }
                                {
                                    // Separator_Gas_Sensor_1_Label
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.separator_gas_sensor_1_label = obj;
                                    lv_obj_set_pos(obj, 15, 15);
                                    lv_obj_set_size(obj, 180, 48);
                                    add_style_label_1_card(obj);
                                    lv_label_set_text_static(obj, "Gas Detected");
                                }
                                {
                                    // Separator_Gas_Sensor_2_Label
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.separator_gas_sensor_2_label = obj;
                                    lv_obj_set_pos(obj, 15, 75);
                                    lv_obj_set_size(obj, 360, 48);
                                    add_style_label_1_card(obj);
                                    lv_label_set_text_static(obj, "Gas Leak        : 300 ppm (SAFE)");
                                }
                                {
                                    // Separator_Viscosity_Sensor_Label
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.separator_viscosity_sensor_label = obj;
                                    lv_obj_set_pos(obj, 15, 135);
                                    lv_obj_set_size(obj, 360, 48);
                                    add_style_label_1_card(obj);
                                    lv_label_set_text_static(obj, "Viscosity Detect           : Oil");
                                }
                                {
                                    // Separator_Oil_Valve_1_Label
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.separator_oil_valve_1_label = obj;
                                    lv_obj_set_pos(obj, 15, 195);
                                    lv_obj_set_size(obj, 190, 48);
                                    add_style_label_1_card(obj);
                                    lv_label_set_text_static(obj, "Drain Valve ON");
                                }
                                {
                                    // Separator_Oil_Valve_2_Label
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.separator_oil_valve_2_label = obj;
                                    lv_obj_set_pos(obj, 215, 195);
                                    lv_obj_set_size(obj, 160, 48);
                                    add_style_label_1_card(obj);
                                    lv_label_set_text_static(obj, "Oil Valve ON");
                                }
                                {
                                    // Separator_Oil_Pump_Label
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.separator_oil_pump_label = obj;
                                    lv_obj_set_pos(obj, 15, 255);
                                    lv_obj_set_size(obj, 360, 48);
                                    add_style_label_1_card(obj);
                                    lv_label_set_text_static(obj, "Transfer Pump ON");
                                }
                            }
                        }
                    }
                }
                {
                    // Distillation_Tab
                    lv_obj_t *obj = lv_tabview_add_tab(parent_obj, "Distillation Tab");
                    objects.distillation_tab = obj;
                    lv_obj_clear_flag(obj, LV_OBJ_FLAG_SCROLLABLE|LV_OBJ_FLAG_SCROLL_CHAIN_HOR);
                    add_style_tab_card(obj);
                    {
                        lv_obj_t *parent_obj = obj;
                        {
                            lv_obj_t *obj = lv_obj_create(parent_obj);
                            objects.obj7 = obj;
                            lv_obj_set_pos(obj, 0, -5);
                            lv_obj_set_size(obj, 320, 320);
                            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                            add_style_container_4_card(obj);
                            lv_obj_set_style_bg_grad_color(obj, lv_color_hex(0xb9f6ca), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_bg_color(obj, lv_color_hex(0xffffff), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_border_width(obj, 5, LV_PART_MAIN | LV_STATE_DEFAULT);
                            {
                                lv_obj_t *parent_obj = obj;
                                {
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    lv_obj_set_pos(obj, 15, 15);
                                    lv_obj_set_size(obj, 280, 220);
                                    add_style_label_1_card(obj);
                                    lv_label_set_text_static(obj, "Distillation Reactor");
                                    {
                                        lv_obj_t *parent_obj = obj;
                                        {
                                            // Distillation_Temp_Bar
                                            lv_obj_t *obj = lv_arc_create(parent_obj);
                                            objects.distillation_temp_bar = obj;
                                            lv_obj_set_pos(obj, 47, 33);
                                            lv_obj_set_size(obj, 180, 180);
                                            lv_arc_set_range(obj, 0, 300);
                                            lv_obj_add_event_cb(obj, event_handler_cb_main_distillation_temp_bar, LV_EVENT_ALL, 0);
                                            {
                                                lv_obj_t *parent_obj = obj;
                                                {
                                                    // Distillation_Temp_Label
                                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                                    objects.distillation_temp_label = obj;
                                                    lv_obj_set_pos(obj, 47, 67);
                                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_32, LV_PART_MAIN | LV_STATE_DEFAULT);
                                                    lv_label_set_text_static(obj, "150 C");
                                                }
                                            }
                                        }
                                    }
                                }
                                {
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    lv_obj_set_pos(obj, 15, 250);
                                    lv_obj_set_size(obj, 280, 48);
                                    add_style_label_1_card(obj);
                                    lv_label_set_text_static(obj, "Target Temp : 170/300 C");
                                }
                            }
                        }
                        {
                            lv_obj_t *obj = lv_obj_create(parent_obj);
                            objects.obj8 = obj;
                            lv_obj_set_pos(obj, 345, -5);
                            lv_obj_set_size(obj, 400, 320);
                            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                            add_style_container_4_card(obj);
                            lv_obj_set_style_bg_grad_color(obj, lv_color_hex(0xb9f6ca), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_bg_color(obj, lv_color_hex(0xffffff), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_border_width(obj, 5, LV_PART_MAIN | LV_STATE_DEFAULT);
                            {
                                lv_obj_t *parent_obj = obj;
                                {
                                    // Distillation_Flame_Sensor_3_Label
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.distillation_flame_sensor_3_label = obj;
                                    lv_obj_set_pos(obj, 15, 15);
                                    lv_obj_set_size(obj, 360, 48);
                                    add_style_label_1_card(obj);
                                    lv_label_set_text_static(obj, "Flame Sensor                 : ON");
                                }
                                {
                                    // Distillation_Water_Pump_2_label
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.distillation_water_pump_2_label = obj;
                                    lv_obj_set_pos(obj, 15, 75);
                                    lv_obj_set_size(obj, 360, 48);
                                    add_style_label_1_card(obj);
                                    lv_label_set_text_static(obj, "Water Pump                   : ON");
                                }
                                {
                                    // Distillation_Gas_Valve_2_Label
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.distillation_gas_valve_2_label = obj;
                                    lv_obj_set_pos(obj, 15, 135);
                                    lv_obj_set_size(obj, 360, 100);
                                    add_style_label_1_card(obj);
                                    lv_obj_set_style_bg_grad_color(obj, lv_color_hex(0xff6d00), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text_static(obj, "Gas Valve                        : 60%");
                                    {
                                        lv_obj_t *parent_obj = obj;
                                        {
                                            // Distillation_Gas_Valve_2_Bar
                                            lv_obj_t *obj = lv_bar_create(parent_obj);
                                            objects.distillation_gas_valve_2_bar = obj;
                                            lv_obj_set_pos(obj, 17, 30);
                                            lv_obj_set_size(obj, 320, 48);
                                        }
                                    }
                                }
                                {
                                    // Distillation_Active_Output_Label
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.distillation_active_output_label = obj;
                                    lv_obj_set_pos(obj, 15, 250);
                                    lv_obj_set_size(obj, 360, 48);
                                    add_style_label_1_card(obj);
                                    lv_label_set_text_static(obj, "Active Output: Fraksi Ringan");
                                }
                            }
                        }
                    }
                }
            }
        }
        {
            // Header
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.header = obj;
            lv_obj_set_pos(obj, 3, 0);
            lv_obj_set_size(obj, 794, 60);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            add_style_container_2_card(obj);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0x00cfff), LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // Title
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.title = obj;
                    lv_obj_set_pos(obj, 20, 11);
                    lv_obj_set_size(obj, 80, 32);
                    add_style_label_1_card(obj);
                    lv_label_set_text_static(obj, "PILAR");
                }
                {
                    // Status
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.status = obj;
                    lv_obj_set_pos(obj, 117, 11);
                    lv_obj_set_size(obj, 650, 32);
                    lv_label_set_long_mode(obj, LV_LABEL_LONG_SCROLL_CIRCULAR);
                    lv_obj_set_scrollbar_mode(obj, LV_SCROLLBAR_MODE_OFF);
                    lv_obj_set_scroll_dir(obj, LV_DIR_NONE);
                    add_style_label_1_card(obj);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0xffe0b2), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_grad_dir(obj, LV_GRAD_DIR_VER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_grad_color(obj, lv_color_hex(0xff6d00), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_border_color(obj, lv_color_hex(0x000000), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_border_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_border_width(obj, 3, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_border_side(obj, LV_BORDER_SIDE_BOTTOM|LV_BORDER_SIDE_LEFT|LV_BORDER_SIDE_RIGHT, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_shadow_width(obj, 50, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_shadow_ofs_x(obj, 5, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_shadow_ofs_y(obj, 5, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_shadow_color(obj, lv_color_hex(0x000000), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_shadow_opa(obj, 150, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_radius(obj, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0x000000), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_20, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_letter_space(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_anim_speed(obj, 100, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_decor(obj, LV_TEXT_DECOR_NONE, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_line_space(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "RUN | PYRO:SPARK | FLARE:SPARK");
                }
            }
        }
        {
            // Footer
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.footer = obj;
            lv_obj_set_pos(obj, 3, 420);
            lv_obj_set_size(obj, 794, 60);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            add_style_container_1_card(obj);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // Home_Button
                    lv_obj_t *obj = lv_btn_create(parent_obj);
                    objects.home_button = obj;
                    lv_obj_set_pos(obj, 20, 2);
                    lv_obj_set_size(obj, 180, 48);
                    lv_obj_add_event_cb(obj, action_home_button_pressed, LV_EVENT_PRESSED, (void *)0);
                    add_style_button_1_card(obj);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0xffe0b2), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_grad_color(obj, lv_color_hex(0xff6d00), LV_PART_MAIN | LV_STATE_DEFAULT);
                    {
                        lv_obj_t *parent_obj = obj;
                        {
                            lv_obj_t *obj = lv_label_create(parent_obj);
                            objects.obj9 = obj;
                            lv_obj_set_pos(obj, 0, 0);
                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                            lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_text_color(obj, lv_color_hex(0x000000), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_text_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_text_font(obj, &lv_font_montserrat_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_label_set_text_static(obj, "HOME");
                        }
                    }
                }
                {
                    // Pyrolysis_Button
                    lv_obj_t *obj = lv_btn_create(parent_obj);
                    objects.pyrolysis_button = obj;
                    lv_obj_set_pos(obj, 210, 2);
                    lv_obj_set_size(obj, 180, 48);
                    lv_obj_add_event_cb(obj, action_pyrolysis_button_pressed, LV_EVENT_PRESSED, (void *)0);
                    add_style_button_1_card(obj);
                    {
                        lv_obj_t *parent_obj = obj;
                        {
                            lv_obj_t *obj = lv_label_create(parent_obj);
                            objects.obj10 = obj;
                            lv_obj_set_pos(obj, 0, 0);
                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                            lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_bg_color(obj, lv_color_hex(0xffe0b2), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_text_color(obj, lv_color_hex(0x000000), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_text_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_text_font(obj, &lv_font_montserrat_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_label_set_text_static(obj, "PYROLYSIS");
                        }
                    }
                }
                {
                    // Separator_Button
                    lv_obj_t *obj = lv_btn_create(parent_obj);
                    objects.separator_button = obj;
                    lv_obj_set_pos(obj, 400, 2);
                    lv_obj_set_size(obj, 180, 48);
                    lv_obj_add_event_cb(obj, action_separator_button_pressed, LV_EVENT_PRESSED, (void *)0);
                    add_style_button_1_card(obj);
                    {
                        lv_obj_t *parent_obj = obj;
                        {
                            lv_obj_t *obj = lv_label_create(parent_obj);
                            objects.obj11 = obj;
                            lv_obj_set_pos(obj, 0, 0);
                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                            lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_bg_color(obj, lv_color_hex(0xffe0b2), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_text_color(obj, lv_color_hex(0x000000), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_text_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_text_font(obj, &lv_font_montserrat_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_label_set_text_static(obj, "SEPARATOR");
                        }
                    }
                }
                {
                    // Distillation_Button
                    lv_obj_t *obj = lv_btn_create(parent_obj);
                    objects.distillation_button = obj;
                    lv_obj_set_pos(obj, 590, 2);
                    lv_obj_set_size(obj, 180, 48);
                    lv_obj_add_event_cb(obj, action_distillation_button_pressed, LV_EVENT_PRESSED, (void *)0);
                    add_style_button_1_card(obj);
                    {
                        lv_obj_t *parent_obj = obj;
                        {
                            lv_obj_t *obj = lv_label_create(parent_obj);
                            objects.obj12 = obj;
                            lv_obj_set_pos(obj, 0, 0);
                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                            lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_bg_color(obj, lv_color_hex(0xffe0b2), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_text_color(obj, lv_color_hex(0x000000), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_text_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_text_font(obj, &lv_font_montserrat_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_label_set_text_static(obj, "DISTILLATION");
                        }
                    }
                }
            }
        }
    }
    
    tick_screen_main();
}

void tick_screen_main() {
    {
        int32_t new_val = get_var_active_page();
        int32_t cur_val = lv_tabview_get_tab_act(objects.tabs);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.tabs;
            lv_tabview_set_act(objects.tabs, new_val, LV_ANIM_OFF);
            tick_value_change_obj = NULL;
        }
    }
    {
        int32_t new_val = get_var_pyrolysis_temp();
        int32_t cur_val = lv_arc_get_value(objects.pyrolysis_temp_bar);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.pyrolysis_temp_bar;
            lv_arc_set_value(objects.pyrolysis_temp_bar, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        int32_t new_val = get_var_pyrolysis_gas_valve_1();
        int32_t cur_val = lv_bar_get_value(objects.pyrolysis_gas_valve_1_bar);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.pyrolysis_gas_valve_1_bar;
            lv_bar_set_value(objects.pyrolysis_gas_valve_1_bar, new_val, LV_ANIM_OFF);
            tick_value_change_obj = NULL;
        }
    }
    {
        int32_t new_val = get_var_separator_liquid_level();
        int32_t cur_val = lv_bar_get_value(objects.separator_liquid_level_bar);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.separator_liquid_level_bar;
            lv_bar_set_value(objects.separator_liquid_level_bar, new_val, LV_ANIM_OFF);
            tick_value_change_obj = NULL;
        }
    }
    {
        int32_t new_val = get_var_distillation_temp();
        int32_t cur_val = lv_arc_get_value(objects.distillation_temp_bar);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.distillation_temp_bar;
            lv_arc_set_value(objects.distillation_temp_bar, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        int32_t new_val = get_var_distillation_gas_valve_2();
        int32_t cur_val = lv_bar_get_value(objects.distillation_gas_valve_2_bar);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.distillation_gas_valve_2_bar;
            lv_bar_set_value(objects.distillation_gas_valve_2_bar, new_val, LV_ANIM_OFF);
            tick_value_change_obj = NULL;
        }
    }
}

typedef void (*tick_screen_func_t)();
tick_screen_func_t tick_screen_funcs[] = {
    tick_screen_main,
};
void tick_screen(int screen_index) {
    if (screen_index >= 0 && screen_index < 1) {
        tick_screen_funcs[screen_index]();
    }
}
void tick_screen_by_id(enum ScreensEnum screenId) {
    tick_screen(screenId - 1);
}

//
// Fonts
//

ext_font_desc_t fonts[] = {
#if LV_FONT_MONTSERRAT_8
    { "MONTSERRAT_8", &lv_font_montserrat_8 },
#endif
#if LV_FONT_MONTSERRAT_10
    { "MONTSERRAT_10", &lv_font_montserrat_10 },
#endif
#if LV_FONT_MONTSERRAT_12
    { "MONTSERRAT_12", &lv_font_montserrat_12 },
#endif
#if LV_FONT_MONTSERRAT_14
    { "MONTSERRAT_14", &lv_font_montserrat_14 },
#endif
#if LV_FONT_MONTSERRAT_16
    { "MONTSERRAT_16", &lv_font_montserrat_16 },
#endif
#if LV_FONT_MONTSERRAT_18
    { "MONTSERRAT_18", &lv_font_montserrat_18 },
#endif
#if LV_FONT_MONTSERRAT_20
    { "MONTSERRAT_20", &lv_font_montserrat_20 },
#endif
#if LV_FONT_MONTSERRAT_22
    { "MONTSERRAT_22", &lv_font_montserrat_22 },
#endif
#if LV_FONT_MONTSERRAT_24
    { "MONTSERRAT_24", &lv_font_montserrat_24 },
#endif
#if LV_FONT_MONTSERRAT_26
    { "MONTSERRAT_26", &lv_font_montserrat_26 },
#endif
#if LV_FONT_MONTSERRAT_28
    { "MONTSERRAT_28", &lv_font_montserrat_28 },
#endif
#if LV_FONT_MONTSERRAT_30
    { "MONTSERRAT_30", &lv_font_montserrat_30 },
#endif
#if LV_FONT_MONTSERRAT_32
    { "MONTSERRAT_32", &lv_font_montserrat_32 },
#endif
#if LV_FONT_MONTSERRAT_34
    { "MONTSERRAT_34", &lv_font_montserrat_34 },
#endif
#if LV_FONT_MONTSERRAT_36
    { "MONTSERRAT_36", &lv_font_montserrat_36 },
#endif
#if LV_FONT_MONTSERRAT_38
    { "MONTSERRAT_38", &lv_font_montserrat_38 },
#endif
#if LV_FONT_MONTSERRAT_40
    { "MONTSERRAT_40", &lv_font_montserrat_40 },
#endif
#if LV_FONT_MONTSERRAT_42
    { "MONTSERRAT_42", &lv_font_montserrat_42 },
#endif
#if LV_FONT_MONTSERRAT_44
    { "MONTSERRAT_44", &lv_font_montserrat_44 },
#endif
#if LV_FONT_MONTSERRAT_46
    { "MONTSERRAT_46", &lv_font_montserrat_46 },
#endif
#if LV_FONT_MONTSERRAT_48
    { "MONTSERRAT_48", &lv_font_montserrat_48 },
#endif
};

//
// Color themes
//

uint32_t active_theme_index = 0;

//
//
//

void create_screens() {

// Set default LVGL theme
    lv_disp_t *dispp = lv_disp_get_default();
    lv_theme_t *theme = lv_theme_default_init(dispp, lv_palette_main(LV_PALETTE_BLUE), lv_palette_main(LV_PALETTE_RED), false, LV_FONT_DEFAULT);
    lv_disp_set_theme(dispp, theme);
    
    // Initialize screens
    // Create screens
    create_screen_main();
}