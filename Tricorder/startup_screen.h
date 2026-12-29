/*
 * startup.h - Startup animation
 *
 * startup() shows the Section 31 splash screen, then plays the startup pictures.
 * It takes about 5.5 seconds. main.ino calls it once, from setup().
 */

#ifndef STARTUP_H
#define STARTUP_H

#include <Adafruit_ST7735.h>

void startup(Adafruit_ST7735 &tft);

#endif
