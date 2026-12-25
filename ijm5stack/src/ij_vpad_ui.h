#ifndef __IJ_VPAD_UI_H__
#define __IJ_VPAD_UI_H__

extern "C" {
  void ij_push_key(unsigned char ch);
  void ij_set_virtual_btn(int pressed);
  const uint8_t* ij_get_font_rom(void);
}

struct VPadRect {
  int x, y, w, h;
};

// 0: ABC, 1: SYM, 2: KANA1, 3: KANA2, 4: IJ_SYM
static uint8_t g_vpad_kbd_page = 0;

static void get_bottom_panel_area(int w, int h, int dst_y, int dst_h, const ij_gj_ui_t& ui, int* out_y, int* out_h);

static void calc_vpad_rects(int w, int h, int dst_x, int dst_y, int dst_w, int dst_h, const ij_gj_ui_t& ui, VPadRect rects[6]) {
  if (h > w) {
    int py, ph;
    get_bottom_panel_area(w, h, dst_y, dst_h, ui, &py, &ph);
    int bh = (ph - 24) / 2;
    if (bh > 88) bh = 88;
    if (bh < 28) bh = 28;
    int start_y = py + (ph - (bh * 2 + 12)) / 2;
    if (ui.pad_mode == 2) {
      int gap = 8;
      int bw3 = (w - 20 - gap * 2) / 3;
      int x0 = (w - (bw3 * 3 + gap * 2)) / 2;
      rects[0] = { x0, start_y, bw3, bh };
      rects[1] = { x0 + bw3 + gap, start_y, bw3, bh };
      rects[2] = { x0 + (bw3 + gap) * 2, start_y, bw3, bh };
      rects[4] = { x0, start_y + bh + 12, bw3, bh };
      rects[5] = { x0 + bw3 + gap, start_y + bh + 12, bw3, bh };
      rects[3] = { x0 + (bw3 + gap) * 2, start_y + bh + 12, bw3, bh };
    } else {
      int gap4 = 6;
      int bw4 = (w - 20 - gap4 * 3) / 4;
      int x4 = (w - (bw4 * 4 + gap4 * 3)) / 2;
      for (int i = 0; i < 4; i++) {
        rects[i] = { x4 + i * (bw4 + gap4), start_y, bw4, bh };
      }
      int gap2 = 12;
      int bw2 = (w - 20 - gap2) / 2;
      int x2 = (w - (bw2 * 2 + gap2)) / 2;
      rects[4] = { x2, start_y + bh + 12, bw2, bh };
      rects[5] = { x2 + bw2 + gap2, start_y + bh + 12, bw2, bh };
    }
    return;
  }
  int r_margin = w - (dst_x + dst_w);
  int gl = (ui.gap_left >= 0) ? ui.gap_left : 6;
  int gr = (ui.gap_right >= 0) ? ui.gap_right : 6;
  int lm_avail = dst_x - gl;
  int rm_avail = r_margin - gr;
  int lw = (lm_avail >= 30) ? lm_avail - 8 : 24;
  if (lw > 56) lw = 56;
  int rw = (rm_avail >= 30) ? rm_avail - 8 : 24;
  if (rw > 56) rw = 56;
  // Center inside the left/right margin areas rather than hugging the IJ screen edge
  int lx = (lm_avail >= lw) ? ((lm_avail - lw) / 2) : 2;
  if (lx < 1) lx = 1;
  int rx = (rm_avail >= rw) ? (dst_x + dst_w + gr + (rm_avail - rw) / 2) : (w - rw - 2);
  if (rx + rw > w - 1) rx = w - rw - 1;
  int top_margin = 22;
  int avail_h = h - top_margin - 8;
  if (avail_h < 120) avail_h = 120;
  if (ui.pad_mode == 2) {
    int bh3 = (avail_h - 12) / 3;
    if (bh3 > 64) bh3 = 64;
    int start_y3 = top_margin + (avail_h - (bh3 * 3 + 12)) / 2;
    rects[0] = { lx, start_y3, lw, bh3 };
    rects[1] = { lx, start_y3 + bh3 + 6, lw, bh3 };
    rects[2] = { lx, start_y3 + (bh3 + 6) * 2, lw, bh3 };
    rects[4] = { rx, start_y3, rw, bh3 };
    rects[5] = { rx, start_y3 + bh3 + 6, rw, bh3 };
    rects[3] = { rx, start_y3 + (bh3 + 6) * 2, rw, bh3 };
  } else {
    int bh4 = (avail_h - 12) / 4;
    if (bh4 > 54) bh4 = 54;
    int start_y4 = top_margin + (avail_h - (bh4 * 4 + 12)) / 2;
    for (int i = 0; i < 4; i++) {
      rects[i] = { lx, start_y4 + i * (bh4 + 4), lw, bh4 };
    }
    int bh2 = (avail_h - 16) / 2;
    if (bh2 > 70) bh2 = 70;
    int start_y2 = top_margin + (avail_h - (bh2 * 2 + 12)) / 2;
    rects[4] = { rx, start_y2, rw, bh2 };
    rects[5] = { rx, start_y2 + bh2 + 12, rw, bh2 };
  }
}

static int hit_test_vpad(int tx, int ty, int w, int h, int dst_x, int dst_y, int dst_w, int dst_h, const ij_gj_ui_t& ui) {
  VPadRect rects[6];
  calc_vpad_rects(w, h, dst_x, dst_y, dst_w, dst_h, ui, rects);
  for (int i = 0; i < 6; i++) {
    if (tx >= rects[i].x && tx < rects[i].x + rects[i].w &&
        ty >= rects[i].y && ty < rects[i].y + rects[i].h) {
      return i;
    }
  }
  return -1;
}

static void get_bottom_panel_area(int w, int h, int dst_y, int dst_h, const ij_gj_ui_t& ui, int* out_y, int* out_h) {
  (void)w;
  int gap_b = (ui.gap_bottom >= 0) ? ui.gap_bottom : ((h > w && h >= 400) ? 22 : 6);
  int py = dst_y + dst_h + gap_b;
  if (h > w && h >= 400 && ui.margin_bottom == 0 && py < h / 2) {
    py = h / 2;
  }
  if (ui.margin_bottom > 0) {
    int m_y = h - ui.margin_bottom;
    if (m_y > py) py = m_y;
  }
  if (py < 4) py = 4;
  if (py > h - 4) py = h - 4;
  *out_y = py;
  *out_h = h - py - 2;
}

// Helper for landscape U-shape layout:
// Computes bottom-center 2 system buttons and IJ-screen corner coordinates.
static void calc_u_landscape_metrics(int w, int h, int dst_x, int dst_y, int dst_w, int dst_h, const ij_gj_ui_t& ui,
                                     int* out_lm_x, int* out_rx0, int* out_by0, int* out_bm,
                                     VPadRect* sys_l, VPadRect* sys_r) {
  int gl = (ui.gap_left >= 0) ? ui.gap_left : 6;
  int gr = (ui.gap_right >= 0) ? ui.gap_right : 6;
  int gb = (ui.gap_bottom >= 0) ? ui.gap_bottom : 6;
  int lm_x = dst_x - gl;
  int rx0 = dst_x + dst_w + gr;
  int by0 = dst_y + dst_h + gb;
  if (ui.margin_bottom > 0 && h - ui.margin_bottom > by0) by0 = h - ui.margin_bottom;
  if (by0 > h - 22) by0 = h - 22;
  int bm = h - by0 - 2;
  if (bm < 20) bm = 20;

  int sw = (bm >= 60 && w >= 400) ? 54 : 42;
  if (sw > 60) sw = 60;
  int sh = (bm >= 30) ? 22 : (bm - 4);
  if (sh < 16) sh = 16;
  int sy = h - sh - 6;
  if (sy < by0) sy = by0;

  int cx = w / 2;
  *sys_l = { cx - sw - 4, sy, sw, sh };
  *sys_r = { cx + 4, sy, sw, sh };
  *out_lm_x = lm_x;
  *out_rx0 = rx0;
  *out_by0 = by0;
  *out_bm = bm;
}

