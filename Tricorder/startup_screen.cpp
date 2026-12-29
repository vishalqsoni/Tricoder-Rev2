/*
 * startup_screen.cpp - Splash screen and startup animation
 *
 * This is the only animation that uses delay(). That is fine here, because nothing else
 * has to run while the Tricorder starts.
 */

#include "startup_screen.h"
#include "config.h"
#include "display.h"
#include "graphics/splash_screen.h"
#include "graphics/startup_pictures.h"

void startupPlay() {
  displayPicture(splash_screen);
  delay(SPLASH_MS);

  for (const uint16_t *picture : STARTUP_PICTURES) {
    displayPicture(picture);
    delay(STARTUP_PICTURE_MS);
  }
}
