/*
 * alert.cpp - Alert screen with a typing effect
 *
 * How the typing effect works:
 *
 *   currentLine   the line that is being typed
 *   charIndex     how many characters of that line are visible
 *
 * Every 50 ms the text area is cleared, the finished lines are printed in full,
 * and the current line is printed up to charIndex. Then charIndex goes up by
 * one. At the end of a line, typing moves to the next one. After the last line
 * it starts again from the top.
 */

#include "alert.h"
#include "asset_png/lcarssplitframe.h"

static Adafruit_ST7735* tft = nullptr;

// True while the alert is showing
static bool active = false;
// When the alert started, and when the last character was typed, in ms
static uint32_t startTime = 0;
static uint32_t lastUpdate = 0;

// Typing position
static uint8_t currentLine = 0;
static uint8_t charIndex = 0;

// How long the alert lasts, and the time between two characters, in ms
#define ALERT_DURATION 7000
#define CHAR_DELAY 50

// ===== TEXT =====
// Change the warning here. If you add or remove a line, update TOTAL_LINES.
const char* lines[] = {
  "CORE INSTABILITY",
  "POWER LEVEL CRITICAL",
  "INITIATE CONTAINMENT"
};

#define TOTAL_LINES 3

//////////////////////////////////////////////////////////////
// Remembers which display to draw on
void alertInit(Adafruit_ST7735* display)
{
  tft = display;
}

//////////////////////////////////////////////////////////////
// main.ino calls this when touch pad F1F2 is pressed, and plays the alarm sound
void alertStart()
{
  if (!tft) return;

  active = true;
  startTime = millis();
  lastUpdate = 0;

  currentLine = 0;
  charIndex = 0;

  // draw alert background
  tft->drawRGBBitmap(0, 0, lcarssplitframe, 160, 128);

  tft->setTextSize(1);
  tft->setTextColor(ST77XX_GREEN, ST77XX_BLACK);
}

//////////////////////////////////////////////////////////////
// Types the next character when it is due. Returns true while the alert is showing,
// so main.ino can skip the menu and the sensors until it ends.
bool alertRun()
{
  if (!active || !tft) return false;

  uint32_t now = millis();

  // ===== DRAW TEXT =====
  if (now - lastUpdate >= CHAR_DELAY) {
    lastUpdate = now;

    // clear text area only
    tft->fillRect(20, 35, 140, 60, ST77XX_BLACK);

    // The first line is at y = 40, and lines are 15 pixels apart
    int y = 40;

    // completed lines
    for (int i = 0; i < currentLine; i++) {
      tft->setCursor(20, y + i * 15);
      tft->print(lines[i]);
    }

    // current line typing
    tft->setCursor(20, y + currentLine * 15);

    for (int i = 0; i < charIndex; i++) {
      tft->print(lines[currentLine][i]);
    }

    charIndex++;

    // move next line
    // ('\0' marks the end of the text, so this line is finished)
    if (lines[currentLine][charIndex] == '\0') {
      charIndex = 0;
      currentLine++;

      if (currentLine >= TOTAL_LINES) {
        currentLine = 0;  // loop text
      }
    }
  }

  // ===== STOP AFTER TIME =====
  if (now - startTime >= ALERT_DURATION) {
    active = false;
  }

  return active;
}

//////////////////////////////////////////////////////////////
// main.ino uses this to redraw the menu once the alert is over
bool isAlertActive()
{
  return active;
}
