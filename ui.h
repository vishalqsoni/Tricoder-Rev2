/*
 * ui.h - LCARS menu and sensor screens
 *
 * LCARS is the computer interface style seen in Star Trek. Each screen is a
 * full-size LCARS picture (160 x 128 pixels) with live text drawn on top.
 */

#ifndef UI_H
#define UI_H

#include <Adafruit_ST7735.h>

// ===== MENU CONFIG =====
// Number of entries in menuItems (see ui.cpp). Change both together.
#define MENU_SIZE 6

// Menu state, shared with main.ino, which changes it when a touch pad is pressed
extern const char* const menuItems[];
// Number of the highlighted entry, starting at 0
extern int selectedIndex;
// True while a screen is open, false while the menu is showing
extern bool inSubMenu;

// ===== UI FUNCTIONS =====
// Call once in setup(), before the other functions
void ui_init(Adafruit_ST7735 &display);
// Small "A", "OK" and "BACK" hints along the bottom
void drawUIOverlay(uint16_t color = ST77XX_YELLOW);
// Draws the three visible menu entries
void drawMenu();
// Draws the background of the selected screen
void drawSubMenu();
// Updates the live reading. Call on every pass of loop() while a sensor screen is open.
void updateSensorUI();

#endif