// Places D-pad so its top-right notch sits comfortably outside the IJ screen bottom-left corner (lm_x, by0).
static void calc_landscape_dpad_interlock(int h, int lm_x, int by0, int bm, const VPadRect& sys_l, VPadRect rects[4]) {
  int pad_out = (lm_x >= 80 && bm >= 80) ? 20 : 2;
  int anchor_x = lm_x - pad_out;
  int anchor_y = by0 + pad_out;
  int max_arm_l = (anchor_x - 4) / 2;
  int max_arm_r = (sys_l.x - 6) - anchor_x;
  int max_arm_b = (h - 4 - anchor_y) / 2;
  int max_arm_t = anchor_y - 4;
  int arm = 36;
  if (max_arm_l >= 16 && max_arm_r >= 16 && max_arm_b >= 16) {
    if (arm > max_arm_l) arm = max_arm_l;
    if (arm > max_arm_r) arm = max_arm_r;
    if (arm > max_arm_b) arm = max_arm_b;
    if (arm > max_arm_t) arm = max_arm_t;
    int dpad_x = anchor_x - arm * 2;
    int dpad_y = anchor_y - arm;
    rects[0] = { dpad_x + arm, dpad_y, arm, arm };
    rects[1] = { dpad_x + arm, dpad_y + arm * 2, arm, arm };
    rects[2] = { dpad_x, dpad_y + arm, arm, arm };
    rects[3] = { dpad_x + arm * 2, dpad_y + arm, arm, arm };
  } else {
    int max_w = sys_l.x - 10;
    int dpad_sz = (max_w < bm) ? max_w : bm;
    if (dpad_sz > 114) dpad_sz = 114;
    if (dpad_sz < 24) dpad_sz = 24;
    arm = dpad_sz / 3;
    int dpad_x = 4 + (max_w - dpad_sz) / 2;
    if (dpad_x < 2) dpad_x = 2;
    int dpad_y = by0 + (bm - dpad_sz) / 2;
    rects[0] = { dpad_x + arm, dpad_y, arm, arm };
    rects[1] = { dpad_x + arm, dpad_y + arm * 2, arm, arm };
    rects[2] = { dpad_x, dpad_y + arm, arm, arm };
    rects[3] = { dpad_x + arm * 2, dpad_y + arm, arm, arm };
  }
}

static void calc_gb_rects(int w, int h, int dst_x, int dst_y, int dst_w, int dst_h, const ij_gj_ui_t& ui, VPadRect rects[8]) {
  if (w > h) {
    int lm_x, rx0, by0, bm;
    VPadRect sys_l, sys_r;
    calc_u_landscape_metrics(w, h, dst_x, dst_y, dst_w, dst_h, ui, &lm_x, &rx0, &by0, &bm, &sys_l, &sys_r);
    calc_landscape_dpad_interlock(h, lm_x, by0, bm, sys_l, rects);

    // Interlock A (top-right) and B (bottom-left) comfortably outside IJ screen bottom-right corner (rx0, by0)
    int pad_out = (w - rx0 >= 80 && bm >= 80) ? 20 : 2;
    int anchor_x = rx0 + pad_out;
    int anchor_y = by0 + pad_out;
    int sys_rx = sys_r.x + sys_r.w + 6;
    int rm = w - 4 - anchor_x;
    int avail_w = w - 4 - sys_rx;
    if (rm >= 32 && bm >= 32) {
      int btn_r = 44;
      if (btn_r > rm - 4) btn_r = rm - 4;
      if (btn_r > bm - pad_out - 4) btn_r = bm - pad_out - 4;
      if (btn_r > avail_w * 55 / 100) btn_r = avail_w * 55 / 100;
      if (btn_r < 16) btn_r = 16;
      int bx_a = anchor_x + 2;
      int by_a = anchor_y - btn_r / 2;
      if (by_a < 4) by_a = 4;
      int bx_b = anchor_x - btn_r;
      if (bx_b < sys_rx) bx_b = sys_rx;
      int by_b = anchor_y + 2;
      if (by_b + btn_r > h - 4) by_b = h - 4 - btn_r;
      rects[4] = { bx_a, by_a, btn_r, btn_r };
      rects[5] = { bx_b, by_b, btn_r, btn_r };
    } else {
      int btn_r = (avail_w - 8) / 2;
      if (btn_r > bm - 4) btn_r = bm - 4;
      if (btn_r < 14) btn_r = 14;
      int r_cx = sys_rx + avail_w / 2;
      int r_cy = by0 + bm / 2;
      rects[4] = { r_cx + 2, r_cy - btn_r / 2, btn_r, btn_r };
      rects[5] = { r_cx - btn_r - 2, r_cy - btn_r / 2, btn_r, btn_r };
    }

    rects[6] = sys_l;
    rects[7] = sys_r;
    return;
  }

  int py, ph;
  get_bottom_panel_area(w, h, dst_y, dst_h, ui, &py, &ph);
  int sw = 54, sh = (ph >= 90) ? 18 : 14;
  int sy = py + ph - sh - 4;
  int area_h = ph - sh - 10;
  if (area_h < 24) area_h = 24;
  int dpad_sz = (w * 38) / 100;
  if (dpad_sz > area_h) dpad_sz = area_h;
  if (dpad_sz < 24) dpad_sz = 24;
  int arm = dpad_sz / 3;
  int dpad_x = (w / 2 - dpad_sz) / 2;
  if (dpad_x < 10) dpad_x = 10;
  int dpad_y = py + (area_h - dpad_sz) / 2;
  if (dpad_y < py) dpad_y = py;

  rects[0] = { dpad_x + arm, dpad_y, arm, arm };
  rects[1] = { dpad_x + arm, dpad_y + arm * 2, arm, arm };
  rects[2] = { dpad_x, dpad_y + arm, arm, arm };
  rects[3] = { dpad_x + arm * 2, dpad_y + arm, arm, arm };

  int btn_r = arm + 8;
  if (btn_r > 48) btn_r = 48;
  if (btn_r > area_h / 2) btn_r = area_h / 2;
  if (btn_r < 16) btn_r = 16;
  int r_center = (w * 3) / 4;
  int dx = (btn_r * 55) / 100;
  int dy = (btn_r * 35) / 100;
  int by_mid = py + area_h / 2;
  rects[4] = { r_center + dx - btn_r / 2, by_mid - dy - btn_r / 2, btn_r, btn_r };
  rects[5] = { r_center - dx - btn_r / 2, by_mid + dy - btn_r / 2, btn_r, btn_r };
  if (rects[4].y < py) rects[4].y = py;
  if (rects[5].y + rects[5].h > sy - 2) rects[5].y = sy - 2 - rects[5].h;

  rects[6] = { w / 2 - sw - 8, sy, sw, sh };
  rects[7] = { w / 2 + 8, sy, sw, sh };
}

