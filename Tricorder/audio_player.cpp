/*
 * audio.cpp - Talks to the JQ6500 MP3 module
 *
 * See audio.h for the list of tracks.
 */

#include "audio.h"

// Keeps the UART and the pin numbers. Nothing is sent until begin() is called.
Audio::Audio(HardwareSerial &serial, int rx, int tx)
  : mySerial(serial), mp3(serial) {
  rxPin = rx;
  txPin = tx;
}

// Opens the serial line, restarts the module, then sets the volume and play mode.
void Audio::begin() {
  // 9600 baud, 8 data bits, no parity, 1 stop bit: the JQ6500 default
  mySerial.begin(9600, SERIAL_8N1, rxPin, txPin);

  // Give the module time to power up, then restart it so it is in a known state
  delay(1000);
  mp3.reset();
  delay(500);

  mp3.setVolume(30);  // 🔊 Max volume
  // Play the chosen track once, then stop
  mp3.setLoopMode(MP3_LOOP_ONE_STOP); // 🔥 Important
}

// ===== PRIVATE =====
// Starts a track by its number. It does not wait for the sound to end.
void Audio::playTrack(uint8_t track) {
  mp3.playFileByIndexNumber(track);
}

// ===== AUDIO FUNCTIONS =====
// One named function per sound, so the rest of the code never needs track numbers.
// To add a sound, copy it to the module as track 6, then add a function here and
// in audio.h.

// Alert mode (about 1.4 s)
void Audio::playAlarm() {
  playTrack(1);
}

// Touch pad click (about 0.6 s)
void Audio::playClick() {
  playTrack(2);
}

// Funny clip (about 19 s). Ready to use, but main.ino does not call it yet.
void Audio::playFunny() {
  playTrack(3);
}

// Scanning mode (about 15 s)
void Audio::playScanning() {
  playTrack(4);
}

// Startup sound (about 17 s). It keeps playing after the startup animation ends.
void Audio::playStartup() {
  playTrack(5);
}

// Values above 30 are limited to 30, the loudest setting.
void Audio::setVolume(uint8_t vol) {
  if (vol > 30) vol = 30;
  mp3.setVolume(vol);
}
