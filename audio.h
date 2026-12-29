/*
 * audio.h - Sound effects
 *
 * The sounds are stored on a JQ6500 MP3 module, not on the ESP32. The ESP32
 * only sends "play track N" over a serial line, and the module plays it by
 * itself. That is why sound and animation can run at the same time.
 *
 * Track numbers follow the order in which the files were copied to the module,
 * so copy them in this order:
 *
 *   Track  File             Played when
 *   1      alarm.wav        alert mode starts
 *   2      clicking.wav     any touch pad is pressed
 *   3      Data talks.wav   funny clip, not used by main.ino yet
 *   4      scanning.wav     scanning mode starts
 *   5      startup.wav      the device starts
 *
 * The source files are in "assets_raw/JQ6500 Audio ".
 */

#ifndef AUDIO_H
#define AUDIO_H

#include <Arduino.h>
#include <JQ6500_Serial.h>
#include <HardwareSerial.h>

class Audio {
  public:
    // serial: UART to use. rx, tx: ESP32 pins wired to the JQ6500.
    Audio(HardwareSerial &serial, int rx, int tx);

    // Call once in setup(). Takes about 1.5 s while the module restarts.
    void begin();

    // 🎵 Audio-based functions
    // Each call returns at once. A new sound replaces the one that is playing.
    void playAlarm();
    void playClick();
    void playFunny();
    void playScanning();
    void playStartup();

    // 0 (silent) to 30 (loudest)
    void setVolume(uint8_t vol);

  private:
    // UART connected to the module
    HardwareSerial &mySerial;
    // Library object that sends the JQ6500 commands
    JQ6500_Serial mp3;
    int rxPin, txPin;

    // Plays a track by its number on the module
    void playTrack(uint8_t track);
};

#endif
