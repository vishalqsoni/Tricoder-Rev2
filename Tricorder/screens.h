/*
 * screens.h - Names of all the screens
 *
 * Only one screen is open at a time. Tricorder.ino keeps track of which one.
 */

#pragma once

enum Screen {
  SCREEN_MENU,
  SCREEN_CAMERA,
  SCREEN_SCANNING,
  SCREEN_PRESSURE,
  SCREEN_ALTITUDE,
  SCREEN_TEMPERATURE,
  SCREEN_BATTERY,
  SCREEN_FUNNY,
  SCREEN_ALERT
};
