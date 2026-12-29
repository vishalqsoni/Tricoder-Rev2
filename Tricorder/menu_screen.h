/*
 * menu_screen.h - Main menu
 *
 * The screens look like LCARS, the computer interface from Star Trek.
 */

#pragma once

#include "screens.h"
#include <stdint.h>

// Shows the menu
void menuOpen();

// Moves the selection: 1 for the next entry, -1 for the previous one
void menuMove(int8_t step);

// Returns the screen that belongs to the selected entry
Screen menuSelected();
