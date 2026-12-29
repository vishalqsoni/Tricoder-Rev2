/*
 * gif_frames.h - Pictures for the startup animation
 */

#ifndef GIF_FRAMES_H
#define GIF_FRAMES_H

#include <stdint.h>

// Pictures in playing order, each 160 x 128 pixels in RGB565
extern const uint16_t* gifFrames[];
// Number of pictures in gifFrames
extern const int gifFrameCount;

#endif
