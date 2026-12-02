// Copyright 2014-2026 the IchigoJam authors. All rights reserved. MIT license.
#ifndef __CONFIG_H__
#define __CONFIG_H__

#define NO_MEMCPY
#include <string.h>
#include "ichigojam-stddef.h"
#include <stdint.h>

#define PSG_TICK_FREQ 60
#define PSG_TICK_PER_SEC 60
#define PSG_TRUE_TONE

#ifndef IJ_4K_MODE
#define IJ_4K_MODE 0
#endif

#if IJ_4K_MODE
#define IJB_VER_STR 1.4 4K
#else
#define IJB_VER_STR 1.4
#endif
#if defined(CONFIG_IDF_TARGET_ESP32C3)
#define IJB_TITLE "IchigoJam BASIC " STRING2(IJB_VER_STR) " (M5 RISC-V)\n"
#elif defined(ARDUINO_m5stack_stamp_s3)
#define IJB_TITLE "IchigoJam BASIC " STRING2(IJB_VER_STR) " (M5Stamp S3)\n"
#elif defined(ARDUINO_m5stack_stamp_pico)
#define IJB_TITLE "IchigoJam BASIC " STRING2(IJB_VER_STR) " (M5Stamp Pico)\n"
#elif defined(ARDUINO_m5stack_atoms3)
#define IJB_TITLE "IchigoJam BASIC " STRING2(IJB_VER_STR) " (M5 AtomS3)\n"
#elif defined(ARDUINO_m5stack_stickc_plus)
#define IJB_TITLE "IchigoJam BASIC " STRING2(IJB_VER_STR) " (M5StickC+)\n"
#elif defined(ARDUINO_m5stack_core)
#define IJB_TITLE "IchigoJam BASIC " STRING2(IJB_VER_STR) " (M5 Core)\n"
#else
#define IJB_TITLE "IchigoJam BASIC " STRING2(IJB_VER_STR) " (M5 Atom)\n"
#endif

#define VER_PLATFORM PLATFORM_CONSOLE
#define USE_EXTENSION

#endif // __CONFIG_H__
