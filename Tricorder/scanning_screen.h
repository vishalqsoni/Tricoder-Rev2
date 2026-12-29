/*
 * scanning_screen.h - Scanning animation
 */

#pragma once

#include <stdint.h>

// Starts the animation from the first picture
void scanningOpen();

// Shows the next picture when it is time for it. Returns false when the animation is over.
bool scanningUpdate();

// The first scan picture, the starship. The FUNNY screen shows it too.
const uint16_t *scanningFirstPicture();