// 4-button PS/Diamond controller:
// 0..3: D-pad, 4: Circle(Right), 5: Cross(Bottom), 6: Square(Left), 7: Triangle(Top), 8: ESC, 9: ENT
static void calc_ps_rects(int w, int h, int dst_x, int dst_y, int dst_w, int dst_h, const ij_gj_ui_t& ui, VPadRect rects[10]) {
  if (w > h) {
    int lm_x, rx0, by0, bm;
    VPadRect sys_l, sys_r;
    calc_u_landscape_metrics(w, h, dst_x, dst_y, dst_w, dst_h, ui, &lm_x, &rx0, &by0, &bm, &sys_l, &sys_r);
    calc_landscape_dpad_interlock(h, lm_x, by0, bm, sys_l, rects);

    // Interlock 4-button diamond comfortably outside IJ screen bottom-right corner (rx0, by0)
    int pad_out = (w - rx0 >= 80 && bm >= 80) ? 20 : 2;
    int anchor_x = rx0 + pad_out;
    int anchor_y = by0 + pad_out;
    int sys_rx = sys_r.x + sys_r.w + 6;
    int max_bsz_r = (w - 6 - anchor_x) / 2;
    int max_bsz_l = anchor_x - sys_rx - 2;
    int max_bsz_b = (h - 6 - anchor_y) / 2;
    int max_bsz_t = anchor_y - 6;

    int bsz = 36;
    int step = 38;
    int r_cx, r_cy;
    if (max_bsz_r >= 16 && max_bsz_l >= 16 && max_bsz_b >= 16) {
      if (bsz > max_bsz_r) bsz = max_bsz_r;
      if (bsz > max_bsz_l) bsz = max_bsz_l;
      if (bsz > max_bsz_b) bsz = max_bsz_b;
      if (bsz > max_bsz_t) bsz = max_bsz_t;
      step = bsz + 2;
      r_cx = anchor_x + bsz / 2;
      r_cy = anchor_y + bsz / 2;
    } else {
      int avail_w = w - 4 - sys_rx;
      int r_min = (avail_w < bm) ? avail_w : bm;
      bsz = (r_min - 8) / 3;
      if (bsz > 36) bsz = 36;
      if (bsz < 12) bsz = 12;
      step = bsz + 2;
      r_cx = sys_rx + avail_w / 2;
      r_cy = by0 + bm / 2;
    }

    rects[7] = { r_cx - bsz / 2, r_cy - step - bsz / 2, bsz, bsz }; // Top: Triangle / Y
    rects[5] = { r_cx - bsz / 2, r_cy + step - bsz / 2, bsz, bsz }; // Bottom: Cross / B
    rects[6] = { r_cx - step - bsz / 2, r_cy - bsz / 2, bsz, bsz }; // Left: Square / X
    rects[4] = { r_cx + step - bsz / 2, r_cy - bsz / 2, bsz, bsz }; // Right: Circle / A

    rects[8] = sys_l;
    rects[9] = sys_r;
    return;
  }

  int py, ph;
  get_bottom_panel_area(w, h, dst_y, dst_h, ui, &py, &ph);
  int sw = 54, sh = (ph >= 90) ? 18 : 14;
  int sy = py + ph - sh - 4;
  int area_h = ph - sh - 10;
  if (area_h < 24) area_h = 24;
  int dpad_sz = (w * 36) / 100;
  if (dpad_sz > area_h) dpad_sz = area_h;
  if (dpad_sz < 24) dpad_sz = 24;
  int arm = dpad_sz / 3;
  int dpad_x = (w / 2 - dpad_sz) / 2;
  if (dpad_x < 8) dpad_x = 8;
  int dpad_y = py + (area_h - dpad_sz) / 2;
  if (dpad_y < py) dpad_y = py;

  rects[0] = { dpad_x + arm, dpad_y, arm, arm };
  rects[1] = { dpad_x + arm, dpad_y + arm * 2, arm, arm };
  rects[2] = { dpad_x, dpad_y + arm, arm, arm };
  rects[3] = { dpad_x + arm * 2, dpad_y + arm, arm, arm };

  int bsz = arm + 4;
  if (bsz > 38) bsz = 38;
  if (bsz > area_h / 3) bsz = area_h / 3;
  if (bsz < 14) bsz = 14;
  int r_cx = (w * 3) / 4;
  int r_cy = py + area_h / 2;
  int step = bsz + 2;
  if (r_cy - step - bsz / 2 < py + 2) step = (area_h - bsz) / 2;
  if (step < bsz - 2) step = bsz - 2;

  rects[7] = { r_cx - bsz / 2, r_cy - step - bsz / 2, bsz, bsz }; // Top: Triangle / Y
  rects[5] = { r_cx - bsz / 2, r_cy + step - bsz / 2, bsz, bsz }; // Bottom: Cross / B
  rects[6] = { r_cx - step - bsz / 2, r_cy - bsz / 2, bsz, bsz }; // Left: Square / X
  rects[4] = { r_cx + step - bsz / 2, r_cy - bsz / 2, bsz, bsz }; // Right: Circle / A

  rects[8] = { w / 2 - sw - 8, sy, sw, sh };
  rects[9] = { w / 2 + 8, sy, sw, sh };
}

// Simple 2-round-button + SELECT/START (PAD 7):
// 0: Left Round Button (pad_keys[2]=LEFT), 1: Right Round Button (pad_keys[3]=RIGHT), 2: SELECT (ESC), 3: START (ENT)
static void calc_simple_rects(int w, int h, int dst_x, int dst_y, int dst_w, int dst_h, const ij_gj_ui_t& ui, VPadRect rects[4]) {
  if (w > h) {
    int lm_x, rx0, by0, bm;
    VPadRect sys_l, sys_r;
    calc_u_landscape_metrics(w, h, dst_x, dst_y, dst_w, dst_h, ui, &lm_x, &rx0, &by0, &bm, &sys_l, &sys_r);
    int rm = w - rx0;
    VPadRect lb = (lm_x >= 72) ? VPadRect{ 2, 6, lm_x - 4, h - 12 } : VPadRect{ 4, by0, (sys_l.x - 10 >= 24 ? sys_l.x - 10 : 24), bm };
    int sys_rx = sys_r.x + sys_r.w + 6;
    VPadRect rb = (rm >= 72) ? VPadRect{ rx0 + 2, 6, rm - 4, h - 12 } : VPadRect{ sys_rx, by0, (w - sys_rx - 4 >= 24 ? w - sys_rx - 4 : 24), bm };

    int l_sz = (lb.w < lb.h) ? lb.w : lb.h;
    if (l_sz > 76) l_sz = 76;
    if (l_sz < 24) l_sz = 24;
    int lx = lb.x + (lb.w - l_sz) / 2;
    int ly = (lb.h > l_sz + 30) ? (h / 2 + 8) : (lb.y + (lb.h - l_sz) / 2);
    if (ly + l_sz > lb.y + lb.h) ly = lb.y + lb.h - l_sz;
    if (ly < lb.y) ly = lb.y;
    rects[0] = { lx, ly, l_sz, l_sz };

    int r_sz = (rb.w < rb.h) ? rb.w : rb.h;
    if (r_sz > 76) r_sz = 76;
    if (r_sz < 24) r_sz = 24;
    int rx = rb.x + (rb.w - r_sz) / 2;
    int ry = (rb.h > r_sz + 30) ? (h / 2 + 8) : (rb.y + (rb.h - r_sz) / 2);
    if (ry + r_sz > rb.y + rb.h) ry = rb.y + rb.h - r_sz;
    if (ry < rb.y) ry = rb.y;
    rects[1] = { rx, ry, r_sz, r_sz };

    rects[2] = sys_l;
    rects[3] = sys_r;
    return;
  }

  int py, ph;
  get_bottom_panel_area(w, h, dst_y, dst_h, ui, &py, &ph);
  int sw = 62, sh = (ph >= 90) ? 22 : 16;
  int sy = py + ph - sh - 6;
  int area_h = ph - sh - 12;
  if (area_h < 28) area_h = 28;
  int bsz = (w * 28) / 100;
  if (bsz > area_h - 4) bsz = area_h - 4;
  if (bsz > 76) bsz = 76;
  if (bsz < 28) bsz = 28;
  int by = py + (area_h - bsz) / 2;
  if (by < py) by = py;

  rects[0] = { w / 4 - bsz / 2, by, bsz, bsz };
  rects[1] = { (w * 3) / 4 - bsz / 2, by, bsz, bsz };
  rects[2] = { w / 2 - sw - 8, sy, sw, sh };
  rects[3] = { w / 2 + 8, sy, sw, sh };
}

