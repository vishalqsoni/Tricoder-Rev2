/*
 * battery_screen.cpp - Battery screen: voltage, current, power and charge
 */

#include "battery_screen.h"
#include "config.h"
#include "display.h"
#include "power_monitor.h"
#include "graphics/split_frame.h"

// Charge bar
constexpr int16_t BAR_X = 30;
constexpr int16_t BAR_Y = 110;
constexpr int16_t BAR_WIDTH = 100;
constexpr int16_t BAR_HEIGHT = 10;

// Every new measurement counts for 20 %. The LEDs make the current jump up and down all
// the time, and this keeps the numbers readable.
constexpr float SMOOTHING = 0.2;

static float current;  // mA, smoothed
static float power;    // mW, smoothed
static uint32_t lastReadMs;

static void showReading(float voltage) {
  // A Li-ion cell is empty at 3.0 V and full at 4.2 V
  float charge = (voltage - BATTERY_EMPTY_V) / (BATTERY_FULL_V - BATTERY_EMPTY_V);
  int percent = constrain(charge, 0.0f, 1.0f) * 100;

  // %6.1f always takes up 6 characters, so a new number covers the old one completely
  char text[24];
  snprintf(text, sizeof(text), "V: %.2f V", voltage);
  displayText(30, 45, 1, ST77XX_GREEN, text);
  snprintf(text, sizeof(text), "I: %6.1f mA", current);
  displayText(30, 60, 1, ST77XX_CYAN, text);
  snprintf(text, sizeof(text), "P: %6.1f mW", power);
  displayText(30, 75, 1, ST77XX_YELLOW, text);
  snprintf(text, sizeof(text), "BAT: %3d%%", percent);
  displayText(30, 90, 1, ST77XX_YELLOW, text);

  // Fill the bar from the left, and clear the rest of it
  uint16_t color = percent > 60 ? ST77XX_GREEN : percent > 30 ? ST77XX_YELLOW : ST77XX_RED;
  int16_t inside = BAR_WIDTH - 2;
  int16_t filled = inside * percent / 100;
  tft.fillRect(BAR_X + 1, BAR_Y + 1, filled, BAR_HEIGHT - 2, color);
  tft.fillRect(BAR_X + 1 + filled, BAR_Y + 1, inside - filled, BAR_HEIGHT - 2, ST77XX_BLACK);
}

void batteryOpen() {
  displayPicture(split_frame);
  tft.fillRect(30, 35, 120, 80, ST77XX_BLACK);  // Black box for the text
  lastReadMs = millis();

  PowerReading reading;
  if (!powerRead(reading)) {
    displayText(30, 60, 1, ST77XX_RED, "NO SENSOR");
    return;
  }

  current = reading.current;
  power = reading.power;
  tft.drawRect(BAR_X, BAR_Y, BAR_WIDTH, BAR_HEIGHT, ST77XX_WHITE);
  showReading(reading.voltage);
}

void batteryUpdate() {
  if (millis() - lastReadMs < BATTERY_READ_MS) return;
  lastReadMs = millis();

  PowerReading reading;
  if (!powerRead(reading)) return;

  current += (reading.current - current) * SMOOTHING;
  power += (reading.power - power) * SMOOTHING;
  showReading(reading.voltage);
}
