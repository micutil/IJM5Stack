// Copyright 2014-2026 the IchigoJam authors. All rights reserved. MIT license.
#include <stdio.h>
#include <stdlib.h>
#ifdef _WIN32
#include <direct.h>
#else
#include <sys/stat.h>
#endif

static void ij_get_flash_path(int n, char* buf, size_t bufsize) {
#ifdef _WIN32
  const char* appdata = getenv("APPDATA");
  if (appdata && appdata[0]) {
    char dir1[512];
    char dir2[512];
    snprintf(dir1, sizeof(dir1), "%s\\Micono Utilities", appdata);
    _mkdir(dir1);
    snprintf(dir2, sizeof(dir2), "%s\\IchigoJamSim", dir1);
    _mkdir(dir2);
    snprintf(buf, bufsize, "%s\\%d.bin", dir2, n);
  } else {
    snprintf(buf, bufsize, "ichigojam_%d.bin", n);
  }
#else
  const char* home = getenv("HOME");
  if (home && home[0]) {
    char dir1[512];
    char dir2[512];
    snprintf(dir1, sizeof(dir1), "%s/Library/Application Support/Micono Utilities", home);
    mkdir(dir1, 0755);
    snprintf(dir2, sizeof(dir2), "%s/IchigoJamSim", dir1);
    mkdir(dir2, 0755);
    snprintf(buf, bufsize, "%s/%d.bin", dir2, n);
  } else {
    snprintf(buf, bufsize, "/tmp/ichigojam_%d.bin", n);
  }
#endif
}

void flash_init() {
}
INLINE int IJB_file() {
  return _g.lastfile;
}
int IJB_save(int n, uint8* list, int size) {
  FILE *fp;
  int sz;
  char path[512];

  if (n < 0 || n > 9)
    return -1;

  ij_get_flash_path(n, path, sizeof(path));
  if ((fp = fopen(path, "wb")) == NULL)
    return -1;

  sz = fwrite(list, 1, size, fp);
  fclose(fp);

  if (sz != size)
    return -1;

  _g.lastfile = n;
  return 0;
}
int IJB_load(int n, uint8* list, int sizelimit, int init) {
  FILE *fp;
  int i, sz;
  char path[512];

  if (n < 0 || n > 9)
    return -1;
  if (init)
    _g.lastfile = n;

  ij_get_flash_path(n, path, sizeof(path));
  if ((fp = fopen(path, "rb")) == NULL)
    return -1;

  sz = fread(list, 1, sizelimit, fp);
  fclose(fp);

  if (sz < 0)
    return -1;

  for (i = sz; i < sizelimit; i++)
    list[i] = 0;

  for (i = sz - 1; i >= 0 && list[i]; i--, sz--)
    list[i] = 0;

  return sz;
}
