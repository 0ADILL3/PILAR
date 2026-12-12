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

float    pyrolysis_temp                     = 0.00f;
bool     pyrolysis_flame_sensor_1           = false;
float    pyrolysis_gas_valve_1              = 0.00f;
bool     pyrolysis_water_pump_1             = false;

float    separator_liquid_level             = 0.00f;
bool     separator_flame_sensor_2           = false;
bool     separator_gas_sensor_1             = false;
uint16_t separator_gas_sensor_2             = 0;
uint16_t separator_viscosity_sensor         = 0;
bool     separator_oil_valve_1              = false;
bool     separator_oil_valve_2              = false;
bool     separator_oil_pump                 = false;

float    distillation_temp                  = 0.00f;
bool     distillation_flame_sensor_3        = false;
float    distillation_gas_valve_2           = 0.00f;
bool     distillation_water_pump_2          = false;
uint8_t  distillation_active_output         = 0;

float    last_pyrolysis_temp                = 0.00f;
bool     last_pyrolysis_flame_sensor_1      = false;
float    last_pyrolysis_gas_valve_1         = 0.00f;
bool     last_pyrolysis_water_pump_1        = false;

float    last_separator_liquid_level        = 0.00f;
bool     last_separator_flame_sensor_2      = false;
bool     last_separator_gas_sensor_1        = false;
uint16_t last_separator_gas_sensor_2        = 0;
uint16_t last_separator_viscosity_sensor    = 0;
bool     last_separator_oil_valve_1         = false;
bool     last_separator_oil_valve_2         = false;
bool     last_separator_oil_pump            = false;

float    last_distillation_temp             = 0.00f;
bool     last_distillation_flame_sensor_3   = false;
float    last_distillation_gas_valve_2      = 0.00f;
bool     last_distillation_water_pump_2     = false;
uint8_t  last_distillation_active_output    = 0;

