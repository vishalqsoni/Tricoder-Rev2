/*
 * camera_screen.h - Camera screen (not finished yet)
 *
 * Switched off by default. Set USE_CAMERA to 1 in config.h to try it. With 0, the CAMERA
 * entry of the menu only shows a message.
 */

#pragma once

// Starts the camera and opens the screen
void cameraOpen();

// Shows the next picture from the camera. Call it on every pass of loop() while the
// screen is open.
void cameraUpdate();

// Switches the camera off again
void cameraClose();
