/*
 * scanning_run.h - Scanning animation
 *
 * Plays 15 full-screen pictures in a loop for 16 seconds.
 *
 *   scanningInit()       call once in setup()
 *   scanningStart()      starts from the first picture
 *   scanningRun()        call on every pass of loop(), true while it is playing
 *   isScanningActive()   true while it is playing
 */

#ifndef SCANNING_RUN_H
#define SCANNING_RUN_H

#include <Adafruit_ST7735.h>

void scanningInit(Adafruit_ST7735* display);
void scanningStart();
bool scanningRun();
bool isScanningActive();

#endif