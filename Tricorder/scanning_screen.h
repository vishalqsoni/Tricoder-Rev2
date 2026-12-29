/*
 * scanning_screen.h - Scanning animation
 */

#pragma once

// Starts the animation from the first picture
void scanningOpen();

// Shows the next picture when it is time for it. Returns false when the animation is over.
bool scanningUpdate();
