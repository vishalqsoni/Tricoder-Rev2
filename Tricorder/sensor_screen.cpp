/*
 * sensor_screen.cpp - Pressure, altitude and temperature screens
 *
 * The background is drawn once, when the screen opens. After that, only the number is
 * drawn again, and only if it has changed enough to matter. This way nothing flickers.
 */

#include "sensor_screen.h"
#include "config.h"
#include "display.h"
#include "environment_sensor.h"
#include "graphics/altitude_background.h"
#include "graphics/pressure_background.h"
#include "graphics/temperature_background.h"

constexpr float MIN_CHANGE = 0.2;  // Smallest change that is shown (hPa, m or C)

static Screen shownScreen;     // Which of the three screens is open
static float shownValue;       // Number that is on the display now
static bool valueShown;        // False until the first number has been drawn
static uint32_t lastReadMs;

static void showReading() {
  lastReadMs = millis();

  EnvironmentReading reading;
  if (!environmentRead(reading)) {
    displayText(30, 50, 2, ST77XX_RED, "NO SENSOR ");
    valueShown = false;
    return;
  }

  float value = reading.temperature;
  const char *unit = "C";
  if (shownScreen == SCREEN_PRESSURE) {
    value = reading.pressure;
    unit = "hPa";
  }
  else if (shownScreen == SCREEN_ALTITUDE) {
    value = reading.altitude;
    unit = "m";
  }

  if (valueShown && fabs(value - shownValue) < MIN_CHANGE) return;
  shownValue = value;
  valueShown = true;

  char number[16];
  snprintf(number, sizeof(number), "%.1f %s", value, unit);

  // Spaces up to 10 characters wipe out what is left of a longer number
  char text[16];
  snprintf(text, sizeof(text), "%-10s", number);
  displayText(30, 50, 2, ST77XX_GREEN, text);
}

void sensorOpen(Screen screen) {
  shownScreen = screen;
  valueShown = false;

  if (screen == SCREEN_PRESSURE) displayPicture(pressure_background);
  else if (screen == SCREEN_ALTITUDE) displayPicture(altitude_background);
  else displayPicture(temperature_background);

  // Hints for the touch pads. The temperature picture has no room for them.
  if (screen != SCREEN_TEMPERATURE) {
    displayText(11, 117, 1, ST77XX_YELLOW, "A");
    displayText(76, 117, 1, ST77XX_YELLOW, "OK");
    displayText(126, 117, 1, ST77XX_YELLOW, "BACK");
  }

  tft.fillRect(30, 50, 120, 30, ST77XX_BLACK);  // Black box for the number
  showReading();
}

void sensorUpdate() {
  if (millis() - lastReadMs >= ENVIRONMENT_READ_MS) showReading();
}
