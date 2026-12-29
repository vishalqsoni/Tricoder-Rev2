/*
 * battery_screen.h - Battery screen: voltage, current, power and charge
 */

#pragma once

// Shows the screen with its first reading
void batteryOpen();

// Shows a new reading when it is time for one. Call it on every pass of loop() while the
// screen is open.
void batteryUpdate();
