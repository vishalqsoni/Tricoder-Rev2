/*
 * ui.cpp - LCARS menu and sensor screens
 *
 * How the screens avoid flicker:
 *   1. The LCARS picture is drawn once, when a screen opens.
 *   2. After that, only the small area that holds the text is redrawn.
 *   3. A sensor value is redrawn only when the screen has just been opened, or
 *      when the value has changed enough to matter.
 *
 * To add a menu entry, add its name to menuItems, increase MENU_SIZE in ui.h,
 * and handle its number in drawSubMenu() or main.ino.
 */

#include "ui.h"
#include "bme.h"
#include <math.h>

// ===== UI ASSETS =====
#include "asset_png/lcarsframeblank.h"
#include "asset_png/backgraph.h"
#include "asset_png/background.h"
#include "asset_png/lcarsburgerframe.h"

// ===== MENU STATE =====
// Menu entries in order. The position in this list is the value of selectedIndex:
// 0 CAMERA, 1 SCAN, 2 PRESS, 3 ALT, 4 TEMP, 5 BATT.
const char* const menuItems[] = {
  "CAMERA",
  "SCAN",
  "PRESS",
  "ALT",
  "TEMP",
  "BATT"
};

int selectedIndex = 0;
bool inSubMenu = false;

// ===== INTERNAL REFERENCE =====
// Display used by every function in this file. Set by ui_init().
static Adafruit_ST7735* _tft = nullptr;

// True when a screen has just been opened. Its value must then be drawn even if it
// is the same as on the last visit, because the background has covered it.
static bool screenJustOpened = false;

void ui_init(Adafruit_ST7735 &display) {
  _tft = &display;
}

//////////////////////////////////////////////////////////////
// ================= ALT UI OVERLAY ========================//
//////////////////////////////////////////////////////////////
// Touch pad hints along the bottom of the pressure and altitude screens
void drawUIOverlay(uint16_t color) {

  if (!_tft) return;

  _tft->setFont(NULL);
  _tft->setTextSize(1);
  _tft->setTextColor(color, ST77XX_BLACK);

  _tft->setCursor(11, 117);
  _tft->print("A");

  _tft->setCursor(76, 117);
  _tft->print("OK");

  _tft->setCursor(126, 117);
  _tft->print("BACK");
}

//////////////////////////////////////////////////////////////
// ================= MENU ================================//
//////////////////////////////////////////////////////////////
// Shows three entries: the previous one (small), the selected one (large) and the
// next one (small). main.ino draws the LCARS frame first.
void drawMenu() {

  if (!_tft) return;

  // Clear only the text area, so the LCARS frame around it is left alone
  _tft->fillRect(40, 10, 110, 110, ST77XX_BLACK);

  _tft->setFont(NULL);
  _tft->setTextColor(ST77XX_CYAN, ST77XX_BLACK);

  // % MENU_SIZE makes the list wrap around: after the last entry comes the first
  int prev = (selectedIndex - 1 + MENU_SIZE) % MENU_SIZE;
  int next = (selectedIndex + 1) % MENU_SIZE;

  // Previous entry
  _tft->setTextSize(1);
  _tft->setCursor(45, 30);
  _tft->print(menuItems[prev]);

  // Selected entry
  _tft->setTextColor(ST77XX_YELLOW, ST77XX_BLACK);
  _tft->setTextSize(2);
  _tft->setCursor(45, 55);
  _tft->print(menuItems[selectedIndex]);
  

 
  // Next entry
  _tft->setTextColor(ST77XX_CYAN, ST77XX_BLACK);
  _tft->setTextSize(1);
  _tft->setCursor(45, 90);
  _tft->print(menuItems[next]);
}

//////////////////////////////////////////////////////////////
// ================= SUBMENU ==============================//
//////////////////////////////////////////////////////////////
// Draws the background of the selected screen. SCAN and BATT are drawn elsewhere
// (scanning_run.cpp and main.ino). CAMERA has no screen yet, so it stays black.
void drawSubMenu() {

  if (!_tft) return;

  _tft->fillScreen(ST77XX_BLACK);
  screenJustOpened = true;

  if (selectedIndex == 2) {
    // Pressure: yellow graph grid
    _tft->drawRGBBitmap(0, 0, backgraph, 160, 128);
    drawUIOverlay(ST77XX_YELLOW);
  }
  else if (selectedIndex == 3) {
    // Altitude: LCARS bars at the top and bottom
    _tft->drawRGBBitmap(0, 0, lcarsburgerframe, 160, 128);
    drawUIOverlay(ST77XX_YELLOW);
  }
  else if (selectedIndex == 4) {
    // Temperature: gauge artwork
    _tft->drawRGBBitmap(0, 0, background, 160, 128);
  }
}

//////////////////////////////////////////////////////////////
// ================= SENSOR UI ============================//
//////////////////////////////////////////////////////////////
// Shows the live pressure, altitude or temperature
void updateSensorUI() {

  if (!_tft) return;

  // Last value shown on each screen. They start at an impossible value, so the
  // first reading is always drawn.
  static float lastPressure = -9999;
  static float lastAlt = -9999;
  static float lastTemp = -9999;

  // Pick the reading, and the last value that belongs to it, for the open screen
  float value;
  float* lastPtr;

  if (selectedIndex == 2) {
    value = bme_getPressure();
    lastPtr = &lastPressure;
  }
  else if (selectedIndex == 3) {
    value = bme_getAltitude();
    lastPtr = &lastAlt;
  }
  else if (selectedIndex == 4) {
    value = bme_getTemperature();
    lastPtr = &lastTemp;
  }
  else return;

  // update only if changed → no flicker
  // 0.2 is the smallest change that is redrawn (hPa, m or degrees C)
  if (!screenJustOpened && fabs(value - *lastPtr) < 0.2) return;
  screenJustOpened = false;
  *lastPtr = value;

  // Clear the old number, then print the new one with its unit
  _tft->fillRect(30, 50, 120, 30, ST77XX_BLACK);

  _tft->setTextSize(2);
  _tft->setTextColor(ST77XX_GREEN, ST77XX_BLACK);
  _tft->setCursor(30, 50);

  if (selectedIndex == 2) {
    _tft->print(value, 1);
    _tft->print(" hPa");
  }
  else if (selectedIndex == 3) {
    _tft->print(value, 1);
    _tft->print(" m");
  }
  else {
    _tft->print(value, 1);
    _tft->print(" C");
  }
}
