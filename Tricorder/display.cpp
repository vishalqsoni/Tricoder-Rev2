/*
 * display.cpp - The TFT display (ST7735, 160 x 128 pixels)
 */

#include "display.h"
#include "config.h"
#include <SPI.h>

Adafruit_ST7735 tft(PIN_TFT_CS, PIN_TFT_DC, PIN_TFT_RST);

void displayBegin() {
  // -1 means "no MISO pin". The display never sends anything back, and the usual MISO pin
  // (GPIO 8) is needed for LED strip 1.
  SPI.begin(PIN_TFT_SCK, -1, PIN_TFT_MOSI, PIN_TFT_CS);

  tft.initR(INITR_BLACKTAB);
  tft.setSPISpeed(TFT_SPEED_HZ);  // After initR(), because initR() sets a speed of its own
  tft.setRotation(3);             // Landscape
  tft.fillScreen(ST77XX_BLACK);
}

// The library has two versions of drawRGBBitmap(). The one for const pictures sends the
// position of every single pixel, 13 bytes in total for each. The one for pictures in RAM
// sends the position once and then only the colors, 2 bytes for each pixel. The ESP32 can
// read its flash in the same way as RAM, so const_cast lets us use the fast version. The
// library only reads the picture and never changes it.
void displayPicture(const uint16_t *picture) {
  tft.drawRGBBitmap(0, 0, const_cast<uint16_t *>(picture), tft.width(), tft.height());
}

void displayText(int16_t x, int16_t y, uint8_t size, uint16_t color, const char *text) {
  tft.setCursor(x, y);
  tft.setTextSize(size);
  tft.setTextColor(color, ST77XX_BLACK);
  tft.print(text);
}
