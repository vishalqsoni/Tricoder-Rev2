/*
 * power_monitor.h - Voltage, current and power (INA219)
 */

#pragma once

struct PowerReading {
  float voltage;  // V
  float current;  // mA
  float power;    // mW
};

// Looks for the sensor. Call it once in setup(), after Wire.begin().
void powerBegin();

// Takes one measurement (about 3 ms) and puts it in `reading`. The sensor sleeps before
// and after it. Returns false if there is no sensor.
bool powerRead(PowerReading &reading);
