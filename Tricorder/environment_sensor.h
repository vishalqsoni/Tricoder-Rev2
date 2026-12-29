/*
 * environment_sensor.h - Temperature, pressure and altitude (BME280)
 */

#pragma once

struct EnvironmentReading {
  float temperature;  // Degrees Celsius
  float pressure;     // hPa
  float altitude;     // Meters, estimated from the pressure
};

// Looks for the sensor. Call it once in setup(), after Wire.begin().
void environmentBegin();

// Takes one measurement (about 10 ms) and puts it in `reading`. The sensor sleeps before
// and after it. Returns false if the sensor does not answer.
bool environmentRead(EnvironmentReading &reading);
