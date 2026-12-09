#include "actions.h"
#include "vars.h"

extern "C" {

void action_home_start_button_pressed(lv_event_t * e) {set_var_home_start_button(1);}
void action_home_start_button_released(lv_event_t * e) {set_var_home_start_button(0);}
void action_home_stop_button_pressed(lv_event_t * e) {set_var_home_stop_button(1);}
void action_home_stop_button_released(lv_event_t * e) {set_var_home_stop_button(0);}
void action_home_button_pressed(lv_event_t * e) {set_var_active_page(0);}
void action_pyrolysis_button_pressed(lv_event_t * e) {set_var_active_page(1);}
void action_separator_button_pressed(lv_event_t * e) {set_var_active_page(2);}
void action_distillation_button_pressed(lv_event_t * e) {set_var_active_page(3);}

} // extern "C"