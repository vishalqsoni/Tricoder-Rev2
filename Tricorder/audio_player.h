/*
 * audio_player.h - Sounds
 *
 * The sounds are stored on a JQ6500 module, not on the ESP32. The ESP32 only sends "play
 * track 4" over a serial line, and the module plays it by itself. That is why the lights
 * and the screen keep moving while a sound plays.
 *
 * The track number is the order in which the files were copied to the module, so copy
 * them in the order of the list below. The files are in "assets_raw/JQ6500 Audio ".
 */

#pragma once

#include <Arduino.h>

enum Sound : uint8_t {
  SOUND_ALARM    = 1,  // alarm.wav        (1.4 s)
  SOUND_CLICK    = 2,  // clicking.wav     (0.6 s)
  SOUND_FUNNY    = 3,  // Data talks.wav   (19 s), not used yet
  SOUND_SCANNING = 4,  // scanning.wav     (15 s)
  SOUND_STARTUP  = 5   // startup.wav      (17 s)
};

// Starts the module. Takes about three seconds. Call it once in setup().
void audioBegin();

// Plays a sound once. Returns at once. A new sound replaces the one that is playing.
void audioPlay(Sound sound);