// Switch Joy-Con style (PAD 8):
// 0..3: D-pad (UP, DOWN, LEFT, RIGHT)
// 4..7: A(Right), B(Bottom), Y(Left), X(Top)
// 8: Left Big Button (SPC), 9: Right Big Button (Z), 10: - (ESC), 11: + (ENT)
static void calc_joycon_rects(int w, int h, int dst_x, int dst_y, int dst_w, int dst_h, const ij_gj_ui_t& ui, VPadRect rects[12]) {
  int gl = (ui.gap_left > 0) ? ui.gap_left : 4;
  int gr = (ui.gap_right > 0) ? ui.gap_right : 4;
  int lm_x = dst_x - gl;
  int rx0 = dst_x + dst_w + gr;
  int rm = w - rx0;

  if (w > h && lm_x >= 72 && rm >= 72) {
    int l_cx = lm_x / 2;
    int r_cx = rx0 + rm / 2;
    int sw = 22, sh = 14, sy = 14;
    rects[10] = { lm_x - sw - 8, sy, sw, sh };
    rects[11] = { rx0 + 8, sy, sw, sh };

    int big_d = (lm_x < 96) ? (lm_x - 24) : 46;
    if (big_d > rm - 24) big_d = rm - 24;
    if (big_d < 28) big_d = 28;
    int l_stick_cy = (h * 29) / 100;
    if (l_stick_cy - big_d / 2 < sy + sh + 6) l_stick_cy = sy + sh + 6 + big_d / 2;
    rects[8] = { l_cx - big_d / 2, l_stick_cy - big_d / 2, big_d, big_d };

    int db = (lm_x - 20) / 3;
    if (db > 28) db = 28;
    if (db < 16) db = 16;
    int dstep = db + 2;
    int d_cy = (h * 69) / 100;
    if (d_cy + dstep + db / 2 > h - 8) d_cy = h - 8 - dstep - db / 2;
    if (d_cy - dstep - db / 2 < l_stick_cy + big_d / 2 + 8) d_cy = l_stick_cy + big_d / 2 + 8 + dstep + db / 2;
    rects[0] = { l_cx - db / 2, d_cy - dstep - db / 2, db, db };
    rects[1] = { l_cx - db / 2, d_cy + dstep - db / 2, db, db };
    rects[2] = { l_cx - dstep - db / 2, d_cy - db / 2, db, db };
    rects[3] = { l_cx + dstep - db / 2, d_cy - db / 2, db, db };

    int rb = (rm - 20) / 3;
    if (rb > 28) rb = 28;
    if (rb < 16) rb = 16;
    int rstep = rb + 2;
    int r_cy = (h * 31) / 100;
    if (r_cy - rstep - rb / 2 < sy + sh + 6) r_cy = sy + sh + 6 + rstep + rb / 2;
    rects[7] = { r_cx - rb / 2, r_cy - rstep - rb / 2, rb, rb }; // Top: X
    rects[5] = { r_cx - rb / 2, r_cy + rstep - rb / 2, rb, rb }; // Bottom: B
    rects[6] = { r_cx - rstep - rb / 2, r_cy - rb / 2, rb, rb }; // Left: Y
    rects[4] = { r_cx + rstep - rb / 2, r_cy - rb / 2, rb, rb }; // Right: A

    int r_stick_cy = (h * 71) / 100;
    if (r_stick_cy + big_d / 2 > h - 8) r_stick_cy = h - 8 - big_d / 2;
    if (r_stick_cy - big_d / 2 < r_cy + rstep + rb / 2 + 8) r_stick_cy = r_cy + rstep + rb / 2 + 8 + big_d / 2;
    rects[9] = { r_cx - big_d / 2, r_stick_cy - big_d / 2, big_d, big_d };
    return;
  }

  int py, ph;
  get_bottom_panel_area(w, h, dst_y, dst_h, ui, &py, &ph);
  int sw = 36, sh = (ph >= 120) ? 18 : 14;
  int sy = py + ph - sh - 4;
  rects[10] = { w / 2 - sw - 8, sy, sw, sh };
  rects[11] = { w / 2 + 8, sy, sw, sh };

  int area_h = ph - sh - 10;
  if (area_h < 40) area_h = 40;
  int top_h = area_h / 2;
  int bot_h = area_h - top_h;
  int l_cx = w / 4;
  int r_cx = (w * 3) / 4;
  int top_cy = py + top_h / 2;
  int bot_cy = py + top_h + bot_h / 2;

  int big_d = (w * 24) / 100;
  if (big_d > top_h - 6) big_d = top_h - 6;
  if (big_d > bot_h - 6) big_d = bot_h - 6;
  if (big_d > 76) big_d = 76;
  if (big_d < 24) big_d = 24;
  rects[8] = { l_cx - big_d / 2, top_cy - big_d / 2, big_d, big_d }; // Left Top: SPC
  rects[9] = { r_cx - big_d / 2, bot_cy - big_d / 2, big_d, big_d }; // Right Bottom: Z

  int cell_w = w / 2 - 12;
  int cell_h = (top_h < bot_h) ? top_h : bot_h;
  int bsz = (((cell_w < cell_h) ? cell_w : cell_h) - 6) / 3;
  if (bsz > 34) bsz = 34;
  if (bsz < 12) bsz = 12;
  int step = bsz + 2;
  // Left Bottom: D-pad
  rects[0] = { l_cx - bsz / 2, bot_cy - step - bsz / 2, bsz, bsz };
  rects[1] = { l_cx - bsz / 2, bot_cy + step - bsz / 2, bsz, bsz };
  rects[2] = { l_cx - step - bsz / 2, bot_cy - bsz / 2, bsz, bsz };
  rects[3] = { l_cx + step - bsz / 2, bot_cy - bsz / 2, bsz, bsz };
  // Right Top: X/Y/A/B
  rects[7] = { r_cx - bsz / 2, top_cy - step - bsz / 2, bsz, bsz };
  rects[5] = { r_cx - bsz / 2, top_cy + step - bsz / 2, bsz, bsz };
  rects[6] = { r_cx - step - bsz / 2, top_cy - bsz / 2, bsz, bsz };
  rects[4] = { r_cx + step - bsz / 2, top_cy - bsz / 2, bsz, bsz };
}

struct VKeyItem {
  const char* label;
  uint8_t code;
  uint8_t cols;
};

#define VK_SHIFT 0xFE
#define VK_KANA  0xFD

