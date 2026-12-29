/*
 * startup.cpp - Startup animation
 *
 *   1. Section 31 splash screen for 2.4 s
 *   2. 31 pictures, 100 ms each (about 3 s)
 *
 * main.ino plays the startup sound just before this, so sound and picture begin
 * together. The sound is longer (about 17 s) and goes on after the menu opens.
 *
 * This is the only animation that uses delay(). That is fine here, because
 * nothing else has to run while the device starts.
 *
 * main.ino includes this .cpp file directly, because the Arduino IDE does not
 * compile .cpp files in subfolders by itself (except in src/).
 */

#include "startup.h"

#include "startup/gif_frames.h"
#include "startup/gif_frames.cpp"

#include "startup/sektion.h"

// Time each picture stays on the screen, in ms
#define FRAME_DELAY 100

void startup(Adafruit_ST7735 &tft)
{

// Splash screen
tft.drawRGBBitmap(0, 0, Sektion31sq, 160, 128);

delay(2400);

// Startup pictures, one after another
for(int i = 0; i < gifFrameCount; i++)
{

tft.drawRGBBitmap(0, 0, gifFrames[i], 160, 128);

delay(FRAME_DELAY);

}

}
