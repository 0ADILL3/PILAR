#ifndef EEZ_LVGL_UI_VARS_H
#define EEZ_LVGL_UI_VARS_H

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

// enum declarations

// Flow global variables

enum FlowGlobalVariables {
    FLOW_GLOBAL_VARIABLE_ACTIVE_PAGE = 0,
    FLOW_GLOBAL_VARIABLE_HOME_START_BUTTON = 1,
    FLOW_GLOBAL_VARIABLE_HOME_STOP_BUTTON = 2,
    FLOW_GLOBAL_VARIABLE_PYROLYSIS_TEMP = 3,
    FLOW_GLOBAL_VARIABLE_PYROLYSIS_GAS_VALVE_1 = 4,
    FLOW_GLOBAL_VARIABLE_SEPARATOR_LIQUID_LEVEL = 5,
    FLOW_GLOBAL_VARIABLE_DISTILLATION_TEMP = 6,
    FLOW_GLOBAL_VARIABLE_DISTILLATION_GAS_VALVE_2 = 7
};

// Native global variables

extern int32_t get_var_active_page();
extern void set_var_active_page(int32_t value);
extern bool get_var_home_start_button();
extern void set_var_home_start_button(bool value);
extern bool get_var_home_stop_button();
extern void set_var_home_stop_button(bool value);
extern float get_var_pyrolysis_temp();
extern void set_var_pyrolysis_temp(float value);
extern float get_var_pyrolysis_gas_valve_1();
extern void set_var_pyrolysis_gas_valve_1(float value);
extern float get_var_separator_liquid_level();
extern void set_var_separator_liquid_level(float value);
extern float get_var_distillation_temp();
extern void set_var_distillation_temp(float value);
extern float get_var_distillation_gas_valve_2();
extern void set_var_distillation_gas_valve_2(float value);

#ifdef __cplusplus
}
#endif

#endif /*EEZ_LVGL_UI_VARS_H*/