static const VKeyItem kKbdPages[5][5][10] = {
  // Page 0: ABC
  {
    { {"1",'1',1},{"2",'2',1},{"3",'3',1},{"4",'4',1},{"5",'5',1},{"6",'6',1},{"7",'7',1},{"8",'8',1},{"9",'9',1},{"0",'0',1} },
    { {"Q",'Q',1},{"W",'W',1},{"E",'E',1},{"R",'R',1},{"T",'T',1},{"Y",'Y',1},{"U",'U',1},{"I",'I',1},{"O",'O',1},{"P",'P',1} },
    { {"A",'A',1},{"S",'S',1},{"D",'D',1},{"F",'F',1},{"G",'G',1},{"H",'H',1},{"J",'J',1},{"K",'K',1},{"L",'L',1},{"\"",'\"',1} },
    { {"SH",VK_SHIFT,1},{"Z",'Z',1},{"X",'X',1},{"C",'C',1},{"V",'V',1},{"B",'B',1},{"N",'N',1},{"M",'M',1},{"BS",8,2},{nullptr,0,0} },
    { {"KN",VK_KANA,1},{"ESC",27,1},{"(",'(',1},{")",')',1},{":",':',1},{"?",'?',1},{"SPC",' ',2},{"ENT",'\n',2},{nullptr,0,0} }
  },
  // Page 1: SYM
  {
    { {"!",'!',1},{"@",'@',1},{"#",'#',1},{"$",'$',1},{"%",'%',1},{"&",'&',1},{"'",'\'',1},{"=",'=',1},{"-",'-',1},{"+",'+',1} },
    { {"*",'*',1},{"/",'/',1},{"<",'<',1},{">",'>',1},{"[",'[',1},{"]",']',1},{";",';',1},{",",',',1},{".",'.',1},{"_",'_',1} },
    { {"^",'^',1},{"~",'~',1},{"\\",'\\',1},{"|",'|',1},{"{",'{',1},{"}",'}',1},{"`",'`',1},{"?",'?',1},{"!",'!',1},{"\"",'\"',1} },
    { {"sh",VK_SHIFT,1},{"Z",'Z',1},{"X",'X',1},{"C",'C',1},{"V",'V',1},{"B",'B',1},{"N",'N',1},{"M",'M',1},{"BS",8,2},{nullptr,0,0} },
    { {"KN",VK_KANA,1},{"ESC",27,1},{"(",'(',1},{")",')',1},{":",':',1},{"?",'?',1},{"SPC",' ',2},{"ENT",'\n',2},{nullptr,0,0} }
  },
  // Page 2: KANA1 (ア-モ, ヤユヨ ラリルレロ)
  {
    { {nullptr,0xB1,1},{nullptr,0xB2,1},{nullptr,0xB3,1},{nullptr,0xB4,1},{nullptr,0xB5,1},{nullptr,0xB6,1},{nullptr,0xB7,1},{nullptr,0xB8,1},{nullptr,0xB9,1},{nullptr,0xBA,1} },
    { {nullptr,0xBB,1},{nullptr,0xBC,1},{nullptr,0xBD,1},{nullptr,0xBE,1},{nullptr,0xBF,1},{nullptr,0xC0,1},{nullptr,0xC1,1},{nullptr,0xC2,1},{nullptr,0xC3,1},{nullptr,0xC4,1} },
    { {nullptr,0xC5,1},{nullptr,0xC6,1},{nullptr,0xC7,1},{nullptr,0xC8,1},{nullptr,0xC9,1},{nullptr,0xCF,1},{nullptr,0xD0,1},{nullptr,0xD1,1},{nullptr,0xD2,1},{nullptr,0xD3,1} },
    { {nullptr,0xD4,1},{nullptr,0xD5,1},{nullptr,0xD6,1},{nullptr,0xD7,1},{nullptr,0xD8,1},{nullptr,0xD9,1},{nullptr,0xDA,1},{nullptr,0xDB,1},{"BS",8,2},{nullptr,0,0} },
    { {"KN2",VK_KANA,2},{"ESC",27,1},{nullptr,0xDE,1},{nullptr,0xDF,1},{nullptr,0xB0,1},{"SPC",' ',1},{"ENT",'\n',2},{nullptr,0xAF,1},{nullptr,0,0} }
  },
  // Page 3: KANA2 (ハ-ホ, ワヲン, 小文字, 句読点, 絵文字)
  {
    { {nullptr,0xCA,1},{nullptr,0xCB,1},{nullptr,0xCC,1},{nullptr,0xCD,1},{nullptr,0xCE,1},{nullptr,0xDC,1},{nullptr,0xA6,1},{nullptr,0xDD,1},{nullptr,0xA7,1},{nullptr,0xA8,1} },
    { {nullptr,0xA9,1},{nullptr,0xAA,1},{nullptr,0xAB,1},{nullptr,0xAC,1},{nullptr,0xAD,1},{nullptr,0xAE,1},{nullptr,0xAF,1},{nullptr,0xB0,1},{nullptr,0xDE,1},{nullptr,0xDF,1} },
    { {nullptr,0xA1,1},{nullptr,0xA2,1},{nullptr,0xA3,1},{nullptr,0xA4,1},{nullptr,0xA5,1},{nullptr,0xE0,1},{nullptr,0xE1,1},{nullptr,0xE2,1},{nullptr,0xE3,1},{nullptr,0xE4,1} },
    { {nullptr,0xE5,1},{nullptr,0xE6,1},{nullptr,0xE7,1},{nullptr,0xE8,1},{nullptr,0xE9,1},{nullptr,0xEA,1},{nullptr,0xEB,1},{nullptr,0xEC,1},{"BS",8,2},{nullptr,0,0} },
    { {"IJS",VK_KANA,2},{"ESC",27,1},{nullptr,0xED,1},{nullptr,0xEE,1},{nullptr,0xEF,1},{"SPC",' ',1},{"ENT",'\n',2},{nullptr,0xF0,1},{nullptr,0,0} }
  },
  // Page 4: IJ_SYM (0x80..0x9F + 0xF1..0xFF)
  {
    { {nullptr,0x80,1},{nullptr,0x81,1},{nullptr,0x82,1},{nullptr,0x83,1},{nullptr,0x84,1},{nullptr,0x85,1},{nullptr,0x86,1},{nullptr,0x87,1},{nullptr,0x88,1},{nullptr,0x89,1} },
    { {nullptr,0x8A,1},{nullptr,0x8B,1},{nullptr,0x8C,1},{nullptr,0x8D,1},{nullptr,0x8E,1},{nullptr,0x8F,1},{nullptr,0x90,1},{nullptr,0x91,1},{nullptr,0x92,1},{nullptr,0x93,1} },
    { {nullptr,0x94,1},{nullptr,0x95,1},{nullptr,0x96,1},{nullptr,0x97,1},{nullptr,0x98,1},{nullptr,0x99,1},{nullptr,0x9A,1},{nullptr,0x9B,1},{nullptr,0x9C,1},{nullptr,0x9D,1} },
    { {nullptr,0x9E,1},{nullptr,0x9F,1},{nullptr,0xF1,1},{nullptr,0xF2,1},{nullptr,0xF3,1},{nullptr,0xF4,1},{nullptr,0xF5,1},{nullptr,0xF6,1},{"BS",8,2},{nullptr,0,0} },
    { {"ABC",VK_KANA,2},{"ESC",27,1},{nullptr,0xF7,1},{nullptr,0xF8,1},{nullptr,0xF9,1},{"SPC",' ',1},{"ENT",'\n',2},{nullptr,0xFA,1},{nullptr,0,0} }
  }
};

static const VKeyItem kCalcRows[4][5] = {
  { {"7",'7',1},{"8",'8',1},{"9",'9',1},{"/",'/',1},{"BS",8,1} },
  { {"4",'4',1},{"5",'5',1},{"6",'6',1},{"*",'*',1},{"ESC",27,1} },
  { {"1",'1',1},{"2",'2',1},{"3",'3',1},{"-",'-',1},{"SPC",' ',1} },
  { {"0",'0',1},{".",'.',1},{"?",'?',1},{"+",'+',1},{"ENT",'\n',1} }
};

static void draw_ij_glyph_centered(int cx, int cy, int max_h, uint8_t ch, uint16_t col) {
  const uint8_t* font_rom = ij_get_font_rom();
  if (!font_rom) return;
  const uint8_t* g = &font_rom[(int)ch * 8];
  int scale = (max_h >= 20) ? 2 : 1;
  int x0 = cx - 4 * scale;
  int y0 = cy - 4 * scale;
  for (int row = 0; row < 8; row++) {
    uint8_t bits = g[row];
    if (!bits) continue;
    for (int c = 0; c < 8; c++) {
      if (bits & (0x80 >> c)) {
        if (scale == 1) IJ_DISPLAY.drawPixel(x0 + c, y0 + row, col);
        else IJ_DISPLAY.fillRect(x0 + c * 2, y0 + row * 2, 2, 2, col);
      }
    }
  }
}

static void draw_dpad_cross(const VPadRect rects[4], const ij_gj_ui_t& ui) {
  uint16_t dpad_col = IJ_DISPLAY.color565(42, 46, 56);
  uint16_t dpad_edge = IJ_DISPLAY.color565(120, 128, 145);
  for (int i = 0; i < 4; i++) {
    IJ_DISPLAY.fillRoundRect(rects[i].x, rects[i].y, rects[i].w, rects[i].h, 3, dpad_col);
    IJ_DISPLAY.drawRoundRect(rects[i].x, rects[i].y, rects[i].w, rects[i].h, 3, dpad_edge);
    IJ_DISPLAY.setFont(&fonts::Font0);
    IJ_DISPLAY.setTextSize(1);
    IJ_DISPLAY.setTextColor(TFT_LIGHTGREY, dpad_col);
    IJ_DISPLAY.drawCenterString(ui.pad_labels[i], rects[i].x + rects[i].w / 2, rects[i].y + rects[i].h / 2 - 4);
  }
  int cx = rects[2].x + rects[2].w;
  int cy = rects[0].y + rects[0].h;
  IJ_DISPLAY.fillRect(cx, cy, rects[0].w, rects[2].h, dpad_col);
  IJ_DISPLAY.drawCircle(cx + rects[0].w / 2, cy + rects[2].h / 2, rects[0].w / 3, dpad_edge);
}

