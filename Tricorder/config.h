/*
 * config.h - Everything you may want to change: pins, addresses and times
 */

#pragma once

#include <Arduino.h>

// ===== CAMERA =====
// 1 switches the camera screen on. It also needs the JPEGDecoder library, and PSRAM
// enabled in the Tools menu. With 0, the CAMERA entry only shows a message.
#ifndef USE_CAMERA
#define USE_CAMERA 0
#endif

// ===== PINS =====
// GPIO numbers of the ESP32-S3. The name printed on the XIAO board is behind each one.

// Display (ST7735)
constexpr uint8_t PIN_TFT_CS   = 4;  // D3
constexpr uint8_t PIN_TFT_DC   = 5;  // D4
constexpr uint8_t PIN_TFT_RST  = 6;  // D5
constexpr uint8_t PIN_TFT_SCK  = 7;  // D8
constexpr uint8_t PIN_TFT_MOSI = 9;  // D10

// I2C wires, shared by the BME280, the INA219 and the MCP23008
constexpr uint8_t PIN_I2C_SDA = 2;   // D1
constexpr uint8_t PIN_I2C_SCL = 3;   // D2

// LED strips (WS2812B)
constexpr uint8_t PIN_LED_STRIP_1 = 8;  // D9
constexpr uint8_t PIN_LED_STRIP_2 = 1;  // D0

// Sound module (JQ6500). The wires cross over: our RX goes to its TX.
constexpr uint8_t PIN_AUDIO_RX = 44;  // D7
constexpr uint8_t PIN_AUDIO_TX = 43;  // D6

// ===== I2C ADDRESSES =====
constexpr uint8_t TOUCH_PADS_ADDRESS      = 0x20;  // MCP23008 with A0, A1 and A2 on GND
constexpr uint8_t POWER_MONITOR_ADDRESS   = 0x40;  // INA219
constexpr uint8_t ENVIRONMENT_ADDRESS     = 0x76;  // BME280
constexpr uint8_t ENVIRONMENT_ADDRESS_ALT = 0x77;  // Some BME280 modules use this one

// ===== DISPLAY =====
constexpr uint32_t TFT_SPEED_HZ = 27000000;

// ===== LEDS =====
constexpr uint8_t LED_COUNT_1 = 20;
constexpr uint8_t LED_COUNT_2 = 15;

// ===== SOUND =====
constexpr uint8_t AUDIO_VOLUME = 30;  // 0 is silent, 30 is the loudest

// ===== BATTERY =====
// Voltage of one Li-ion cell when it is empty and when it is full
constexpr float BATTERY_EMPTY_V = 3.0;
constexpr float BATTERY_FULL_V  = 4.2;

// ===== TIMES (in milliseconds) =====
// The startup takes about as long as its sound: 2.4 s + 31 pictures x 0.4 s = 15 s. With
// 100 instead of 400, the pictures move faster and the menu opens after 6 s.
constexpr uint32_t SPLASH_MS             = 2400;   // How long the splash screen stays
constexpr uint32_t STARTUP_PICTURE_MS    = 400;    // Time per startup picture

constexpr uint32_t SCANNING_PICTURE_MS   = 300;    // Time per scanning picture
constexpr uint32_t SCANNING_DURATION_MS  = 16000;  // The scanning sound is about 15 s long

constexpr uint32_t ALERT_LETTER_MS       = 50;     // Time between two letters
constexpr uint32_t ALERT_HOLD_MS         = 1000;   // How long the full message stays
constexpr uint32_t ALERT_DURATION_MS     = 7000;

constexpr uint32_t TOUCH_READ_MS         = 20;     // How often the touch pads are read
constexpr uint32_t ENVIRONMENT_READ_MS   = 2000;   // How often a sensor screen measures
constexpr uint32_t BATTERY_READ_MS       = 200;    // How often the battery screen measures
