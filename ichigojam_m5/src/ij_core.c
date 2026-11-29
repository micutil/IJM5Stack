#include "../../IchigoJam_BASIC/main.c"

const uint8_t* ij_get_vram(void) {
  return vram;
}

int ij_get_cursor_x(void) {
  return _g.cursorx;
}

int ij_get_cursor_y(void) {
  return _g.cursory;
}

int ij_get_cursor_flg(void) {
  return _g.cursorflg;
}
