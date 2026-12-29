/*
 * display.h - The TFT display (ST7735, 160 x 128 pixels)
 */

#pragma once

#include <Adafruit_ST7735.h>

// The display itself, for everything the two helpers below do not cover
extern Adafruit_ST7735 tft;

// Starts the display. Call it once in setup().
void displayBegin();

// Shows a full-screen picture from the graphics folder
void displayPicture(const uint16_t *picture);

// Writes text on a black background. x and y are the top left corner of the first letter.
// A letter is 6 x 8 pixels at size 1 and 12 x 16 pixels at size 2.
void displayText(int16_t x, int16_t y, uint8_t size, uint16_t color, const char *text);
