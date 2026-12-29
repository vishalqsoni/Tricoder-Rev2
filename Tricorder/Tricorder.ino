/*
 * Tricorder.ino - Firmware of the Star Trek Tricorder, Rev 3
 *
 * Board: Seeed Studio XIAO ESP32S3 Sense. Open this file in the Arduino IDE.
 *
 * This file only decides which screen is open and what a touch pad does. Every part of
 * the Tricorder has its own .h and .cpp file:
 *
 *   config.h             pins, addresses and times
 *   screens.h            names of all the screens
 *
 *   display              the TFT display
 *   touch_pads           the six touch pads
 *   audio_player         the sounds
 *   led_animations       the light patterns
 *   environment_sensor   temperature, pressure and altitude
 *   power_monitor        voltage, current and power
 *
 *   startup_screen       splash screen and startup animation
 *   menu_screen          main menu
 *   sensor_screen        pressure, altitude and temperature
 *   battery_screen       battery
 *   funny_screen         FUNNY: starship and a Star Trek audio clip
 *   scanning_screen      scanning animation
 *   alert_screen         alert
 *   camera_screen        camera (not finished yet, see config.h)
 */

#include <Wire.h>

#include "config.h"
#include "screens.h"

#include "audio_player.h"
#include "display.h"
#include "environment_sensor.h"
#include "led_animations.h"
#include "power_monitor.h"
#include "touch_pads.h"

#include "alert_screen.h"
#include "battery_screen.h"
#include "camera_screen.h"
#include "funny_screen.h"
#include "menu_screen.h"
#include "scanning_screen.h"
#include "sensor_screen.h"
#include "startup_screen.h"

// The screen that is open now
Screen currentScreen = SCREEN_MENU;

void setup() {
  Serial.begin(115200);
  Wire.begin(PIN_I2C_SDA, PIN_I2C_SCL);

  displayBegin();
  ledsBegin();
  touchPadsBegin();
  environmentBegin();
  powerBegin();
  audioBegin();

  audioPlay(SOUND_STARTUP);
  startupPlay();
  openScreen(SCREEN_MENU);
}

void loop() {
  ledsUpdate(currentScreen == SCREEN_ALERT);

  // The scan and the alert end by themselves. The menu comes back after them.
  bool finished = !updateScreen();
  if (finished) openScreen(SCREEN_MENU);

  // A scan or an alert cannot be interrupted, so the touch pads are not read during one
  if (currentScreen != SCREEN_SCANNING && currentScreen != SCREEN_ALERT) {
    handleTouch(touchPadsRead());
  }

  delay(1);  // A short rest for the processor on every pass saves battery
}

// Draws a screen and makes it the current one
void openScreen(Screen screen) {
  if (currentScreen == SCREEN_CAMERA) cameraClose();
  currentScreen = screen;

  switch (screen) {
    case SCREEN_MENU:     menuOpen();     break;
    case SCREEN_SCANNING: scanningOpen(); break;
    case SCREEN_ALERT:    alertOpen();    break;
    case SCREEN_BATTERY:  batteryOpen();  break;
    case SCREEN_CAMERA:   cameraOpen();   break;
    case SCREEN_FUNNY:    funnyOpen();    break;

    case SCREEN_PRESSURE:
    case SCREEN_ALTITUDE:
    case SCREEN_TEMPERATURE:
      sensorOpen(screen);
      break;
  }
}

// Lets the current screen show something new. Returns false when the screen has finished
// and should be closed.
bool updateScreen() {
  switch (currentScreen) {
    case SCREEN_MENU:     return true;  // Changes only when a pad is touched
    case SCREEN_SCANNING: return scanningUpdate();
    case SCREEN_ALERT:    return alertUpdate();
    case SCREEN_BATTERY:  batteryUpdate(); return true;
    case SCREEN_CAMERA:   cameraUpdate();  return true;
    case SCREEN_FUNNY:    return true;  // A still picture; the clip plays by itself

    case SCREEN_PRESSURE:
    case SCREEN_ALTITUDE:
    case SCREEN_TEMPERATURE:
      sensorUpdate();
      return true;
  }
  return true;
}

// Does what the touched pad is for, and plays one sound
void handleTouch(TouchPad pad) {
  if (pad == PAD_NONE) return;

  Sound sound = SOUND_CLICK;

  if (pad == PAD_ALERT) {
    openScreen(SCREEN_ALERT);
    sound = SOUND_ALARM;
  }
  else if (pad == PAD_LEDS) {
    ledsToggle();
  }
  else if (currentScreen != SCREEN_MENU) {
    // On every other screen, both arrow pads go back to the menu
    if (pad == PAD_UP || pad == PAD_DOWN) openScreen(SCREEN_MENU);
  }
  else if (pad == PAD_UP) {
    menuMove(-1);
  }
  else if (pad == PAD_DOWN) {
    menuMove(1);
  }
  else if (pad == PAD_SELECT) {
    openScreen(menuSelected());
    if (currentScreen == SCREEN_SCANNING) sound = SOUND_SCANNING;
    if (currentScreen == SCREEN_FUNNY)    sound = SOUND_FUNNY;
  }

  audioPlay(sound);
}
