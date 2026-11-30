#include <Arduino.h>
#include "src/board_config.h"
#include "src/ij_micjack.h"

#if IJ_HAS_LCD
#include <M5Unified.h>
static M5Canvas g_canvas(&M5.Display);
static uint8_t g_prev_vram[32 * 24];
static int g_prev_cx = -1;
static int g_prev_cy = -1;
static bool g_prev_blink = false;
static uint32_t g_prev_led = 0xFFFFFFFF;
#endif

extern "C" {
  void ichigojam_main(void);
  void ij_led_set(int st);
  const uint8_t* ij_get_vram(void);
  int ij_get_cursor_x(void);
  int ij_get_cursor_y(void);
  int ij_get_cursor_flg(void);
  uint32_t ij_get_virtual_led_rgb(void);
}

static void ij_task(void* arg) {
  (void)arg;
  while (!Serial && millis() < 5000) {
    delay(10);
  }
  delay(200);
  Serial.printf("\n[IchigoJam %s Boot]\r\n", IJ_BOARD_NAME);
  ichigojam_main();
  vTaskDelete(NULL);
}

void setup() {
#if IJ_HAS_LCD
  auto cfg = M5.config();
  M5.begin(cfg);
  M5.Display.setRotation(IJ_LCD_ROTATION);
  M5.Display.fillScreen(TFT_BLACK);
  g_canvas.setColorDepth(8);
  g_canvas.createSprite(256, 192);
  g_canvas.setFont(&fonts::Font0);
  g_canvas.setTextSize(1);
#endif
  pinMode(IJ_BTN_PIN, IJ_BTN_PULLUP ? INPUT_PULLUP : INPUT);
  ij_led_set(0);
  ij_micjack_init();
  Serial.begin(115200);
  delay(500);
  xTaskCreate(ij_task, "ij_task", 24576, NULL, 1, NULL);
}

void loop() {
  ij_micjack_loop();
#if IJ_HAS_LCD
  M5.update();
  const uint8_t* v = ij_get_vram();
  if (v) {
    int cx = ij_get_cursor_x();
    int cy = ij_get_cursor_y();
    bool blink = ij_get_cursor_flg() && ((millis() / 400) % 2 == 0);
    uint32_t led_rgb = ij_get_virtual_led_rgb();
    if (memcmp(g_prev_vram, v, sizeof(g_prev_vram)) != 0 ||
        cx != g_prev_cx || cy != g_prev_cy || blink != g_prev_blink ||
        led_rgb != g_prev_led) {
      memcpy(g_prev_vram, v, sizeof(g_prev_vram));
      g_prev_cx = cx;
      g_prev_cy = cy;
      g_prev_blink = blink;
      g_prev_led = led_rgb;

      g_canvas.fillSprite(TFT_BLACK);
      for (int y = 0; y < 24; y++) {
        for (int x = 0; x < 32; x++) {
          uint8_t ch = v[y * 32 + x];
          bool is_cur = blink && (x == cx && y == cy);
          if (is_cur) {
            g_canvas.fillRect(x * 8, y * 8, 8, 8, TFT_WHITE);
            g_canvas.setTextColor(TFT_BLACK, TFT_WHITE);
          } else {
            g_canvas.setTextColor(TFT_WHITE, TFT_BLACK);
          }
          if (ch >= 0x20 && ch <= 0x7E) {
            g_canvas.drawChar((char)ch, x * 8 + 1, y * 8);
          } else if (ch != 0 && ch != ' ') {
            g_canvas.drawChar('.', x * 8 + 1, y * 8);
          }
        }
      }

      int w = M5.Display.width();
      int h = M5.Display.height();
      if (w >= 256 && h >= 192) {
        g_canvas.pushSprite((w - 256) / 2, (h - 192) / 2);
      } else {
        float sx = (float)w / 256.0f;
        float sy = (float)h / 192.0f;
        float scale = (sx < sy) ? sx : sy;
        g_canvas.pushRotateZoom(w / 2.0f, h / 2.0f, 0.0f, scale, scale);
      }

#if IJ_LED_TYPE == IJ_LED_TYPE_VIRTUAL
      uint16_t c565 = M5.Display.color565((led_rgb >> 16) & 0xFF, (led_rgb >> 8) & 0xFF, led_rgb & 0xFF);
      M5.Display.fillCircle(w - 6, 6, 4, led_rgb ? c565 : TFT_DARKGREY);
#endif
    }
  }
  delay(33);
#else
  delay(10);
#endif
}