const char *state_running(char c)
{
  switch (c)
  {
    case '0': return "IDLE";
    case '1': return "RUN";
    case '2': return "STOP";
    default:  return "";
  }
}
const char *state_pyrolysis(char c)
{
  switch (c)
  {
    case '1': return "PYRO:SPARK";
    case '2': return "PYRO:PURGE";
    case '3': return "PYRO:ON";
    case '4': return "PYRO:FAIL";
    default:  return "";
  }
}
const char *state_flare(char c)
{
  switch (c)
  {
    case '1': return "FLARE:SPARK";
    case '2': return "FLARE:PURGE";
    case '3': return "FLARE:ON";
    case '4': return "FLARE:FAIL";
    case '5': return "GAS LEAK!";
    default:  return "";
  }
}
const char *state_sedimentation(char c)
{
  switch (c)
  {
    case '1': return "SED:WAIT";
    case '2': return "SED:OK";
    default:  return "";
  }
}
const char *state_liquid(char c)
{
  switch (c)
  {
    case '1': return "DRAIN";
    case '2': return "OIL-TRANS";
    case '3': return "TRANS:OK";
    default:  return "";
  }
}
const char *state_pyrolysis_stop(char c)
{
  switch (c)
  {
    case '1': return "SETTLING";
    case '2': return "PYRO:OFF";
    default:  return "";
  }
}
const char *state_distillation(char c)
{
  switch (c)
  {
    case '1': return "DIST:SPARK";
    case '2': return "DIST:PURGE";
    case '3': return "DIST:ON";
    case '4': return "DIST:FAIL";
    default:  return "";
  }
}
const char *state_vapor(char c)
{
  switch (c)
  {
    case '1': return "LIGHT-FRAC";
    case '2': return "MID-FRAC";
    case '3': return "DONE";
    default:  return "";
  }
}
const char *states(const char *value)
{
  if (strlen(value) < STATE_COUNT) return "";

  static char text[64];
  text[0] = '\0';

  const char *parts[STATE_COUNT] = {
    state_running(value[STATE_RUNNING]),
    state_pyrolysis(value[STATE_PYROLYSIS_BURNER]),
    state_flare(value[STATE_FLARE_BURNER]),
    state_sedimentation(value[STATE_SEDIMENTATION]),
    state_liquid(value[STATE_LIQUID_DIRECTION]),
    state_pyrolysis_stop(value[STATE_PYROLYSIS_STOP]),
    state_distillation(value[STATE_DISTILLATION_BURNER]),
    state_vapor(value[STATE_VAPOR_DIRECTION])
  };

  for (uint8_t i = 0; i < STATE_COUNT; i++)
  {
    if (parts[i][0] != '\0')
    {
      if (text[0] != '\0') strncat(text, " | ", sizeof(text) - strlen(text) - 1);
      strncat(text, parts[i], sizeof(text) - strlen(text) - 1);
    }
  }

  return text;
}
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
  
  pyrolysis_temp                     = data.args[ARG_PYROLYSIS_TEMP].toFloat();
  pyrolysis_flame_sensor_1           = data.args[ARG_PYROLYSIS_FLAME_SENSOR_1].toInt();
  pyrolysis_gas_valve_1              = data.args[ARG_PYROLYSIS_GAS_VALVE_1].toFloat();
  pyrolysis_water_pump_1             = data.args[ARG_PYROLYSIS_WATER_PUMP_1].toInt();
  separator_liquid_level             = data.args[ARG_SEPARATOR_LIQUID_LEVEL].toFloat();
  separator_flame_sensor_2           = data.args[ARG_SEPARATOR_FLAME_SENSOR_2].toInt();
  separator_gas_sensor_1             = data.args[ARG_SEPARATOR_GAS_SENSOR_1].toInt();
  separator_gas_sensor_2             = data.args[ARG_SEPARATOR_GAS_SENSOR_2].toInt();
  separator_viscosity_sensor         = data.args[ARG_SEPARATOR_VISCOSITY_SENSOR].toInt();
  separator_oil_valve_1              = data.args[ARG_SEPARATOR_OIL_VALVE_1].toInt();
  separator_oil_valve_2              = data.args[ARG_SEPARATOR_OIL_VALVE_2].toInt();
  separator_oil_pump                 = data.args[ARG_SEPARATOR_OIL_PUMP].toInt();
  distillation_temp                  = data.args[ARG_DISTILLATION_TEMP].toFloat();
  distillation_flame_sensor_3        = data.args[ARG_DISTILLATION_FLAME_SENSOR_3].toInt();
  distillation_gas_valve_2           = data.args[ARG_DISTILLATION_GAS_VALVE_2].toFloat();
  distillation_water_pump_2          = data.args[ARG_DISTILLATION_WATER_PUMP_2].toInt();
  distillation_active_output         = data.args[ARG_DISTILLATION_ACTIVE_OUTPUT].toInt();

  set_var_pyrolysis_temp(pyrolysis_temp);
  set_var_pyrolysis_gas_valve_1(pyrolysis_gas_valve_1);
  set_var_separator_liquid_level(separator_liquid_level);
  set_var_distillation_temp(distillation_temp);
  set_var_distillation_gas_valve_2(distillation_gas_valve_2);

  const char *new_status = states(data.args[ARG_STATUS].c_str());
  if (strcmp(lv_label_get_text(objects.status), new_status) != 0) {lv_label_set_text(objects.status, new_status);}

  if (pyrolysis_temp != last_pyrolysis_temp)
    {lv_label_set_text_fmt(objects.home_pyrolysis_temp_label,         "Pyrolysis Temp      : %.2f C",             pyrolysis_temp);}
  if (separator_liquid_level != last_separator_liquid_level)
    {lv_label_set_text_fmt(objects.home_separator_liquid_level_label, "Liquid Level           : %.2f %%",         separator_liquid_level);}
  if (distillation_temp != last_distillation_temp)
    {lv_label_set_text_fmt(objects.home_distillation_temp_label,      "Distillation Temp  : %.2f C",              distillation_temp);}
  if (separator_gas_sensor_2 != last_separator_gas_sensor_2)
    {lv_label_set_text_fmt(objects.home_separator_gas_sensor_2_label, "Gas Leak : %d ppm (%s)",                   separator_gas_sensor_2, gas_2_state(separator_gas_sensor_2));}
  if (pyrolysis_temp != last_pyrolysis_temp)
    {lv_label_set_text_fmt(objects.pyrolysis_temp_label,              "%.0f C",                                   pyrolysis_temp);}
  if (pyrolysis_flame_sensor_1 != last_pyrolysis_flame_sensor_1)
    {lv_label_set_text_fmt(objects.pyrolysis_flame_sensor_1_label,    "Flame Sensor                 : %s",        on_off(pyrolysis_flame_sensor_1));}
  if (pyrolysis_gas_valve_1 != last_pyrolysis_gas_valve_1)
    {lv_label_set_text_fmt(objects.pyrolysis_gas_valve_1_label,       "Gas Valve                      : %.2f %%", pyrolysis_gas_valve_1);}
  if (pyrolysis_water_pump_1 != last_pyrolysis_water_pump_1)
    {lv_label_set_text_fmt(objects.pyrolysis_water_pump_1_label,      "Water Pump                   : %s",        on_off(pyrolysis_water_pump_1));}
  if (separator_liquid_level != last_separator_liquid_level)
    {lv_label_set_text_fmt(objects.separator_liquid_level_label,      "Liquid Level %.2f %%",                     separator_liquid_level);}
  if (separator_flame_sensor_2 != last_separator_flame_sensor_2)
    {lv_label_set_text_fmt(objects.separator_flame_sensor_2_label,    "Flame %s",                                 on_off(separator_flame_sensor_2));}
  if (separator_gas_sensor_1 != last_separator_gas_sensor_1)
    {lv_label_set_text_fmt(objects.separator_gas_sensor_1_label,      "Inner Gas %s",                             gas_1_state(separator_gas_sensor_1));}
  if (separator_gas_sensor_2 != last_separator_gas_sensor_2)
    {lv_label_set_text_fmt(objects.separator_gas_sensor_2_label,      "Gas Leak : %d ppm (%s)",                   separator_gas_sensor_2, gas_2_state(separator_gas_sensor_2));}
  if (separator_viscosity_sensor != last_separator_viscosity_sensor)
    {lv_label_set_text_fmt(objects.separator_viscosity_sensor_label,  "Viscosity Detect           : %s",          viscosity_state(separator_viscosity_sensor));}
  if (separator_oil_valve_1 != last_separator_oil_valve_1)
    {lv_label_set_text_fmt(objects.separator_oil_valve_1_label,       "Drain Valve %s",                           on_off(separator_oil_valve_1));}
  if (separator_oil_valve_2 != last_separator_oil_valve_2)
    {lv_label_set_text_fmt(objects.separator_oil_valve_2_label,       "Oil Valve %s",                             on_off(separator_oil_valve_2));}
  if (separator_oil_pump != last_separator_oil_pump)
    {lv_label_set_text_fmt(objects.separator_oil_pump_label,          "Transfer Pump %s",                         on_off(separator_oil_pump));}
  if (distillation_temp != last_distillation_temp)
    {lv_label_set_text_fmt(objects.distillation_temp_label,           "%.0f C",                                   distillation_temp);}
  if (distillation_flame_sensor_3 != last_distillation_flame_sensor_3)
    {lv_label_set_text_fmt(objects.distillation_flame_sensor_3_label, "Flame Sensor                 : %s",        on_off(distillation_flame_sensor_3));}
  if (distillation_gas_valve_2 != last_distillation_gas_valve_2)
    {lv_label_set_text_fmt(objects.distillation_gas_valve_2_label,    "Gas Valve                      : %.2f %%", distillation_gas_valve_2);}
  if (distillation_water_pump_2 != last_distillation_water_pump_2)
    {lv_label_set_text_fmt(objects.distillation_water_pump_2_label,   "Water Pump                   : %s",        on_off(distillation_water_pump_2));}
  if (distillation_active_output != last_distillation_active_output)
    {lv_label_set_text_fmt(objects.distillation_active_output_label,  "Active Output: %s",                        output_state(distillation_active_output));}
  
  last_pyrolysis_temp                = pyrolysis_temp;
  last_pyrolysis_flame_sensor_1      = pyrolysis_flame_sensor_1;
  last_pyrolysis_gas_valve_1         = pyrolysis_gas_valve_1;
  last_pyrolysis_water_pump_1        = pyrolysis_water_pump_1;
  last_separator_liquid_level        = separator_liquid_level;
  last_separator_flame_sensor_2      = separator_flame_sensor_2;
  last_separator_gas_sensor_1        = separator_gas_sensor_1;
  last_separator_gas_sensor_2        = separator_gas_sensor_2;
  last_separator_viscosity_sensor    = separator_viscosity_sensor;
  last_separator_oil_valve_1         = separator_oil_valve_1;
  last_separator_oil_valve_2         = separator_oil_valve_2;
  last_separator_oil_pump            = separator_oil_pump;
  last_distillation_temp             = distillation_temp;
  last_distillation_flame_sensor_3   = distillation_flame_sensor_3;
  last_distillation_gas_valve_2      = distillation_gas_valve_2;
  last_distillation_water_pump_2     = distillation_water_pump_2;
  last_distillation_active_output    = distillation_active_output;
}

void setup()
{
  serial.begin(BAUD_RATE);

  while (!display.begin()) {delay(INTERVAL);}

  ui_init();
}

void loop()
{
  receive_value();
  
  display.update();
  ui_tick();

  send_cmd_task.run(send_cmd, INTERVAL);

  delay(5);
}