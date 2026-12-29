/*
 * power_monitor.cpp - Voltage, current and power (INA219)
 */

#include "power_monitor.h"
#include "config.h"
#include <Adafruit_INA219.h>

static Adafruit_INA219 ina219(POWER_MONITOR_ADDRESS);
static bool found = false;

void powerBegin() {
  found = ina219.begin();
  Serial.println(found ? "INA219 ok" : "INA219 not found");
  if (found) ina219.powerSave(true);  // Sleep until the battery screen opens
}

bool powerRead(PowerReading &reading) {
  if (!found) return false;

  ina219.powerSave(false);
  delay(3);  // One measurement takes a little over 1 ms

  reading.voltage = ina219.getBusVoltage_V();
  reading.current = ina219.getCurrent_mA();
  reading.power = ina219.getPower_mW();

  ina219.powerSave(true);
  return true;
}