static void ij_vpad_draw(int w, int h, int dst_x, int dst_y, int dst_w, int dst_h, const ij_gj_ui_t& ui) {
  if (ui.pad_mode == 0) return;
  if (ui.pad_mode <= 2) {
    VPadRect rects[6];
    calc_vpad_rects(w, h, dst_x, dst_y, dst_w, dst_h, ui, rects);
    IJ_DISPLAY.setFont(&fonts::Font0);
    IJ_DISPLAY.setTextSize(1);
    for (int i = 0; i < 6; i++) {
      uint16_t fill = (i >= 4) ? IJ_DISPLAY.color565(160, 40, 70) : IJ_DISPLAY.color565(55, 62, 78);
      uint16_t edge = IJ_DISPLAY.color565(180, 190, 210);
      IJ_DISPLAY.fillRoundRect(rects[i].x, rects[i].y, rects[i].w, rects[i].h, 4, fill);
      IJ_DISPLAY.drawRoundRect(rects[i].x, rects[i].y, rects[i].w, rects[i].h, 4, edge);
      IJ_DISPLAY.setTextColor(TFT_WHITE, fill);
      IJ_DISPLAY.drawCenterString(ui.pad_labels[i], rects[i].x + rects[i].w / 2, rects[i].y + rects[i].h / 2 - 4);
    }
    return;
  }

  if (ui.pad_mode == 5) {
    VPadRect rects[8];
    calc_gb_rects(w, h, dst_x, dst_y, dst_w, dst_h, ui, rects);
    draw_dpad_cross(rects, ui);

    uint16_t ab_col = IJ_DISPLAY.color565(168, 32, 82);
    uint16_t ab_edge = IJ_DISPLAY.color565(225, 160, 185);
    for (int i = 4; i <= 5; i++) {
      int rx = rects[i].x + rects[i].w / 2;
      int ry = rects[i].y + rects[i].h / 2;
      int rr = rects[i].w / 2;
      IJ_DISPLAY.fillCircle(rx, ry, rr, ab_col);
      IJ_DISPLAY.drawCircle(rx, ry, rr, ab_edge);
      IJ_DISPLAY.setFont(&fonts::Font0);
      IJ_DISPLAY.setTextSize(1);
      IJ_DISPLAY.setTextColor(TFT_WHITE, ab_col);
      IJ_DISPLAY.drawCenterString(ui.pad_labels[i], rx, ry - 4);
    }

    uint16_t sys_col = IJ_DISPLAY.color565(75, 80, 92);
    const char* slabels[2] = {"ESC", "ENT"};
    for (int i = 6; i < 8; i++) {
      IJ_DISPLAY.fillRoundRect(rects[i].x, rects[i].y, rects[i].w, rects[i].h, 7, sys_col);
      IJ_DISPLAY.drawRoundRect(rects[i].x, rects[i].y, rects[i].w, rects[i].h, 7, TFT_SILVER);
      IJ_DISPLAY.setFont(&fonts::Font0);
      IJ_DISPLAY.setTextSize(1);
      IJ_DISPLAY.setTextColor(TFT_WHITE, sys_col);
      IJ_DISPLAY.drawCenterString(slabels[i - 6], rects[i].x + rects[i].w / 2, rects[i].y + rects[i].h / 2 - 4);
    }
    return;
  }

  if (ui.pad_mode == 6) {
    VPadRect rects[10];
    calc_ps_rects(w, h, dst_x, dst_y, dst_w, dst_h, ui, rects);
    draw_dpad_cross(rects, ui);

    uint16_t bg_btn = IJ_DISPLAY.color565(42, 46, 56);
    uint16_t edge = IJ_DISPLAY.color565(135, 145, 165);
    const uint16_t sym_cols[4] = {
      IJ_DISPLAY.color565(235, 85, 90),   // 4: Circle (Red)
      IJ_DISPLAY.color565(85, 155, 240),  // 5: Cross (Blue)
      IJ_DISPLAY.color565(215, 110, 185), // 6: Square (Pink)
      IJ_DISPLAY.color565(70, 205, 130)   // 7: Triangle (Green)
    };
    const char* def_labels[4] = {"A", "B", "X", "Y"};
    for (int i = 4; i <= 7; i++) {
      int rx = rects[i].x + rects[i].w / 2;
      int ry = rects[i].y + rects[i].h / 2;
      int rr = rects[i].w / 2;
      int s = rr - 6;
      if (s < 4) s = 4;
      uint16_t scol = sym_cols[i - 4];
      IJ_DISPLAY.fillCircle(rx, ry, rr, bg_btn);
      IJ_DISPLAY.drawCircle(rx, ry, rr, edge);
      if (strcmp(ui.pad_labels[i], def_labels[i - 4]) == 0) {
        if (i == 4) {
          IJ_DISPLAY.drawCircle(rx, ry, s, scol);
          IJ_DISPLAY.drawCircle(rx, ry, s - 1, scol);
        } else if (i == 5) {
          IJ_DISPLAY.drawLine(rx - s, ry - s, rx + s, ry + s, scol);
          IJ_DISPLAY.drawLine(rx - s, ry + s, rx + s, ry - s, scol);
        } else if (i == 6) {
          IJ_DISPLAY.drawRect(rx - s, ry - s, s * 2 + 1, s * 2 + 1, scol);
        } else {
          IJ_DISPLAY.drawTriangle(rx, ry - s, rx - s, ry + s, rx + s, ry + s, scol);
        }
      } else {
        IJ_DISPLAY.setFont(&fonts::Font0);
        IJ_DISPLAY.setTextSize(1);
        IJ_DISPLAY.setTextColor(scol, bg_btn);
        IJ_DISPLAY.drawCenterString(ui.pad_labels[i], rx, ry - 4);
      }
    }

    uint16_t sys_col = IJ_DISPLAY.color565(75, 80, 92);
    const char* slabels[2] = {"ESC", "ENT"};
    for (int i = 8; i < 10; i++) {
      IJ_DISPLAY.fillRoundRect(rects[i].x, rects[i].y, rects[i].w, rects[i].h, 7, sys_col);
      IJ_DISPLAY.drawRoundRect(rects[i].x, rects[i].y, rects[i].w, rects[i].h, 7, TFT_SILVER);
      IJ_DISPLAY.setFont(&fonts::Font0);
      IJ_DISPLAY.setTextSize(1);
      IJ_DISPLAY.setTextColor(TFT_WHITE, sys_col);
      IJ_DISPLAY.drawCenterString(slabels[i - 8], rects[i].x + rects[i].w / 2, rects[i].y + rects[i].h / 2 - 4);
    }
    return;
  }

  if (ui.pad_mode == 7) {
    VPadRect rects[4];
    calc_simple_rects(w, h, dst_x, dst_y, dst_w, dst_h, ui, rects);
    const uint16_t cols[2] = {
      IJ_DISPLAY.color565(25, 118, 210),
      IJ_DISPLAY.color565(200, 45, 55)
    };
    const uint16_t edges[2] = {
      IJ_DISPLAY.color565(135, 200, 255),
      IJ_DISPLAY.color565(255, 155, 165)
    };
    for (int i = 0; i < 2; i++) {
      int rx = rects[i].x + rects[i].w / 2;
      int ry = rects[i].y + rects[i].h / 2;
      int rr = rects[i].w / 2;
      IJ_DISPLAY.fillCircle(rx, ry, rr, cols[i]);
      IJ_DISPLAY.drawCircle(rx, ry, rr, edges[i]);
      IJ_DISPLAY.setFont(&fonts::Font0);
      IJ_DISPLAY.setTextSize(1);
      IJ_DISPLAY.setTextColor(TFT_WHITE, cols[i]);
      IJ_DISPLAY.drawCenterString(ui.pad_labels[i + 2], rx, ry - 4);
    }
    const char* slabels[2] = {"SELECT", "START"};
    const uint16_t scols[2] = {
      IJ_DISPLAY.color565(75, 80, 92),
      IJ_DISPLAY.color565(20, 120, 110)
    };
    for (int i = 2; i < 4; i++) {
      IJ_DISPLAY.fillRoundRect(rects[i].x, rects[i].y, rects[i].w, rects[i].h, 4, scols[i - 2]);
      IJ_DISPLAY.drawRoundRect(rects[i].x, rects[i].y, rects[i].w, rects[i].h, 4, TFT_SILVER);
      IJ_DISPLAY.setFont(&fonts::Font0);
      IJ_DISPLAY.setTextSize(1);
      IJ_DISPLAY.setTextColor(TFT_WHITE, scols[i - 2]);
      IJ_DISPLAY.drawCenterString(slabels[i - 2], rects[i].x + rects[i].w / 2, rects[i].y + rects[i].h / 2 - 4);
    }
    return;
  }

  if (ui.pad_mode == 8) {
    VPadRect rects[12];
    calc_joycon_rects(w, h, dst_x, dst_y, dst_w, dst_h, ui, rects);
    uint16_t jc_btn = IJ_DISPLAY.color565(38, 42, 50);
    uint16_t jc_cap = IJ_DISPLAY.color565(56, 62, 74);
    uint16_t jc_edge = IJ_DISPLAY.color565(135, 145, 165);
    // D-pad 4 round buttons with direction triangles
    for (int i = 0; i < 4; i++) {
      int rx = rects[i].x + rects[i].w / 2;
      int ry = rects[i].y + rects[i].h / 2;
      int rr = rects[i].w / 2;
      IJ_DISPLAY.fillCircle(rx, ry, rr, jc_btn);
      IJ_DISPLAY.drawCircle(rx, ry, rr, jc_edge);
      int ts = rr / 2;
      if (ts < 3) ts = 3;
      if (i == 0) IJ_DISPLAY.fillTriangle(rx, ry - ts, rx - ts, ry + ts / 2, rx + ts, ry + ts / 2, TFT_LIGHTGREY);
      else if (i == 1) IJ_DISPLAY.fillTriangle(rx, ry + ts, rx - ts, ry - ts / 2, rx + ts, ry - ts / 2, TFT_LIGHTGREY);
      else if (i == 2) IJ_DISPLAY.fillTriangle(rx - ts, ry, rx + ts / 2, ry - ts, rx + ts / 2, ry + ts, TFT_LIGHTGREY);
      else IJ_DISPLAY.fillTriangle(rx + ts, ry, rx - ts / 2, ry - ts, rx - ts / 2, ry + ts, TFT_LIGHTGREY);
    }
    // Right 4 face buttons (A, B, Y, X)
    const char* face_labels[4] = {"A", "B", "Y", "X"};
    for (int i = 4; i <= 7; i++) {
      int rx = rects[i].x + rects[i].w / 2;
      int ry = rects[i].y + rects[i].h / 2;
      int rr = rects[i].w / 2;
      IJ_DISPLAY.fillCircle(rx, ry, rr, jc_btn);
      IJ_DISPLAY.drawCircle(rx, ry, rr, jc_edge);
      IJ_DISPLAY.setFont(&fonts::Font0);
      IJ_DISPLAY.setTextSize(1);
      IJ_DISPLAY.setTextColor(TFT_WHITE, jc_btn);
      IJ_DISPLAY.drawCenterString(face_labels[i - 4], rx, ry - 4);
    }
    // Left & Right large stick-replacement round buttons
    const char* big_labels[2] = {"SPC", "Z"};
    for (int i = 8; i <= 9; i++) {
      int rx = rects[i].x + rects[i].w / 2;
      int ry = rects[i].y + rects[i].h / 2;
      int rr = rects[i].w / 2;
      IJ_DISPLAY.fillCircle(rx, ry, rr, jc_btn);
      IJ_DISPLAY.drawCircle(rx, ry, rr, jc_edge);
      IJ_DISPLAY.fillCircle(rx, ry, rr - 5, jc_cap);
      IJ_DISPLAY.drawCircle(rx, ry, rr - 5, jc_edge);
      IJ_DISPLAY.setFont(&fonts::Font0);
      IJ_DISPLAY.setTextSize(1);
      IJ_DISPLAY.setTextColor(TFT_WHITE, jc_cap);
      IJ_DISPLAY.drawCenterString(big_labels[i - 8], rx, ry - 4);
    }
    // - (ESC) and + (ENT) small buttons
    const char* pm_labels[2] = {"-", "+"};
    for (int i = 10; i <= 11; i++) {
      IJ_DISPLAY.fillRoundRect(rects[i].x, rects[i].y, rects[i].w, rects[i].h, 4, jc_btn);
      IJ_DISPLAY.drawRoundRect(rects[i].x, rects[i].y, rects[i].w, rects[i].h, 4, jc_edge);
      IJ_DISPLAY.setFont(&fonts::Font0);
      IJ_DISPLAY.setTextSize(1);
      IJ_DISPLAY.setTextColor(TFT_WHITE, jc_btn);
      IJ_DISPLAY.drawCenterString(pm_labels[i - 10], rects[i].x + rects[i].w / 2, rects[i].y + rects[i].h / 2 - 4);
    }
    return;
  }

  int py, ph;
  get_bottom_panel_area(w, h, dst_y, dst_h, ui, &py, &ph);
  IJ_DISPLAY.setFont(&fonts::Font0);
  IJ_DISPLAY.setTextSize(1);

  if (ui.pad_mode == 3) {
    int rows = 5;
    int gap = (ph < 105) ? 2 : 3;
    int kh = (ph - gap * (rows + 1)) / rows;
    if (kh < 12) kh = 12;
    int unit_w = (w - 8 - gap * 9) / 10;
    if (unit_w < 16) unit_w = 16;
    int total_row_w = unit_w * 10 + gap * 9;
    int x0 = (w - total_row_w) / 2;
    uint8_t page = (g_vpad_kbd_page < 5) ? g_vpad_kbd_page : 0;

    for (int r = 0; r < rows; r++) {
      int kx = x0;
      int ky = py + gap + r * (kh + gap);
      for (int c = 0; c < 10 && (kKbdPages[page][r][c].label != nullptr || kKbdPages[page][r][c].code != 0); c++) {
        int cols = kKbdPages[page][r][c].cols;
        int kw = unit_w * cols + gap * (cols - 1);
        uint8_t code = kKbdPages[page][r][c].code;
        uint16_t fill = IJ_DISPLAY.color565(50, 56, 70);
        if (code == VK_SHIFT && page == 1) fill = IJ_DISPLAY.color565(50, 120, 190);
        else if (code == VK_KANA) fill = IJ_DISPLAY.color565(85, 80, 155);
        else if (code == '\n') fill = IJ_DISPLAY.color565(45, 115, 70);
        else if (code == 27 || code == 8) fill = IJ_DISPLAY.color565(135, 55, 60);
        IJ_DISPLAY.fillRoundRect(kx, ky, kw, kh, 4, fill);
        IJ_DISPLAY.drawRoundRect(kx, ky, kw, kh, 4, IJ_DISPLAY.color565(150, 160, 180));
        if (kKbdPages[page][r][c].label != nullptr) {
          IJ_DISPLAY.setTextColor(TFT_WHITE, fill);
          IJ_DISPLAY.drawCenterString(kKbdPages[page][r][c].label, kx + kw / 2, ky + kh / 2 - 4);
        } else {
          draw_ij_glyph_centered(kx + kw / 2, ky + kh / 2, kh, code, TFT_WHITE);
        }
        kx += kw + gap;
      }
    }
    return;
  }

  if (ui.pad_mode == 4) {
    int rows = 4, cols = 5, gap = 4;
    int kw = (w - 12 - gap * (cols - 1)) / cols;
    int kh = (ph - gap * (rows + 1)) / rows;
    int x0 = (w - (kw * cols + gap * (cols - 1))) / 2;
    for (int r = 0; r < rows; r++) {
      for (int c = 0; c < cols; c++) {
        int kx = x0 + c * (kw + gap);
        int ky = py + gap + r * (kh + gap);
        uint8_t code = kCalcRows[r][c].code;
        uint16_t fill = (c < 3 && (r < 3 || c == 0)) ? IJ_DISPLAY.color565(62, 68, 84) : IJ_DISPLAY.color565(45, 82, 115);
        if (code == '\n') fill = IJ_DISPLAY.color565(45, 115, 70);
        else if (code == 27 || code == 8) fill = IJ_DISPLAY.color565(135, 55, 60);
        IJ_DISPLAY.fillRoundRect(kx, ky, kw, kh, 5, fill);
        IJ_DISPLAY.drawRoundRect(kx, ky, kw, kh, 5, IJ_DISPLAY.color565(165, 175, 195));
        IJ_DISPLAY.setTextColor(TFT_WHITE, fill);
        IJ_DISPLAY.drawCenterString(kCalcRows[r][c].label, kx + kw / 2, ky + kh / 2 - 4);
      }
    }
  }
}

