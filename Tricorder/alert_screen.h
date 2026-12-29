/*
 * alert.h - Alert screen
 *
 * Types three warning lines on an LCARS frame, one character at a time. It runs
 * for 7 seconds, then the menu comes back.
 *
 *   alertInit()       call once in setup()
 *   alertStart()      draws the frame and starts typing
 *   alertRun()        call on every pass of loop(), true while the alert is showing
 *   isAlertActive()   true while the alert is showing
 */

#ifndef ALERT_H
#define ALERT_H

#include <Adafruit_ST7735.h>

void alertInit(Adafruit_ST7735* display);
void alertStart();
bool alertRun();
bool isAlertActive();

#endif
