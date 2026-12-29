/*
 * startup_pictures.h - Pictures of the startup animation
 *
 * Each file in the startup folder holds one full-screen picture. They are compiled into
 * flash, so no SD card is needed. To add one, include its file here and add its name to
 * the list below. The list is shown from top to bottom.
 */

#pragma once

#include <Arduino.h>

#include "startup/startup_01.h"
#include "startup/startup_02.h"
#include "startup/startup_03.h"
#include "startup/startup_04.h"
#include "startup/startup_05.h"
#include "startup/startup_06.h"
#include "startup/startup_07.h"
#include "startup/startup_08.h"
#include "startup/startup_09.h"
#include "startup/startup_10.h"
#include "startup/startup_11.h"
#include "startup/startup_12.h"
#include "startup/startup_13.h"
#include "startup/startup_14.h"
#include "startup/startup_15.h"
#include "startup/startup_16.h"
#include "startup/startup_17.h"
#include "startup/startup_18.h"
#include "startup/startup_19.h"
#include "startup/startup_20.h"
#include "startup/startup_21.h"
#include "startup/startup_22.h"
#include "startup/startup_23.h"
#include "startup/startup_24.h"
#include "startup/startup_25.h"
#include "startup/startup_26.h"
#include "startup/startup_27.h"
#include "startup/startup_28.h"
#include "startup/startup_29.h"
#include "startup/startup_30.h"
#include "startup/startup_31.h"

static const uint16_t *const STARTUP_PICTURES[] = {
  startup_01, startup_02, startup_03, startup_04, startup_05,
  startup_06, startup_07, startup_08, startup_09, startup_10,
  startup_11, startup_12, startup_13, startup_14, startup_15,
  startup_16, startup_17, startup_18, startup_19, startup_20,
  startup_21, startup_22, startup_23, startup_24, startup_25,
  startup_26, startup_27, startup_28, startup_29, startup_30,
  startup_31
};
