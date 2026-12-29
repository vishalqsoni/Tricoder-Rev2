/*
 * touch_pads.h - The six touch pads
 *
 * Each pad is a TTP223 touch sensor. All of them are connected to an MCP23008 chip, so
 * the ESP32 needs only the two I2C wires to read them.
 */

#pragma once

#include <Arduino.h>

// The number is the input of the MCP23008 that the pad is connected to (GP0 to GP7).
// The label printed on the case is behind each one.
enum TouchPad : uint8_t {
  PAD_DOWN   = 0,    // BIO:  next menu entry, or back to the menu
  PAD_SELECT = 1,    // MET:  open the selected menu entry
  PAD_UP     = 2,    // GEO:  previous menu entry, or back to the menu
  PAD_LEDS   = 3,    // E:    LEDs on or off
  PAD_SPARE  = 4,    //       not used yet
  PAD_ALERT  = 5,    // F1F2: start the alert
  PAD_NONE   = 255
};

// Sets up the MCP23008. Call it once in setup(), after Wire.begin().
void touchPadsBegin();

// Returns the pad that has just been touched, or PAD_NONE. Each touch is returned only
// once, so holding a pad does not repeat it.
TouchPad touchPadsRead();
