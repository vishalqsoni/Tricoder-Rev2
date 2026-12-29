/*
 * scanning_pictures.h - Pictures of the scanning screen
 *
 * Each file in the scanning folder holds one full-screen picture. They are compiled into
 * flash, so no SD card is needed. To add one, include its file here and add its name to
 * the list below. The list is shown from top to bottom.
 */

#pragma once

#include <Arduino.h>

#include "scanning/scanning_01.h"
#include "scanning/scanning_02.h"
#include "scanning/scanning_03.h"
#include "scanning/scanning_04.h"
#include "scanning/scanning_05.h"
#include "scanning/scanning_06.h"
#include "scanning/scanning_07.h"
#include "scanning/scanning_08.h"
#include "scanning/scanning_09.h"
#include "scanning/scanning_10.h"
#include "scanning/scanning_11.h"
#include "scanning/scanning_12.h"
#include "scanning/scanning_13.h"
#include "scanning/scanning_14.h"
#include "scanning/scanning_15.h"

static const uint16_t *const SCANNING_PICTURES[] = {
  scanning_01, scanning_02, scanning_03, scanning_04, scanning_05,
  scanning_06, scanning_07, scanning_08, scanning_09, scanning_10,
  scanning_11, scanning_12, scanning_13, scanning_14, scanning_15
};
