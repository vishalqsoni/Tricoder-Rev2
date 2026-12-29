/*
 * gif_frames.cpp - Pictures for the startup animation
 *
 * start_gif/ holds one header file per picture of the original GIF, converted to
 * 160 x 128 RGB565. To add a picture, include its file and add its name to
 * gifFrames. The count at the bottom updates itself.
 */

#include "gif_frames.h"

// include all frame headers
#include "../start_gif/frame_01_delay-0.1s.h"
#include "../start_gif/frame_02_delay-0.1s.h"
#include "../start_gif/frame_03_delay-0.1s.h"
#include "../start_gif/frame_04_delay-0.1s.h"
#include "../start_gif/frame_05_delay-0.1s.h"
#include "../start_gif/frame_06_delay-0.1s.h"
#include "../start_gif/frame_07_delay-0.1s.h"
#include "../start_gif/frame_08_delay-0.1s.h"
#include "../start_gif/frame_09_delay-0.1s.h"
#include "../start_gif/frame_10_delay-0.1s.h"
#include "../start_gif/frame_11_delay-0.1s.h"
#include "../start_gif/frame_12_delay-0.1s.h"
#include "../start_gif/frame_13_delay-0.1s.h"
#include "../start_gif/frame_14_delay-0.1s.h"
#include "../start_gif/frame_15_delay-0.1s.h"
#include "../start_gif/frame_16_delay-0.1s.h"
#include "../start_gif/frame_17_delay-0.1s.h"
#include "../start_gif/frame_18_delay-0.1s.h"
#include "../start_gif/frame_19_delay-0.1s.h"
#include "../start_gif/frame_20_delay-0.1s.h"
#include "../start_gif/frame_21_delay-0.1s.h"
#include "../start_gif/frame_22_delay-0.1s.h"
#include "../start_gif/frame_23_delay-0.1s.h"
#include "../start_gif/frame_24_delay-0.1s.h"
#include "../start_gif/frame_25_delay-0.1s.h"
#include "../start_gif/frame_26_delay-0.1s.h"
#include "../start_gif/frame_27_delay-0.1s.h"
#include "../start_gif/frame_28_delay-0.1s.h"
#include "../start_gif/frame_29_delay-0.1s.h"
#include "../start_gif/frame_30_delay-0.1s.h"
#include "../start_gif/frame_31_delay-0.1s.h"

// frame pointer array
const uint16_t* gifFrames[] = {

frame_01_delay_0_1s,
frame_02_delay_0_1s,
frame_03_delay_0_1s,
frame_04_delay_0_1s,
frame_05_delay_0_1s,
frame_06_delay_0_1s,
frame_07_delay_0_1s,
frame_08_delay_0_1s,
frame_09_delay_0_1s,
frame_10_delay_0_1s,
frame_11_delay_0_1s,
frame_12_delay_0_1s,
frame_13_delay_0_1s,
frame_14_delay_0_1s,
frame_15_delay_0_1s,
frame_16_delay_0_1s,
frame_17_delay_0_1s,
frame_18_delay_0_1s,
frame_19_delay_0_1s,
frame_20_delay_0_1s,
frame_21_delay_0_1s,
frame_22_delay_0_1s,
frame_23_delay_0_1s,
frame_24_delay_0_1s,
frame_25_delay_0_1s,
frame_26_delay_0_1s,
frame_27_delay_0_1s,
frame_28_delay_0_1s,
frame_29_delay_0_1s,
frame_30_delay_0_1s,
frame_31_delay_0_1s

};

// Size of the whole list divided by the size of one entry = number of pictures
const int gifFrameCount = sizeof(gifFrames) / sizeof(gifFrames[0]);
