/*
 * scanning_screen.cpp - Scanning animation
 *
 * Works like a slide show: 15 full-screen pictures, one after another, until the time is
 * up. The pictures are listed in graphics/scanning_pictures.h.
 */

#include "scanning_screen.h"
#include "config.h"
#include "display.h"
#include "graphics/scanning_pictures.h"

constexpr uint8_t PICTURE_COUNT = sizeof(SCANNING_PICTURES) / sizeof(SCANNING_PICTURES[0]);

static uint32_t startMs;
static uint8_t shownPicture;

void scanningOpen() {
  startMs = millis();
  shownPicture = 0;
  displayPicture(SCANNING_PICTURES[0]);
}

const uint16_t *scanningFirstPicture() {
  return SCANNING_PICTURES[0];
}

bool scanningUpdate() {
  uint32_t elapsed = millis() - startMs;
  if (elapsed >= SCANNING_DURATION_MS) return false;

  // The clock says which picture it is time for. After the last one comes the first.
  uint8_t picture = elapsed / SCANNING_PICTURE_MS % PICTURE_COUNT;
  if (picture != shownPicture) {
    shownPicture = picture;
    displayPicture(SCANNING_PICTURES[picture]);
  }
  return true;
}
