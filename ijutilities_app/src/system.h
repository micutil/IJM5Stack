// Copyright 2014-2026 the IchigoJam authors. All rights reserved. MIT license.
#ifndef __SYSTEM_H__
#define __SYSTEM_H__

#include <stdio.h>
#include <string.h>
#ifdef _WIN32
#include <windows.h>
#define IJ_USLEEP(us) Sleep(((us) + 999) / 1000)
#else
#include <unistd.h>
#define IJ_USLEEP(us) usleep(us)
#endif

static int g_check_mode = 0;
static int g_debug_mode = 0;

void system_init();
void enterDeepSleep(int waitsec);
INLINE void deepPowerDown();
INLINE void IJB_sleep();
S_INLINE void IJB_reset();

int getSleepFlag() {
  return 0;
}
void system_init() {
  setvbuf(stdout, NULL, _IONBF, 0);
}
void enterDeepSleep(int waitsec) {
  (void)waitsec;
}
INLINE void deepPowerDown() {
}
INLINE void IJB_sleep() {
}
S_INLINE void IJB_reset() {
}
int IJB_wait(int n, int active) {
  (void)active;
  if (g_check_mode) return 0;
  if (g_debug_mode) {
    int steps = n > 10 ? 10 : n;
    for (int i = 0; i < steps; i++) {
      if (_g.key_flg_esc) return 1;
      IJ_USLEEP(1000000 / 60);
    }
    return 0;
  }
  for (int i = 0; i < n; i++) {
    if (_g.key_flg_esc) {
      return 1;
    }
    IJ_USLEEP(1000000 / 60);
  }
  return 0;
}

void ichigojam_main(void);

int main(int argc, char* argv[]) {
  for (int i = 1; i < argc; i++) {
    if (strcmp(argv[i], "--check") == 0) {
      g_check_mode = 1;
    } else if (strcmp(argv[i], "--debug") == 0) {
      g_debug_mode = 1;
    }
  }
  setvbuf(stdout, NULL, _IONBF, 0);
  ichigojam_main();
  return 0;
}

#endif
