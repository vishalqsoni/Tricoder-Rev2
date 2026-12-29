/*
 * led_animations.cpp - Light patterns
 *
 * How it works
 * ------------
 * No effect needs a timer or a position of its own. Both come from the clock:
 *
 *   elapsed / 120       how many steps of 120 ms have passed
 *   elapsed / 120 % 4   the same, but counting 0, 1, 2, 3, 0, 1, 2, 3, ...
 *
 * So "3 + elapsed / 200 % 4" is a dot that runs over the LEDs 3, 4, 5 and 6 and moves
 * every 200 ms.
 *
 * On every pass, the picture is first drawn in memory. It is sent to the LEDs only if it
 * is different from the last one.
 *
 * LED map (the first LED of a strip is number 0)
 * ----------------------------------------------
 *   Strip 1   0-1     red dot, jumps every 1.5 s
 *             2-3     blue dot, jumps every 1.7 s
 *             4-7     cyan dot, runs from 7 to 4
 *             8-11    cyan dot, runs from 8 to 11
 *             12-17   green comet with a fading tail
 *             18-19   yellow, always on
 *
 *   Strip 2   0       green, always on
 *             1       yellow, always on
 *             2       red, blinks every 0.5 s
 *             3-6     green dot, runs from 3 to 6
 *             7-9     yellow dot, moves back and forth
 *             10      blue, blinks every second
 *             11-12   yellow, orange, then red for good
 *             13      red, always on
 *             14      cyan, always on
 */

#include "led_animations.h"
#include "config.h"
#include <Adafruit_NeoPixel.h>

// WS2812B LEDs expect the colors in the order green, red, blue, at 800 kHz
static Adafruit_NeoPixel strip1(LED_COUNT_1, PIN_LED_STRIP_1, NEO_GRB + NEO_KHZ800);
static Adafruit_NeoPixel strip2(LED_COUNT_2, PIN_LED_STRIP_2, NEO_GRB + NEO_KHZ800);

// Colors as 0xRRGGBB
constexpr uint32_t RED    = 0xFF0000;
constexpr uint32_t ORANGE = 0xFF6400;
constexpr uint32_t YELLOW = 0xFFFF00;
constexpr uint32_t GREEN  = 0x00FF00;
constexpr uint32_t CYAN   = 0x00FFFF;
constexpr uint32_t BLUE   = 0x0000FF;

// Two thirds of full red. With all 35 LEDs lit, this draws about the same current as the
// normal patterns, so the alert does not load the battery more.
constexpr uint32_t ALERT_RED = 0xAA0000;

static bool switchedOn = true;

static void drawStrip1(uint32_t elapsed) {
  strip1.setPixelColor(0 + elapsed / 1500 % 2, RED);
  strip1.setPixelColor(2 + elapsed / 1700 % 2, BLUE);

  // Two cyan dots start in the middle and move apart
  uint8_t cyanStep = elapsed / 120 % 4;
  strip1.setPixelColor(7 - cyanStep, CYAN);
  strip1.setPixelColor(8 + cyanStep, CYAN);

  // Green comet: the head, and three darker LEDs behind it
  static const uint32_t COMET[] = {GREEN, 0x00B400, 0x006400, 0x002800};
  uint8_t head = elapsed / 120 % 6;
  for (uint8_t i = 0; i < 4; i++) {
    uint8_t position = (head + 6 - i) % 6;  // + 6 so that it never goes below 0
    strip1.setPixelColor(12 + position, COMET[i]);
  }

  strip1.fill(YELLOW, 18, 2);
}

static void drawStrip2(uint32_t elapsed) {
  strip2.setPixelColor(0, GREEN);
  strip2.setPixelColor(1, YELLOW);
  strip2.setPixelColor(2, elapsed / 500 % 2 ? RED : 0);

  strip2.setPixelColor(3 + elapsed / 200 % 4, GREEN);

  // Yellow dot that moves back and forth
  static const uint8_t BACK_AND_FORTH[] = {7, 8, 9, 8};
  strip2.setPixelColor(BACK_AND_FORTH[elapsed / 150 % 4], YELLOW);

  strip2.setPixelColor(10, elapsed / 1000 % 2 ? BLUE : 0);

  // Only once after power-on: half a second yellow, half a second orange, then red
  uint32_t startColor = elapsed < 500 ? YELLOW : elapsed < 1000 ? ORANGE : RED;
  strip2.fill(startColor, 11, 2);

  strip2.setPixelColor(13, RED);
  strip2.setPixelColor(14, CYAN);
}

// Sends a strip to the LEDs, but only if something has changed. `shown` is a copy of what
// the LEDs are showing now.
static void showIfChanged(Adafruit_NeoPixel &strip, uint8_t *shown, size_t size) {
  if (memcmp(strip.getPixels(), shown, size) == 0) return;

  memcpy(shown, strip.getPixels(), size);
  strip.show();
}

void ledsBegin() {
  strip1.begin();
  strip2.begin();
  strip1.show();
  strip2.show();
}

void ledsUpdate(bool alert) {
  // The patterns start when loop() calls this for the first time
  static const uint32_t startMs = millis();
  uint32_t elapsed = millis() - startMs;

  strip1.clear();
  strip2.clear();

  if (switchedOn && alert) {
    strip1.fill(ALERT_RED);
    strip2.fill(ALERT_RED);
  }
  else if (switchedOn) {
    drawStrip1(elapsed);
    drawStrip2(elapsed);
  }

  // 3 bytes for each LED: green, red and blue
  static uint8_t shown1[LED_COUNT_1 * 3];
  static uint8_t shown2[LED_COUNT_2 * 3];
  showIfChanged(strip1, shown1, sizeof(shown1));
  showIfChanged(strip2, shown2, sizeof(shown2));
}

void ledsToggle() {
  switchedOn = !switchedOn;
}
