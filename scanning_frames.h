/*
 * scanning_frames.h - Pictures for the scanning animation
 *
 * Each file in scanning_gif2/ holds one 160 x 128 picture as an array of 16-bit
 * RGB565 colors. They are compiled into flash, so no SD card is needed.
 *
 * To use another animation, change the folder name in the #include lines below.
 * scanning_gif/ and scanning_gif3/ hold two more sets of 15 pictures.
 */

#ifndef SCANNING_FRAMES_H
#define SCANNING_FRAMES_H

#include <stdint.h>

// ===== FULL RESOLUTION FRAMES (160x128) =====
#include "scanning_gif2/1.h"
#include "scanning_gif2/2.h"
#include "scanning_gif2/3.h"
#include "scanning_gif2/4.h"
#include "scanning_gif2/5.h"
#include "scanning_gif2/6.h"
#include "scanning_gif2/7.h"
#include "scanning_gif2/8.h"
#include "scanning_gif2/9.h"
#include "scanning_gif2/10.h"
#include "scanning_gif2/11.h"
#include "scanning_gif2/12.h"
#include "scanning_gif2/13.h"
#include "scanning_gif2/14.h"
#include "scanning_gif2/15.h"

// pointer array
// Pictures in playing order. scanning_run.cpp steps through this list.
static const uint16_t* const scanningFrames[] = {
  _1,_2,_3,_4,_5,
  _6,_7,_8,_9,_10,
  _11,_12,_13,_14,_15
};

// Must match the number of pictures in the list above
#define SCAN_FRAME_COUNT 15

// Size of each picture in pixels
#define SCAN_WIDTH 160
#define SCAN_HEIGHT 128

#endif
