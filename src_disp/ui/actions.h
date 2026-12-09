#ifndef EEZ_LVGL_UI_EVENTS_H
#define EEZ_LVGL_UI_EVENTS_H

#include <lvgl.h>

#ifdef __cplusplus
extern "C" {
#endif

extern void action_home_start_button_pressed(lv_event_t * e);
extern void action_home_start_button_released(lv_event_t * e);
extern void action_home_stop_button_pressed(lv_event_t * e);
extern void action_home_stop_button_released(lv_event_t * e);
extern void action_home_button_pressed(lv_event_t * e);
extern void action_pyrolysis_button_pressed(lv_event_t * e);
extern void action_separator_button_pressed(lv_event_t * e);
extern void action_distillation_button_pressed(lv_event_t * e);

#ifdef __cplusplus
}
#endif

#endif /*EEZ_LVGL_UI_EVENTS_H*/