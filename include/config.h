#ifndef CONFIG_H
#define CONFIG_H

#define BAUD_RATE              115200
#define DISP_UART_RX           44
#define DISP_UART_TX           43
#define MAIN_UART_RX           18
#define MAIN_UART_TX           17

#define INTERVAL               250

#define THERMOCOUPLE_SCK_PIN   12
#define THERMOCOUPLE_SO_PIN    13
#define THERMOCOUPLE_1_CS_PIN  14
#define THERMOCOUPLE_2_CS_PIN  15
#define THERMOCOUPLE_3_CS_PIN  16
#define THERMOCOUPLE_4_CS_PIN  21
#define THERMOCOUPLE_5_CS_PIN  47
#define THERMOCOUPLE_6_CS_PIN  48

#define FLAME_SENSOR_1_PIN     5
#define FLAME_SENSOR_2_PIN     6
#define FLAME_SENSOR_3_PIN     7

#define ULTRASONIC_TRIG_PIN    10
#define ULTRASONIC_ECHO_PIN    11

#define VISCOSITY_SENSOR_PIN   4

#define GAS_SENSOR_1_PIN       1
#define GAS_SENSOR_2_PIN       2

#define GAS_VALVE_1_PIN        38
#define GAS_VALVE_2_PIN        39

#define PCF8575_SDA_PIN        8
#define PCF8575_SCL_PIN        9
#define PCF8575_ADDRESS        0x20

#define GAS_LEAK_MIN           500
#define VISCOSITY_WATER_MIN    65
#define VISCOSITY_WATER_MAX    85
#define VISCOSITY_OIL_MIN      85
#define LIQUID_LEVEL_MAX       40.0f

enum Active_Output : uint8_t
{
  NONE,
  LIGHT_FRACTION,
  MIDDLE_FRACTION
};

enum ON_OFF : bool
{
  OFF,
  ON
};

enum Relay_Channel : uint8_t
{
  RELAY_IGNITION_MODULE_1,
  RELAY_WATER_PUMP_1,

  RELAY_IGNITION_MODULE_2,
  RELAY_OIL_VALVE_1,
  RELAY_OIL_VALVE_2,
  RELAY_OIL_PUMP,

  RELAY_IGNITION_MODULE_3,
  RELAY_OIL_VALVE_3,
  RELAY_OIL_VALVE_4,
  RELAY_OIL_VALVE_5,
  RELAY_WATER_PUMP_2,

  RELAY_ALL
};

enum Disp_States : uint8_t
{
  STATE_RUNNING,
  STATE_PYROLYSIS_BURNER,
  STATE_FLARE_BURNER,
  STATE_SEDIMENTATION,
  STATE_LIQUID_DIRECTION,
  STATE_PYROLYSIS_STOP,
  STATE_DISTILLATION_BURNER,
  STATE_VAPOR_DIRECTION,

  STATE_COUNT,

  STATE_RUNNING_IDLE                 = 0,
  STATE_RUNNING_RUN                  = 1,
  STATE_RUNNING_STOP                 = 2,
  
  STATE_PYROLYSIS_IDLE               = 0,
  STATE_PYROLYSIS_SPARKING           = 1,
  STATE_PYROLYSIS_PURGE              = 2,
  STATE_PYROLYSIS_VERIFIED           = 3,
  STATE_PYROLYSIS_FAILURE            = 4,

  STATE_FLARE_IDLE                   = 0,
  STATE_FLARE_SPARKING               = 1,
  STATE_FLARE_PURGE                  = 2,
  STATE_FLARE_VERIFIED               = 3,
  STATE_FLARE_FAILURE                = 4,
  STATE_FLARE_GAS_LEAK_DANGER        = 5,

  STATE_SEDIMENTATION_IDLE           = 0,
  STATE_SEDIMENTATION_WAITING        = 1,
  STATE_SEDIMENTATION_COMPLETE       = 2,

