/*
 * led_animations.h - Light patterns
 *
 * 35 WS2812B LEDs on two strips: 20 on strip 1 and 15 on strip 2.
 */

#pragma once

// Starts both strips with all LEDs off. Call it once in setup().
void ledsBegin();

// Moves the light patterns. Call it on every pass of loop(). During an alert, all LEDs
// are red.
void ledsUpdate(bool alert);

// Switches the LEDs off, or on again
void ledsToggle();
