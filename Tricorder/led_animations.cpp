/*
 * led.cpp - LED animations
 *
 * How it works
 * ------------
 * Every moving effect follows the same pattern:
 *
 *   if (now - lastTime >= interval) {   // is it time to move?
 *     lastTime = now;                   // remember when it moved
 *     position = nextPosition;          // move one step
 *   }
 *   strip.setPixelColor(position, color);
 *
 * led_run() clears both strips in memory, draws every effect, and then sends
 * the result to the LEDs once with show().
 *
 * LED map (pixel numbers start at 0)
 * ----------------------------------
 *   Strip 1   0-1     red dot jumps between two LEDs every 1.5 s
 *             2-3     blue dot jumps between two LEDs every 1.7 s
 *             4-7     cyan dot runs from 7 down to 4, 120 ms per step
 *             8-11    cyan dot runs from 8 up to 11, same timer
 *             12-17   green comet with a fading tail, 120 ms per step
 *             18-19   yellow, always on
 *
 *   Strip 2   0       green, always on
 *             1       yellow, always on
 *             2       red blink, 0.5 s on and 0.5 s off
 *             3-6     green dot runs from 3 to 6, 200 ms per step
 *             7-9     yellow dot bounces back and forth, 150 ms per step
 *             10      blue blink, 1 s on and 1 s off
 *             11-12   startup sequence: yellow, orange, then stays red
 *             13      red, always on
 *             14      cyan, always on
 */

#include "led.h"
#include <Adafruit_NeoPixel.h>

// ESP32 pin and number of LEDs for each strip
#define PIN_1   8
#define PIN_2   1

#define COUNT_1 20
#define COUNT_2 15

// WS2812B LEDs expect the colors in green, red, blue order, sent at 800 kHz
Adafruit_NeoPixel strip1(COUNT_1, PIN_1, NEO_GRB + NEO_KHZ800);
Adafruit_NeoPixel strip2(COUNT_2, PIN_2, NEO_GRB + NEO_KHZ800);

// ===== GLOBAL STATE =====
// False when the user has switched the LEDs off with touch pad E
static bool ledEnabled = true;

// ===== COLORS =====
// Filled in once by led_init(), so they are not worked out again on every pass
uint32_t RED, GREEN, BLUE, YELLOW, CYAN, ORANGE;
// Three darker greens for the tail of the comet
uint32_t G1, G2, G3;

// ===== TIMERS =====
// Time of the last step of each effect, in ms
uint32_t tRed, tBlue, tCyan, tGreen, tBlink1, tBlinkFast, tChaseA, tChaseB, tSeq;

// ===== POSITIONS =====
// Current pixel of each moving effect. The names count the LEDs from 1 to 35
// across both strips: pos12 is LEDs 1-2 (strip 1, pixels 0-1), and pos2427 is
// LEDs 24-27 (strip 2, pixels 3-6).
uint8_t pos12 = 0, pos34 = 2, pos58 = 7, pos912 = 8, pos1318 = 12;
// dir2830 is the direction of the bouncing dot. It is unsigned, so -1 is stored
// as 255. Adding 255 to an 8-bit number gives the same result as subtracting 1.
uint8_t pos2427 = 3, pos2830 = 7, dir2830 = 1;

// ===== STATES =====
// On or off state of the slow and the fast blink
bool blink1 = 0, fastBlink = 0;
// Step of the startup sequence: 0 off, 1 yellow, 2 orange, 3 red (stays red)
uint8_t seqState = 0;

//////////////////////////////////////////////////////////////
// ================= INIT =================================//
//////////////////////////////////////////////////////////////

// Call once in setup()
void led_init() {

  strip1.begin();
  strip2.begin();

  // Pre-calc colors
  RED    = strip1.Color(255,0,0);
  GREEN  = strip1.Color(0,255,0);
  BLUE   = strip1.Color(0,0,255);
  YELLOW = strip1.Color(255,255,0);
  CYAN   = strip1.Color(0,255,255);
  ORANGE = strip1.Color(255,100,0);

  G1 = strip1.Color(0,180,0);
  G2 = strip1.Color(0,100,0);
  G3 = strip1.Color(0,40,0);

  strip1.show();
  strip2.show();
}

//////////////////////////////////////////////////////////////
// ================= ENABLE CONTROL ========================//
//////////////////////////////////////////////////////////////

// main.ino calls this when touch pad E is pressed
void led_setEnabled(bool state) {

  ledEnabled = state;

  if (!ledEnabled) {
    led_off();   // immediately turn OFF
  }
}

// main.ino checks this before it calls led_run()
bool led_isEnabled() {
  return ledEnabled;
}

//////////////////////////////////////////////////////////////
// ================= MAIN RUN ==============================//
//////////////////////////////////////////////////////////////

