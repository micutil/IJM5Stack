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

#define IJB_VER_STR 1.4
#define IJB_TITLE "IchigoJam BASIC " STRING2(IJB_VER_STR) " (M5 RISC-V)\n"

#define VER_PLATFORM PLATFORM_CONSOLE
#define USE_EXTENSION

#endif // __CONFIG_H__
