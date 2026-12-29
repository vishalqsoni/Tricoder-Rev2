/*
 * funny_screen.cpp - FUNNY: a joke screen with a starship and a Star Trek audio clip
 *
 * The picture is the first one of the scanning animation. The clip is track 3 on the
 * JQ6500 (Data talks.wav, 19 s). BIO or GEO go back to the menu, like on every screen.
 */

#include "funny_screen.h"
#include "display.h"
#include "scanning_screen.h"

void funnyOpen() {
  displayPicture(scanningFirstPicture());
}
