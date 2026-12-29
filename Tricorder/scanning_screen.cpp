/*
 * scanning_run.cpp - Scanning animation
 *
 * Works like a flip book. Every 40 ms the next picture is drawn over the old
 * one, which is about 25 pictures per second. After the last picture it starts
 * again. It ends after 16 seconds, just after the scanning sound (about 15 s).
 *
 * The pictures are listed in scanning_frames.h.
 */

#include "scanning_run.h"
#include "scanning_frames.h"

static Adafruit_ST7735* tft = nullptr;

// True while the animation is playing
static bool active = false;
// When it started, and when the last picture was drawn, in ms
static uint32_t startTime = 0;
static uint32_t lastFrameTime = 0;
// Picture to draw next
static uint8_t frameIndex = 0;

// 🔥 Increased delay (important optimization)
// Time per picture, and total time, in ms. A lower FRAME_DELAY plays faster but
// leaves less time for the rest of loop().
#define FRAME_DELAY 40
#define SCAN_DURATION 16000

// Remembers which display to draw on
void scanningInit(Adafruit_ST7735* display)
{
  tft = display;
}

// main.ino calls this when SCAN is selected, and plays the scanning sound
void scanningStart()
{
  if (!tft) return;

  active = true;
  startTime = millis();
  lastFrameTime = 0;
  frameIndex = 0;
}

// Draws the next picture when it is due. Returns true while playing, so main.ino
// can skip the menu and the sensors until it ends.
bool scanningRun()
{
  if (!active || !tft) return false;

  uint32_t now = millis();

  if (now - lastFrameTime >= FRAME_DELAY) {
    lastFrameTime = now;

    // FULL SCREEN DRAW
    tft->drawRGBBitmap(
      0,
      0,
      scanningFrames[frameIndex],
      SCAN_WIDTH,
      SCAN_HEIGHT
    );

    // Next picture, or back to the first one after the last
    frameIndex++;
    if (frameIndex >= SCAN_FRAME_COUNT) frameIndex = 0;
  }

  // Stop when the total time is over
  if (now - startTime >= SCAN_DURATION) {
    active = false;
  }

  return active;
}

// main.ino uses this to redraw the menu once the animation is over
bool isScanningActive()
{
  return active;
}