  STATE_LIQUID_IDLE                  = 0,
  STATE_LIQUID_WATER_DRAIN           = 1,
  STATE_LIQUID_OIL_TRANSFER          = 2,
  STATE_LIQUID_OIL_TRANSFER_COMPLETE = 3,

  STATE_PYROLYSIS_HEATING            = 0,
  STATE_LIQUID_SETTLING_VERIFY       = 1,
  STATE_PYROLYSIS_STOPPED            = 2,

  STATE_DISTILLATION_IDLE            = 0,
  STATE_DISTILLATION_SPARKING        = 1,
  STATE_DISTILLATION_PURGE           = 2,
  STATE_DISTILLATION_VERIFIED        = 3,
  STATE_DISTILLATION_FAILURE         = 4,

  STATE_VAPOR_IDLE                   = 0,
  STATE_VAPOR_LIGHT_FRACTION         = 1,
  STATE_VAPOR_MIDDLE_FRACTION        = 2,
  STATE_COMPLETE                     = 3
};

enum Disp_Args : uint8_t
{
  ARG_START_BUTTON,                 // bool (0: "OFF", 1: "ON")
  ARG_STOP_BUTTON,                  // bool (0: "OFF", 1: "ON")

  DISP_ARG_COUNT
};

enum Main_Args : uint8_t
{
  ARG_STATUS,                       // Teks kombinasi status header, misal: "012" -> (0: RUNNING", 1: "IDLE", 2: "FAILURE")

  ARG_PYROLYSIS_TEMP,               // float (600.00 C)
  ARG_PYROLYSIS_FLAME_SENSOR_1,     // bool (0: "OFF", 1: "ON")
  ARG_PYROLYSIS_GAS_VALVE_1,        // float (0.00 - 100.00 %)
  ARG_PYROLYSIS_WATER_PUMP_1,       // bool (0: "OFF", 1: "ON")

  ARG_SEPARATOR_LIQUID_LEVEL,       // float (0.00 - 100.00 %)
  ARG_SEPARATOR_FLAME_SENSOR_2,     // bool (0: "OFF", 1: "ON")
  ARG_SEPARATOR_GAS_SENSOR_1,       // bool (0: "OFF", 1: "ON") (Gas Detected)
  ARG_SEPARATOR_GAS_SENSOR_2,       // uint16_t (10000 ppm)
  ARG_SEPARATOR_VISCOSITY_SENSOR,   // uint16_t (0: "None", 1: "Water", 2: "Oil")
  ARG_SEPARATOR_OIL_VALVE_1,        // bool (0: "OFF", 1: "ON") (Drain Valve)
  ARG_SEPARATOR_OIL_VALVE_2,        // bool (0: "OFF", 1: "ON") (Transfer Valve)
  ARG_SEPARATOR_OIL_PUMP,           // bool (0: "OFF", 1: "ON") (Transfer Pump)

  ARG_DISTILLATION_TEMP,            // float (300.00 C)
  ARG_DISTILLATION_FLAME_SENSOR_3,  // bool (0: "OFF", 1: "ON")
  ARG_DISTILLATION_GAS_VALVE_2,     // float (0.00 - 100.00 %)
  ARG_DISTILLATION_WATER_PUMP_2,    // bool (0: "OFF", 1: "ON")
  ARG_DISTILLATION_ACTIVE_OUTPUT,   // uint8_t (0: "None", 1: "Fraksi Ringan", 2: "Fraksi Menengah")

  MAIN_ARG_COUNT
};

const uint8_t disp_arg_reserves[DISP_ARG_COUNT] = {
  3,
  3
};

const uint8_t main_arg_reserves[MAIN_ARG_COUNT] = {
  10,

  8,
  3,
  8,
  3,

  8,
  3,
  3,
  8,
  8,
  3,
  3,
  3,

  8,
  3,
  8,
  3,
  3
};

#endif