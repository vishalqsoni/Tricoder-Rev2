/*
 * menu_screen.cpp - Main menu
 *
 * To add an entry: add a line to MENU below and a name to screens.h. Then tell
 * openScreen() and updateScreen() in Tricorder.ino what to do with the new screen.
 */

#include "menu_screen.h"
#include "config.h"
#include "display.h"
#include "graphics/menu_frame.h"

struct MenuEntry {
  const char *name;
  Screen screen;
};

static const MenuEntry MENU[] = {
#if USE_CAMERA
  {"CAMERA", SCREEN_CAMERA},  // Only in the menu when the camera is switched on in config.h
#endif
  {"SCAN",   SCREEN_SCANNING},
  {"PRESS",  SCREEN_PRESSURE},
  {"ALT",    SCREEN_ALTITUDE},
  {"TEMP",   SCREEN_TEMPERATURE},
  {"BATT",   SCREEN_BATTERY},
  {"FUNNY",  SCREEN_FUNNY}
};
constexpr int8_t MENU_SIZE = sizeof(MENU) / sizeof(MENU[0]);

static int8_t selected = 0;

// Returns the number of the entry that is `step` places away from the selected one. The
// list has no end: after the last entry comes the first.
static int8_t neighbor(int8_t step) {
  return (selected + step + MENU_SIZE) % MENU_SIZE;
}

// Shows the previous entry (small), the selected one (large) and the next one (small)
static void drawEntries() {
  tft.fillRect(40, 10, 110, 110, ST77XX_BLACK);  // Only the text, not the frame around it

  displayText(45, 30, 1, ST77XX_CYAN,   MENU[neighbor(-1)].name);
  displayText(45, 55, 2, ST77XX_YELLOW, MENU[selected].name);
  displayText(45, 90, 1, ST77XX_CYAN,   MENU[neighbor(1)].name);
}

void menuOpen() {
  displayPicture(menu_frame);
  drawEntries();
}

void menuMove(int8_t step) {
  selected = neighbor(step);
  drawEntries();
}

Screen menuSelected() {
  return MENU[selected].screen;
}
