#include "vars.h"

static int32_t active_page = 0;
static bool home_start_button = false;
static bool home_stop_button = false;
static float pyrolysis_temp = 0.00f;
static float pyrolysis_gas_valve_1 = 0.00f;
static float separator_liquid_level = 0.00f;
static float distillation_temp = 0.00f;
static float distillation_gas_valve_2 = 0.00f;

extern "C" {

int32_t get_var_active_page() {return active_page;}
void set_var_active_page(int32_t value) {active_page = value;}

bool get_var_home_start_button() {return home_start_button;}
void set_var_home_start_button(bool value) {home_start_button = value;}

bool get_var_home_stop_button() {return home_stop_button;}
void set_var_home_stop_button(bool value) {home_stop_button = value;}

float get_var_pyrolysis_temp() {return pyrolysis_temp;}
void set_var_pyrolysis_temp(float value) {pyrolysis_temp = value;}

float get_var_pyrolysis_gas_valve_1() {return pyrolysis_gas_valve_1;}
void set_var_pyrolysis_gas_valve_1(float value) {pyrolysis_gas_valve_1 = value;}

float get_var_separator_liquid_level() {return separator_liquid_level;}
void set_var_separator_liquid_level(float value) {separator_liquid_level = value;}

float get_var_distillation_temp() {return distillation_temp;}
void set_var_distillation_temp(float value) {distillation_temp = value;}

float get_var_distillation_gas_valve_2() {return distillation_gas_valve_2;}
void set_var_distillation_gas_valve_2(float value) {distillation_gas_valve_2 = value;}

} // extern "C"