// Call on every pass of loop(). It never waits, so it returns quickly.
void led_run() {

  // 🔥 DO NOTHING IF DISABLED
  if (!ledEnabled) return;

  uint32_t now = millis();

  // Start from black in memory. The LEDs do not change until show() at the end.
  strip1.clear();
  strip2.clear();

  // ===== STRIP 1 =====

  // Red dot: ^= 1 flips the position between 0 and 1
  if (now - tRed >= 1500) { tRed = now; pos12 ^= 1; }
  strip1.setPixelColor(pos12, RED);

  // Blue dot: same idea, between pixels 2 and 3
  if (now - tBlue >= 1700) { tBlue = now; pos34 = (pos34 == 2) ? 3 : 2; }
  strip1.setPixelColor(pos34, BLUE);

  // Two cyan dots start in the middle and move outwards: 7 to 4, and 8 to 11
  if (now - tCyan >= 120) {
    tCyan = now;
    pos58 = (pos58 <= 4) ? 7 : pos58 - 1;
    pos912 = (pos912 >= 11) ? 8 : pos912 + 1;
  }
  strip1.setPixelColor(pos58, CYAN);
  strip1.setPixelColor(pos912, CYAN);

  // Green comet: the head runs from 12 to 17, then starts again
  if (now - tGreen >= 120) {
    tGreen = now;
    pos1318 = (pos1318 >= 17) ? 12 : pos1318 + 1;
  }

  // d is how many steps a pixel is behind the head. 0 is the head (brightest),
  // 1 to 3 are the fading tail, and the rest stay off. "+ 6" wraps the tail
  // around when the head has just started again.
  for (uint8_t i = 12; i <= 17; i++) {
    uint8_t d = (pos1318 >= i) ? (pos1318 - i) : (pos1318 + 6 - i);

    if (d == 0) strip1.setPixelColor(i, GREEN);
    else if (d == 1) strip1.setPixelColor(i, G1);
    else if (d == 2) strip1.setPixelColor(i, G2);
    else if (d == 3) strip1.setPixelColor(i, G3);
  }

  // Two yellow LEDs, always on
  strip1.setPixelColor(18, YELLOW);
  strip1.setPixelColor(19, YELLOW);

  // ===== STRIP 2 =====

  // Timers for the slow blink (1 s) and the fast blink (0.5 s)
  if (now - tBlink1 >= 1000) { tBlink1 = now; blink1 ^= 1; }
  if (now - tBlinkFast >= 500) { tBlinkFast = now; fastBlink ^= 1; }

  // Green and yellow status LEDs, always on
  strip2.setPixelColor(0, GREEN);
  strip2.setPixelColor(1, YELLOW);

  // Fast red blink
  if (fastBlink) strip2.setPixelColor(2, RED);

  // Green dot runs from pixel 3 to 6, then starts again
  if (now - tChaseA >= 200) {
    tChaseA = now;
    pos2427 = (pos2427 >= 6) ? 3 : pos2427 + 1;
  }
  strip2.setPixelColor(pos2427, GREEN);

  // Yellow dot bounces between pixels 7 and 9. The direction flips at each end.
  if (now - tChaseB >= 150) {
    tChaseB = now;
    pos2830 += dir2830;
    if (pos2830 >= 9 || pos2830 <= 7) dir2830 = -dir2830;
  }
  strip2.setPixelColor(pos2830, YELLOW);

  // Slow blue blink
  if (blink1) strip2.setPixelColor(10, BLUE);

  // Startup sequence: one step every 0.5 s. It stops at step 3, so it plays only
  // once after power-on.
  if (now - tSeq >= 500) {
    tSeq = now;
    if (seqState < 3) seqState++;
  }

  // Color of the current step
  uint32_t seqColor = (seqState == 1) ? YELLOW :
                      (seqState == 2) ? ORANGE : RED;

  // Step 0 draws nothing
  if (seqState) {
    strip2.setPixelColor(11, seqColor);
    strip2.setPixelColor(12, seqColor);
  }

  // Red and cyan LEDs, always on
  strip2.setPixelColor(13, RED);
  strip2.setPixelColor(14, CYAN);

  // Send everything to the LEDs in one go
  strip1.show();
  strip2.show();
}

//////////////////////////////////////////////////////////////
// ================= ALERT ================================//
//////////////////////////////////////////////////////////////

// Fills both strips with red. main.ino calls this instead of led_run() while the
// alert is showing. If the LEDs are switched off with pad E, they stay off.
void led_alert() {

  // 170 of 255 instead of full red: with all 35 LEDs lit, this draws about the
  // same current as the normal animations, so the battery is not loaded more.
  uint32_t alertRed = strip1.Color(170, 0, 0);

  for (uint8_t i = 0; i < COUNT_1; i++) strip1.setPixelColor(i, alertRed);
  for (uint8_t i = 0; i < COUNT_2; i++) strip2.setPixelColor(i, alertRed);

  strip1.show();
  strip2.show();
}

//////////////////////////////////////////////////////////////
// ================= OFF =================================//
//////////////////////////////////////////////////////////////

// Clears both strips and updates the LEDs at once
void led_off() {

  strip1.clear();
  strip2.clear();

  strip1.show();
  strip2.show();
}