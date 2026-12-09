#include <Arduino.h>
#include "Display_Manager.h"
#include "Serial_Manager.h"
#include "Step_Runner.h"
#include "ui/ui.h"
#include "ui/vars.h"
#include "config.h"

Display_Manager display;
Serial_Manager serial(&Serial, ' ', main_arg_reserves, MAIN_ARG_COUNT);
Step_Runner send_cmd_task;

inline const char *on_off(bool value) {return value ? "ON" : "OFF";}
inline const char *gas_1_state(bool value) {return value ? "Detected" : "Clear";}
inline const char *gas_2_state(uint16_t value) {return (value > GAS_LEAK_MIN) ? "DANGER" : "SAFE";}
inline const char *viscosity_state(uint16_t value) {if (value > VISCOSITY_WATER_MIN && value <= VISCOSITY_WATER_MAX) {return "Water";} else if (value > VISCOSITY_OIL_MIN) {return "Oil";} else {return "None";}}
inline const char *output_state(uint8_t value) {if (value == LIGHT_FRACTION) {return "Light Fraction";} else if (value == MIDDLE_FRACTION) {return "Middle Fraction";} else {return "None";}}

void send_cmd()
{
  Serial.printf("%d %d\n", get_var_home_start_button(), get_var_home_stop_button());
}

void receive_value()
{
  const Parsed_Args &data = serial.get_args();
  if (!data.available || data.arg_count < MAIN_ARG_COUNT) return;

  float pyro_temp = data.args[ARG_PYROLYSIS_TEMP].toFloat();
  float pyro_gas_valve_1 = data.args[ARG_PYROLYSIS_GAS_VALVE_1].toFloat();
  float sep_liquid_level = data.args[ARG_SEPARATOR_LIQUID_LEVEL].toFloat();
  float dist_temp = data.args[ARG_DISTILLATION_TEMP].toFloat();
  float dist_gas_valve_2 = data.args[ARG_DISTILLATION_GAS_VALVE_2].toFloat();
  set_var_pyrolysis_temp(pyro_temp);
  set_var_pyrolysis_gas_valve_1(pyro_gas_valve_1);
  set_var_separator_liquid_level(sep_liquid_level);
  set_var_distillation_temp(dist_temp);
  set_var_distillation_gas_valve_2(dist_gas_valve_2);

  uint16_t sep_gas_sensor_2 = data.args[ARG_SEPARATOR_GAS_SENSOR_2].toInt();

  lv_label_set_text(objects.status, data.args[ARG_STATUS].c_str());

  lv_label_set_text_fmt(objects.home_pyrolysis_temp_label,         "Pyrolysis Temp      : %.2f C",             pyro_temp);
  lv_label_set_text_fmt(objects.home_separator_liquid_level_label, "Liquid Level           : %.2f %%",         sep_liquid_level);
  lv_label_set_text_fmt(objects.home_distillation_temp_label,      "Distillation Temp  : %.2f C",              dist_temp);
  lv_label_set_text_fmt(objects.home_separator_gas_sensor_2_label, "Gas Leak : %d ppm (%s)",                   sep_gas_sensor_2, gas_2_state(sep_gas_sensor_2));

  lv_label_set_text_fmt(objects.pyrolysis_temp_label,              "%.0f C",                                   pyro_temp);
  lv_label_set_text_fmt(objects.pyrolysis_flame_sensor_1_label,    "Flame Sensor                 : %s",        on_off(data.args[ARG_PYROLYSIS_FLAME_SENSOR_1].toInt()));
  lv_label_set_text_fmt(objects.pyrolysis_gas_valve_1_label,       "Gas Valve                      : %.2f %%", pyro_gas_valve_1);
  lv_label_set_text_fmt(objects.pyrolysis_water_pump_1_label,      "Water Pump                   : %s",        on_off(data.args[ARG_PYROLYSIS_WATER_PUMP_1].toInt()));

  lv_label_set_text_fmt(objects.separator_liquid_level_label,      "Liquid Level %.2f %%",                     sep_liquid_level);
  lv_label_set_text_fmt(objects.separator_flame_sensor_2_label,    "Flame %s",                                 on_off(data.args[ARG_SEPARATOR_FLAME_SENSOR_2].toInt()));
  lv_label_set_text_fmt(objects.separator_gas_sensor_1_label,      "Inner Gas %s",                             gas_1_state(data.args[ARG_SEPARATOR_GAS_SENSOR_1].toInt()));
  lv_label_set_text_fmt(objects.separator_gas_sensor_2_label,      "Gas Leak : %d ppm (%s)",                   sep_gas_sensor_2, gas_2_state(sep_gas_sensor_2));
  lv_label_set_text_fmt(objects.separator_viscosity_sensor_label,  "Viscosity Detect           : %s",          viscosity_state(data.args[ARG_SEPARATOR_VISCOSITY_SENSOR].toInt()));
  lv_label_set_text_fmt(objects.separator_oil_valve_1_label,       "Drain Valve %s",                           on_off(data.args[ARG_SEPARATOR_OIL_VALVE_1].toInt()));
  lv_label_set_text_fmt(objects.separator_oil_valve_2_label,       "Oil Valve %s",                             on_off(data.args[ARG_SEPARATOR_OIL_VALVE_2].toInt()));
  lv_label_set_text_fmt(objects.separator_oil_pump_label,          "Transfer Pump %s",                         on_off(data.args[ARG_SEPARATOR_OIL_PUMP].toInt()));

  lv_label_set_text_fmt(objects.distillation_temp_label,           "%.0f C",                                   dist_temp);
  lv_label_set_text_fmt(objects.distillation_flame_sensor_3_label, "Flame Sensor                 : %s",        on_off(data.args[ARG_DISTILLATION_FLAME_SENSOR_3].toInt()));
  lv_label_set_text_fmt(objects.distillation_gas_valve_2_label,    "Gas Valve                      : %.2f %%", dist_gas_valve_2);
  lv_label_set_text_fmt(objects.distillation_water_pump_2_label,   "Water Pump                   : %s",        on_off(data.args[ARG_DISTILLATION_WATER_PUMP_2].toInt()));
  lv_label_set_text_fmt(objects.distillation_active_output_label,  "Active Output: %s",                        output_state(data.args[ARG_DISTILLATION_ACTIVE_OUTPUT].toInt()));
}

void setup()
{
  serial.begin(BAUD_RATE);

  while (!display.begin()) {delay(INTERVAL);}

  ui_init();
}

void loop()
{
  send_cmd_task.run(send_cmd, INTERVAL);
  receive_value();
  
  display.update();
  ui_tick();

  delay(5);
}