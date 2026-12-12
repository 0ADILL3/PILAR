#include <Arduino.h>
#include "Serial_Manager.h"
#include "Step_Runner.h"
#include "JSON_Manager.h"
#include <max6675.h>
#include <PCF8575.h>
#include <ESP32Servo.h>
#include "config.h"

Serial_Manager serial(&Serial2, ' ', disp_arg_reserves, DISP_ARG_COUNT);
Step_Runner send_value_task;
Step_Runner read_sensor_task;
Step_Runner log_json_task;
JSON_Manager doc;

MAX6675 thermocouple_1(THERMOCOUPLE_SCK_PIN, THERMOCOUPLE_1_CS_PIN, THERMOCOUPLE_SO_PIN);
MAX6675 thermocouple_2(THERMOCOUPLE_SCK_PIN, THERMOCOUPLE_2_CS_PIN, THERMOCOUPLE_SO_PIN);
MAX6675 thermocouple_3(THERMOCOUPLE_SCK_PIN, THERMOCOUPLE_3_CS_PIN, THERMOCOUPLE_SO_PIN);
MAX6675 thermocouple_4(THERMOCOUPLE_SCK_PIN, THERMOCOUPLE_4_CS_PIN, THERMOCOUPLE_SO_PIN);
MAX6675 thermocouple_5(THERMOCOUPLE_SCK_PIN, THERMOCOUPLE_5_CS_PIN, THERMOCOUPLE_SO_PIN);
MAX6675 thermocouple_6(THERMOCOUPLE_SCK_PIN, THERMOCOUPLE_6_CS_PIN, THERMOCOUPLE_SO_PIN);
PCF8575 pcf8575(PCF8575_ADDRESS);
Servo gas_valve_1;
Servo gas_valve_2;

bool     home_start_button                  = false;
bool     home_stop_button                   = false;

char     status[STATE_COUNT+1]              = "00000000";

float    pyrolysis_temp                     = 0.00f;
bool     pyrolysis_flame_sensor_1           = false;
float    pyrolysis_gas_valve_1              = 0.00f;
bool     pyrolysis_water_pump_1             = false;

float    pyrolysis_condenser_inlet_temp     = 0.00f;
float    pyrolysis_condenser_outlet_temp    = 0.00f;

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

float    distillation_condenser_inlet_temp  = 0.00f;
float    distillation_condenser_outlet_temp = 0.00f;

void set_status(uint8_t index, uint8_t state)
{
  if (index >= STATE_COUNT) {return;}
  if (state > 9) {return;}

  status[index] = char(state + 48);
}

uint8_t get_status(uint8_t index)
{
  if (index >= STATE_COUNT) {return 255;}

  return uint8_t(status[index] - 48);
}

void set_relay(uint8_t channel, bool state, bool active_low = true)
{
  if (channel > RELAY_ALL) {return;}

  uint8_t logic_level = active_low ? (state ? LOW : HIGH) : (state ? HIGH : LOW);
  (channel != RELAY_ALL) ? pcf8575.write(channel, logic_level) : pcf8575.write16(logic_level ? 0xFFFF : 0x0000);

  switch (channel)
  {
    case RELAY_WATER_PUMP_1: pyrolysis_water_pump_1 = state; break;
    case RELAY_OIL_VALVE_1: separator_oil_valve_1 = state; break;
    case RELAY_OIL_VALVE_2: separator_oil_valve_2 = state; break;
    case RELAY_OIL_PUMP: separator_oil_pump = state; break;
    case RELAY_WATER_PUMP_2: distillation_water_pump_2 = state; break;
    case RELAY_OIL_VALVE_4: (state == 1) ? distillation_active_output = 1 : distillation_active_output = 0; break;
    case RELAY_OIL_VALVE_5: (state == 1) ? distillation_active_output = 2 : distillation_active_output = 0; break;
    case RELAY_ALL:
      pyrolysis_water_pump_1 = state;
      separator_oil_valve_1 = state;
      separator_oil_valve_2 = state;
      separator_oil_pump = state;
      distillation_water_pump_2 = state;
      distillation_active_output = 0;
    default: break;
  }
}

