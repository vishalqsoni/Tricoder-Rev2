/*
 * sensor_screen.h - Pressure, altitude and temperature screens
 */

#pragma once

#include "screens.h"

// Shows SCREEN_PRESSURE, SCREEN_ALTITUDE or SCREEN_TEMPERATURE with its first reading
void sensorOpen(Screen screen);

// Shows a new reading when it is time for one. Call it on every pass of loop() while the
// screen is open.
void sensorUpdate();
