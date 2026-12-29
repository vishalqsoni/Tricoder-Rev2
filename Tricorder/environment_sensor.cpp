/*
 * environment_sensor.cpp - Temperature, pressure and altitude (BME280)
 */

#include "environment_sensor.h"
#include "config.h"
#include <Adafruit_BME280.h>

// Air pressure at sea level. The real value changes with the weather, so the altitude is
// only an estimate.
constexpr float SEA_LEVEL_HPA = 1013.25;

static Adafruit_BME280 bme;
static bool found = false;

void environmentBegin() {
  found = bme.begin(ENVIRONMENT_ADDRESS) || bme.begin(ENVIRONMENT_ADDRESS_ALT);
  Serial.println(found ? "BME280 ok" : "BME280 not found");
  if (!found) return;

  // Forced mode: the sensor sleeps until it is asked for a measurement. Humidity is not
  // shown on any screen, so it is not measured.
  bme.setSampling(Adafruit_BME280::MODE_FORCED,
                  Adafruit_BME280::SAMPLING_X1,    // Temperature
                  Adafruit_BME280::SAMPLING_X1,    // Pressure
                  Adafruit_BME280::SAMPLING_NONE,  // Humidity
                  Adafruit_BME280::FILTER_OFF);
}

bool environmentRead(EnvironmentReading &reading) {
  if (!found || !bme.takeForcedMeasurement()) return false;

  reading.temperature = bme.readTemperature();
  reading.pressure = bme.readPressure() / 100;  // Pa to hPa

  // Barometric formula
  reading.altitude = 44330 * (1 - pow(reading.pressure / SEA_LEVEL_HPA, 0.1903));
  return true;
}