void set_gas_valve(uint8_t index, uint8_t value)
{
  uint8_t degree = map(constrain(value, 0, 100), 100, 0, 0, 75);

  switch (index)
  {
    case 1: gas_valve_1.write(degree); pyrolysis_gas_valve_1 = value; break;
    case 2: gas_valve_2.write(degree); distillation_gas_valve_2 = value; break;
    default: break;
  }
}

uint16_t get_gas_sensor(uint8_t index)
{
  switch (index)
  {
    case 1: return digitalRead(GAS_SENSOR_1_PIN);
    case 2: return analogRead(GAS_SENSOR_2_PIN);
    default: return 0;
  }
}

uint16_t get_viscosity_sensor()
{
  return analogRead(VISCOSITY_SENSOR_PIN);
}

float get_ultrasonic_sensor()
{
  digitalWrite(ULTRASONIC_TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(ULTRASONIC_TRIG_PIN, HIGH);
  delayMicroseconds(15);
  digitalWrite(ULTRASONIC_TRIG_PIN, LOW);

  long duration = pulseIn(ULTRASONIC_ECHO_PIN, HIGH, 5000);

  return (duration == 0) ? -1.0f : (constrain(LIQUID_LEVEL_MAX - ((duration * 0.0343f) / 2.0f), 0.0f, LIQUID_LEVEL_MAX) / LIQUID_LEVEL_MAX * 100);
}

bool get_flame_sensor(uint8_t index)
{
  switch (index)
  {
    case 1: return !digitalRead(FLAME_SENSOR_1_PIN);
    case 2: return !digitalRead(FLAME_SENSOR_2_PIN);
    case 3: return !digitalRead(FLAME_SENSOR_3_PIN);
    default: return false;
  }
}

float get_thermocouple(uint8_t index)
{
  float reading = NAN;

  switch (index)
  {
    case 1: reading = thermocouple_1.readCelsius(); break;
    case 2: reading = thermocouple_2.readCelsius(); break;
    case 3: reading = thermocouple_3.readCelsius(); break;
    case 4: reading = thermocouple_4.readCelsius(); break;
    case 5: reading = thermocouple_5.readCelsius(); break;
    case 6: reading = thermocouple_6.readCelsius(); break;
    default: break;
  }
  
  return !isnan(reading) ? reading : -1.0f;
}

void write_actuator(bool init = false)
{
  if (!init)
  {
    if (get_status(STATE_RUNNING) == STATE_RUNNING_RUN)
    {
      set_gas_valve(1, map((millis() % 3000), 0, 3000, 0, 100));

      set_relay(RELAY_WATER_PUMP_1, ON);

      if ((millis()) % 3000 < 500)
      {
        set_relay(RELAY_IGNITION_MODULE_1, !pyrolysis_flame_sensor_1);
        set_relay(RELAY_IGNITION_MODULE_2, !separator_flame_sensor_2);
        set_relay(RELAY_IGNITION_MODULE_3, !distillation_flame_sensor_3);
      }
      else
      {
        set_relay(RELAY_IGNITION_MODULE_1, OFF);
        set_relay(RELAY_IGNITION_MODULE_2, OFF);
        set_relay(RELAY_IGNITION_MODULE_3, OFF);
      }
    }
    if ((get_status(STATE_RUNNING) == STATE_RUNNING_IDLE) || (get_status(STATE_RUNNING) == STATE_RUNNING_STOP))
    {
      set_gas_valve(1, OFF);
      set_relay(RELAY_ALL, OFF);
    }
  }

  else
  {
    set_gas_valve(1, OFF);
    set_gas_valve(2, OFF);

    set_relay(RELAY_ALL, OFF);
  }
}

void read_sensor()
{
  pyrolysis_temp = get_thermocouple(1);
  pyrolysis_flame_sensor_1 = get_flame_sensor(1);
  pyrolysis_condenser_inlet_temp = get_thermocouple(2);
  pyrolysis_condenser_outlet_temp = get_thermocouple(3);

  separator_liquid_level = get_ultrasonic_sensor();
  separator_flame_sensor_2 = get_flame_sensor(2);
  separator_gas_sensor_1 = get_gas_sensor(1);
  separator_gas_sensor_2 = get_gas_sensor(2);
  separator_viscosity_sensor = get_viscosity_sensor();
  
  distillation_temp = get_thermocouple(4);
  distillation_flame_sensor_3 = get_flame_sensor(3);
  distillation_condenser_inlet_temp = get_thermocouple(5);
  distillation_condenser_outlet_temp = get_thermocouple(6);
}

void receive_cmd()
{
  const Parsed_Args &data = serial.get_args();
  if (!data.available || data.arg_count < DISP_ARG_COUNT) return;

  home_start_button = data.args[ARG_START_BUTTON].toInt();
  home_stop_button  = data.args[ARG_STOP_BUTTON].toInt();

  if (home_start_button) {set_status(STATE_RUNNING, STATE_RUNNING_RUN);}
  if (home_stop_button)  {set_status(STATE_RUNNING, STATE_RUNNING_STOP);}
}

void send_value()
{
  Serial.printf("%s %.2f %d %.2f %d %.2f %d %d %d %d %d %d %d %.2f %d %.2f %d %d\n",
    status,
    pyrolysis_temp, pyrolysis_flame_sensor_1, pyrolysis_gas_valve_1, pyrolysis_water_pump_1,
    separator_liquid_level, separator_flame_sensor_2, separator_gas_sensor_1, separator_gas_sensor_2, separator_viscosity_sensor, separator_oil_valve_1, separator_oil_valve_2, separator_oil_pump,
    distillation_temp, distillation_flame_sensor_3, distillation_gas_valve_2, distillation_water_pump_2, distillation_active_output
  );
  Serial2.printf("%s %.2f %d %.2f %d %.2f %d %d %d %d %d %d %d %.2f %d %.2f %d %d\n",
    status,
    pyrolysis_temp, pyrolysis_flame_sensor_1, pyrolysis_gas_valve_1, pyrolysis_water_pump_1,
    separator_liquid_level, separator_flame_sensor_2, separator_gas_sensor_1, separator_gas_sensor_2, separator_viscosity_sensor, separator_oil_valve_1, separator_oil_valve_2, separator_oil_pump,
    distillation_temp, distillation_flame_sensor_3, distillation_gas_valve_2, distillation_water_pump_2, distillation_active_output
  );
}

void log_json()
{
  doc.add_array("Waktu", int(millis()/1000));

  (doc.save_to_file()) ? Serial.println("Data berhasil disimpan!") : Serial.println("Gagal menyimpan data!");
}

void pin_setup()
{
  pinMode(FLAME_SENSOR_1_PIN, INPUT);
  pinMode(FLAME_SENSOR_2_PIN, INPUT);
  pinMode(FLAME_SENSOR_3_PIN, INPUT);

  pinMode(ULTRASONIC_TRIG_PIN, OUTPUT);
  pinMode(ULTRASONIC_ECHO_PIN, INPUT);

  pinMode(VISCOSITY_SENSOR_PIN, INPUT);

  pinMode(GAS_SENSOR_1_PIN, INPUT);
  pinMode(GAS_SENSOR_2_PIN, INPUT);

  pinMode(GAS_VALVE_1_PIN, OUTPUT);
  pinMode(GAS_VALVE_2_PIN, OUTPUT);
  
  gas_valve_1.setPeriodHertz(50);
  gas_valve_2.setPeriodHertz(50);
  gas_valve_1.attach(GAS_VALVE_1_PIN, 500, 2400);
  gas_valve_2.attach(GAS_VALVE_2_PIN, 500, 2400);
  
  analogReadResolution(12);
}

void setup()
{
  Serial.begin(BAUD_RATE);
  Serial2.begin(BAUD_RATE, SERIAL_8N1, MAIN_UART_RX, MAIN_UART_TX);
  
  Wire.begin(PCF8575_SDA_PIN, PCF8575_SCL_PIN);
  while (!pcf8575.begin()) {delay(INTERVAL);}
  
  pin_setup();

  write_actuator(true);

  delay(INTERVAL);
}

void loop()
{
  receive_cmd();

  read_sensor_task.run(read_sensor, INTERVAL);

  write_actuator();

  send_value_task.run(send_value, INTERVAL);

  delay(5);
}