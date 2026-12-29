/*
 * camera_screen.cpp - Camera screen (not finished yet)
 *
 * The OV2640 camera of the XIAO ESP32S3 Sense sends JPEG pictures of 320 x 240 pixels.
 * They are decoded in small blocks, and each block goes straight to the display. The
 * display is smaller than the picture, so it shows the middle of it.
 */

#include "camera_screen.h"
#include "config.h"
#include "display.h"
#include "graphics/split_frame.h"

#if !USE_CAMERA

void cameraOpen() {
  displayPicture(split_frame);
  displayText(20, 55, 1, ST77XX_GREEN, "CAMERA OFFLINE");
}

void cameraUpdate() {}
void cameraClose() {}

#else

#include <JPEGDecoder.h>
#include <esp_camera.h>

static bool running = false;

// Returns the settings for the camera connector of the XIAO ESP32S3 Sense
static camera_config_t cameraSettings() {
  camera_config_t config = {};  // Everything that is not set below is 0

  config.pin_pwdn = -1;   // Not connected
  config.pin_reset = -1;  // Not connected
  config.pin_xclk = 10;
  config.pin_sccb_sda = 40;
  config.pin_sccb_scl = 39;
  config.pin_d7 = 48;
  config.pin_d6 = 11;
  config.pin_d5 = 12;
  config.pin_d4 = 14;
  config.pin_d3 = 16;
  config.pin_d2 = 18;
  config.pin_d1 = 17;
  config.pin_d0 = 15;
  config.pin_vsync = 38;
  config.pin_href = 47;
  config.pin_pclk = 13;

  config.xclk_freq_hz = 20000000;
  config.ledc_timer = LEDC_TIMER_0;
  config.ledc_channel = LEDC_CHANNEL_0;

  config.pixel_format = PIXFORMAT_JPEG;
  config.frame_size = FRAMESIZE_QVGA;  // 320 x 240 pixels
  config.jpeg_quality = 9;             // 0 is the best quality, 63 the lowest
  config.fb_count = 2;
  return config;
}

void cameraOpen() {
  displayPicture(split_frame);
  delay(200);  // The camera does not start reliably without this pause

  camera_config_t config = cameraSettings();
  running = (esp_camera_init(&config) == ESP_OK);
  if (!running) {
    displayText(20, 55, 1, ST77XX_RED, "CAMERA NOT FOUND");
    return;
  }

  // Flip the picture, so that it is the right way up on the display
  sensor_t *sensor = esp_camera_sensor_get();
  sensor->set_vflip(sensor, 1);
  tft.fillScreen(ST77XX_BLACK);
}

void cameraUpdate() {
  if (!running) return;

  camera_fb_t *photo = esp_camera_fb_get();
  if (!photo) return;

  JpegDec.decodeArray(photo->buf, photo->len);

  // Negative numbers: the picture is larger than the display and is cut off at the edges
  int16_t left = (tft.width() - JpegDec.width) / 2;
  int16_t top = (tft.height() - JpegDec.height) / 2;

  while (JpegDec.read()) {
    int16_t x = left + JpegDec.MCUx * JpegDec.MCUWidth;
    int16_t y = top + JpegDec.MCUy * JpegDec.MCUHeight;
    tft.drawRGBBitmap(x, y, JpegDec.pImage, JpegDec.MCUWidth, JpegDec.MCUHeight);
  }

  esp_camera_fb_return(photo);
}

void cameraClose() {
  if (running) esp_camera_deinit();
  running = false;
}

#endif