static bool ij_vpad_touch(bool tdown, int tx, int ty, int w, int h, int dst_x, int dst_y, int dst_w, int dst_h,
                          const ij_gj_ui_t& ui, bool* need_redraw) {
  static int s_prev_id = -1;
  static uint32_t s_next_ms = 0;
  *need_redraw = false;

  if (!tdown || ui.pad_mode == 0) {
    s_prev_id = -1;
    ij_set_virtual_btn(0);
    return false;
  }

  int hit_id = -1;
  uint8_t key_code = 0;
  bool is_btn = false;

  if (ui.pad_mode <= 2) {
    int idx = hit_test_vpad(tx, ty, w, h, dst_x, dst_y, dst_w, dst_h, ui);
    if (idx >= 0) {
      hit_id = idx;
      key_code = ui.pad_keys[idx];
      is_btn = (idx == 5);
    }
  } else if (ui.pad_mode == 5) {
    VPadRect rects[8];
    calc_gb_rects(w, h, dst_x, dst_y, dst_w, dst_h, ui, rects);
    for (int i = 0; i < 8; i++) {
      if (tx >= rects[i].x && tx < rects[i].x + rects[i].w &&
          ty >= rects[i].y && ty < rects[i].y + rects[i].h) {
        hit_id = i;
        if (i < 6) {
          key_code = ui.pad_keys[i];
          is_btn = (i == 5);
        } else if (i == 6) {
          key_code = 27;
        } else {
          key_code = '\n';
        }
        break;
      }
    }
  } else if (ui.pad_mode == 6) {
    VPadRect rects[10];
    calc_ps_rects(w, h, dst_x, dst_y, dst_w, dst_h, ui, rects);
    for (int i = 0; i < 10; i++) {
      if (tx >= rects[i].x && tx < rects[i].x + rects[i].w &&
          ty >= rects[i].y && ty < rects[i].y + rects[i].h) {
        hit_id = i;
        if (i < 8) {
          key_code = ui.pad_keys[i];
          is_btn = (i == 5);
        } else if (i == 8) {
          key_code = 27;
        } else {
          key_code = '\n';
        }
        break;
      }
    }
  } else if (ui.pad_mode == 7) {
    VPadRect rects[4];
    calc_simple_rects(w, h, dst_x, dst_y, dst_w, dst_h, ui, rects);
    for (int i = 0; i < 4; i++) {
      if (tx >= rects[i].x && tx < rects[i].x + rects[i].w &&
          ty >= rects[i].y && ty < rects[i].y + rects[i].h) {
        hit_id = i;
        if (i == 0) key_code = ui.pad_keys[2];
        else if (i == 1) key_code = ui.pad_keys[3];
        else if (i == 2) key_code = 27;
        else key_code = '\n';
        break;
      }
    }
  } else if (ui.pad_mode == 8) {
    VPadRect rects[12];
    calc_joycon_rects(w, h, dst_x, dst_y, dst_w, dst_h, ui, rects);
    for (int i = 0; i < 12; i++) {
      if (tx >= rects[i].x && tx < rects[i].x + rects[i].w &&
          ty >= rects[i].y && ty < rects[i].y + rects[i].h) {
        hit_id = i;
        if (i < 8) {
          key_code = ui.pad_keys[i];
          is_btn = (i == 5);
        } else if (i == 8) {
          key_code = ' ';
        } else if (i == 9) {
          key_code = 'Z';
          is_btn = true;
        } else if (i == 10) {
          key_code = 27;
        } else {
          key_code = '\n';
        }
        break;
      }
    }
  } else if (ui.pad_mode == 3) {
    int py, ph;
    get_bottom_panel_area(w, h, dst_y, dst_h, ui, &py, &ph);
    int rows = 5;
    int gap = (ph < 105) ? 2 : 3;
    int kh = (ph - gap * (rows + 1)) / rows;
    if (kh < 12) kh = 12;
    int unit_w = (w - 8 - gap * 9) / 10;
    if (unit_w < 16) unit_w = 16;
    int total_row_w = unit_w * 10 + gap * 9;
    int x0 = (w - total_row_w) / 2;
    uint8_t page = (g_vpad_kbd_page < 5) ? g_vpad_kbd_page : 0;
    for (int r = 0; r < rows && hit_id < 0; r++) {
      int kx = x0;
      int ky = py + gap + r * (kh + gap);
      for (int c = 0; c < 10 && (kKbdPages[page][r][c].label != nullptr || kKbdPages[page][r][c].code != 0); c++) {
        int cols = kKbdPages[page][r][c].cols;
        int kw = unit_w * cols + gap * (cols - 1);
        if (tx >= kx && tx < kx + kw && ty >= ky && ty < ky + kh) {
          hit_id = r * 16 + c;
          key_code = kKbdPages[page][r][c].code;
          break;
        }
        kx += kw + gap;
      }
    }
  } else if (ui.pad_mode == 4) {
    int py, ph;
    get_bottom_panel_area(w, h, dst_y, dst_h, ui, &py, &ph);
    int rows = 4, cols = 5, gap = 4;
    int kw = (w - 12 - gap * (cols - 1)) / cols;
    int kh = (ph - gap * (rows + 1)) / rows;
    int x0 = (w - (kw * cols + gap * (cols - 1))) / 2;
    for (int r = 0; r < rows && hit_id < 0; r++) {
      for (int c = 0; c < cols; c++) {
        int kx = x0 + c * (kw + gap);
        int ky = py + gap + r * (kh + gap);
        if (tx >= kx && tx < kx + kw && ty >= ky && ty < ky + kh) {
          hit_id = r * 16 + c;
          key_code = kCalcRows[r][c].code;
          break;
        }
      }
    }
  }

  ij_set_virtual_btn(is_btn ? 1 : 0);
  if (hit_id >= 0) {
    uint32_t now_ms = millis();
    if (key_code == VK_SHIFT) {
      if (hit_id != s_prev_id) {
        g_vpad_kbd_page = (g_vpad_kbd_page == 0) ? 1 : 0;
        *need_redraw = true;
      }
    } else if (key_code == VK_KANA) {
      if (hit_id != s_prev_id) {
        if (g_vpad_kbd_page < 2) g_vpad_kbd_page = 2;
        else if (g_vpad_kbd_page == 2) g_vpad_kbd_page = 3;
        else if (g_vpad_kbd_page == 3) g_vpad_kbd_page = 4;
        else g_vpad_kbd_page = 0;
        *need_redraw = true;
      }
    } else if (key_code > 0 && (hit_id != s_prev_id || now_ms >= s_next_ms)) {
      ij_push_key(key_code);
      s_next_ms = now_ms + ((hit_id != s_prev_id) ? 350 : 90);
    }
    s_prev_id = hit_id;
    return true;
  }
  s_prev_id = -1;
  return false;
}

#endif // __IJ_VPAD_UI_H__
