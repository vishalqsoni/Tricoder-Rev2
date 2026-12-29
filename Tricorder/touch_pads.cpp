/*
 * touch_pads.cpp - The six touch pads
 *
 * The MCP23008 returns all its inputs in one byte, one bit for each pad. A bit is 1 while
 * the pad is being touched. A new touch is a bit that is 1 now and was 0 before.
 */

#include "touch_pads.h"
#include "config.h"
#include <Wire.h>

// Registers of the MCP23008
constexpr uint8_t REGISTER_DIRECTION = 0x00;  // 1 = input
constexpr uint8_t REGISTER_PULL_UPS  = 0x06;  // 1 = pull-up resistor on
constexpr uint8_t REGISTER_INPUTS    = 0x09;

static uint8_t touched = 0;  // Pads that were touched at the last reading

// Returns false if the chip does not answer
static bool writeRegister(uint8_t reg, uint8_t value) {
  Wire.beginTransmission(TOUCH_PADS_ADDRESS);
  Wire.write(reg);
  Wire.write(value);
  return Wire.endTransmission() == 0;
}

// Returns one bit for each pad. If the chip does not answer, nothing has changed.
static uint8_t readInputs() {
  Wire.beginTransmission(TOUCH_PADS_ADDRESS);
  Wire.write(REGISTER_INPUTS);
  Wire.endTransmission();

  if (Wire.requestFrom(TOUCH_PADS_ADDRESS, (uint8_t)1) != 1) return touched;
  return Wire.read();
}

void touchPadsBegin() {
  bool found = writeRegister(REGISTER_DIRECTION, 0xFF);
  writeRegister(REGISTER_PULL_UPS, 0xFF);
  Serial.println(found ? "MCP23008 ok" : "MCP23008 not found");

  // An input with no pad connected always reads 1. Starting from the current state means
  // that such an input never counts as a new touch.
  touched = readInputs();
}

TouchPad touchPadsRead() {
  static uint32_t lastReadMs = 0;
  if (millis() - lastReadMs < TOUCH_READ_MS) return PAD_NONE;
  lastReadMs = millis();

  uint8_t before = touched;
  touched = readInputs();
  uint8_t newTouches = touched & ~before;

  // If two pads are touched at the same moment, only the first one counts
  for (uint8_t pad = PAD_DOWN; pad <= PAD_ALERT; pad++) {
    if (bitRead(newTouches, pad)) return (TouchPad)pad;
  }
  return PAD_NONE;
}
