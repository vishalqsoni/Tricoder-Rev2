/*
 * audio_player.cpp - Sounds
 *
 * Every command to the JQ6500 has the same form:
 *
 *   7E   number of bytes that follow   command   values   EF
 *
 * There are libraries for this module, but they wait for its answer after every command,
 * and the lights stand still during that time. These few lines do not wait.
 */

#include "audio_player.h"
#include "config.h"
#include <initializer_list>

// Commands of the JQ6500
constexpr uint8_t COMMAND_PLAY_TRACK = 0x03;
constexpr uint8_t COMMAND_VOLUME     = 0x06;
constexpr uint8_t COMMAND_RESET      = 0x0C;
constexpr uint8_t COMMAND_PLAY_MODE  = 0x11;

constexpr uint8_t PLAY_ONCE = 4;  // Play mode: play one track, then stop

static void sendCommand(std::initializer_list<uint8_t> command) {
  while (Serial2.available()) Serial2.read();  // Throw away old answers

  Serial2.write((uint8_t)0x7E);
  Serial2.write((uint8_t)(command.size() + 1));  // + 1 for the EF at the end
  for (uint8_t value : command) Serial2.write(value);
  Serial2.write((uint8_t)0xEF);
}

void audioBegin() {
  // 9600 baud is the fixed speed of the module
  Serial2.begin(9600, SERIAL_8N1, PIN_AUDIO_RX, PIN_AUDIO_TX);

  // The module needs about a second after power-on before it listens, and some more time
  // after a reset. It ignores commands that come too early.
  while (millis() < 1000) delay(10);
  sendCommand({COMMAND_RESET});
  delay(2000);

  sendCommand({COMMAND_VOLUME, AUDIO_VOLUME});
  delay(300);
  sendCommand({COMMAND_PLAY_MODE, PLAY_ONCE});
  delay(300);
}

void audioPlay(Sound sound) {
  sendCommand({COMMAND_PLAY_TRACK, 0, sound});  // 0 is the high byte of the track number
}
