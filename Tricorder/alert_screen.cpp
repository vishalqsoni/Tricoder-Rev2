/*
 * alert_screen.cpp - Alert that types a warning, letter by letter
 *
 * When the whole message has been typed, it stays for a moment and then starts again,
 * until the time is up.
 */

#include "alert_screen.h"
#include "config.h"
#include "display.h"
#include "graphics/split_frame.h"

// The message. Up to 4 lines of 23 letters fit on the screen.
static const char *const MESSAGE[] = {
  "CORE INSTABILITY",
  "POWER LEVEL CRITICAL",
  "INITIATE CONTAINMENT"
};
constexpr uint8_t LINE_COUNT = sizeof(MESSAGE) / sizeof(MESSAGE[0]);

// Position of the first letter, and the distance to the next letter and the next line
constexpr int16_t TEXT_X = 20;
constexpr int16_t TEXT_Y = 40;
constexpr int16_t LETTER_WIDTH = 6;
constexpr int16_t LINE_HEIGHT = 15;

static uint32_t startMs;     // When the alert started
static uint32_t lastStepMs;  // When the last letter was typed
static uint8_t line;         // Line and letter that come next
static uint8_t letter;

// Clears the text and goes back to the first letter
static void restartMessage() {
  tft.fillRect(20, 35, 140, 60, ST77XX_BLACK);
  line = 0;
  letter = 0;
}

void alertOpen() {
  displayPicture(split_frame);
  restartMessage();
  startMs = millis();
  lastStepMs = startMs;
}

bool alertUpdate() {
  uint32_t now = millis();
  if (now - startMs >= ALERT_DURATION_MS) return false;

  bool messageComplete = (line == LINE_COUNT);
  uint32_t waitMs = messageComplete ? ALERT_HOLD_MS : ALERT_LETTER_MS;
  if (now - lastStepMs < waitMs) return true;
  lastStepMs = now;

  if (messageComplete) {
    restartMessage();
    return true;
  }

  // Type one letter
  char text[2] = {MESSAGE[line][letter], '\0'};
  displayText(TEXT_X + letter * LETTER_WIDTH, TEXT_Y + line * LINE_HEIGHT, 1, ST77XX_GREEN, text);
  letter++;

  // '\0' marks the end of a line
  if (MESSAGE[line][letter] == '\0') {
    line++;
    letter = 0;
  }
  return true;
}
