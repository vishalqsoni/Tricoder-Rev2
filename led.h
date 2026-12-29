/*
 * led.h - LED animations
 *
 * 35 WS2812B LEDs on two strips:
 *
 *   Strip 1   20 LEDs   GPIO 8
 *   Strip 2   15 LEDs   GPIO 1
 *
 * Call led_init() once in setup() and led_run() on every pass of loop().
 * There is no delay() in this module. Each effect has its own timer, so the
 * LEDs keep moving while the screen, touch pads and sensors are working.
 */

#ifndef LED_H
#define LED_H

#include <stdint.h>

// ===== INIT =====
// Starts both strips with all LEDs off
void led_init();

// ===== MAIN LOOP =====
// Moves every effect that is due and updates the LEDs
void led_run();

// ===== CONTROL =====
// Turns the animations on or off (touch pad E). Off also clears the LEDs.
void led_setEnabled(bool state);
// True while the animations are on
bool led_isEnabled();

// ===== MODES =====
// Sets all 35 LEDs to red. Ready for alert mode, but main.ino does not call it yet.
void led_alert();

// ===== OFF =====
// Turns every LED off
void led_off();

#endif