#include <Arduino.h>
#include <Preferences.h>
#include <Wire.h>
#include <SPIFFS.h>
#include "board_config.h"
#ifndef IJ_4K_MODE
#define IJ_4K_MODE 0
#endif
#include "ij_micjack.h"
#if IJ_HAS_LCD || defined(IJ_USE_M5_SPEAKER)
#include <M5Unified.h>
#endif

static Preferences g_prefs;

#if defined(CONFIG_IDF_TARGET_ESP32C3)
static const uint8_t kBuzzerChannel = 5;
#else
static const uint8_t kBuzzerChannel = 6; // Avoid LEDC ch 7 used by M5GFX Light_PWM backlight
#endif

static bool g_pwm_active[6] = {false};
static bool g_out_active[6] = {false};
static bool g_wire_begun = false;
static bool g_cardkb_present = false;
static uint32_t g_cardkb_last_ms = 0;
static bool g_boot_btn_pressed = false;
#if IJ_HAS_HAT_I2C
static bool g_hat_cardkb_present = false;
static bool g_hat_joyc_present = false;
static uint8_t g_joyc_adc[5] = {100, 100, 100, 100, 0};
static uint32_t g_hat_probe_start_ms = 0;
static uint32_t g_hat_last_probe_ms = 0;

static inline void hat_sda_high(void) { pinMode(IJ_HAT_I2C_SDA, INPUT_PULLUP); }
static inline void hat_sda_low(void)  { digitalWrite(IJ_HAT_I2C_SDA, LOW); pinMode(IJ_HAT_I2C_SDA, OUTPUT); }
static inline void hat_scl_low(void)  { digitalWrite(IJ_HAT_I2C_SCL, LOW); pinMode(IJ_HAT_I2C_SCL, OUTPUT); }
static inline void hat_delay(void)    { delayMicroseconds(5); }

static void hat_scl_high(void) {
  pinMode(IJ_HAT_I2C_SCL, INPUT_PULLUP);
  uint32_t t0 = micros();
  while (digitalRead(IJ_HAT_I2C_SCL) == LOW && (micros() - t0) < 500) {}
}

static void hat_i2c_start(void) {
  hat_sda_high(); hat_scl_high(); hat_delay();
  hat_sda_low(); hat_delay();
  hat_scl_low(); hat_delay();
}

static void hat_i2c_stop(void) {
  hat_sda_low(); hat_delay();
  hat_scl_high(); hat_delay();
  hat_sda_high(); hat_delay();
}

static bool hat_i2c_write_byte(uint8_t b) {
  for (int i = 0; i < 8; i++) {
    if (b & 0x80) hat_sda_high(); else hat_sda_low();
    hat_delay();
    hat_scl_high(); hat_delay();
    hat_scl_low();
    b <<= 1;
  }
  hat_sda_high(); hat_delay();
  hat_scl_high(); hat_delay();
  bool ack = (digitalRead(IJ_HAT_I2C_SDA) == LOW);
  hat_scl_low(); hat_delay();
  return ack;
}

static uint8_t hat_i2c_read_byte(bool ack) {
  uint8_t b = 0;
  hat_sda_high();
  for (int i = 0; i < 8; i++) {
    hat_delay();
    hat_scl_high(); hat_delay();
    b = (uint8_t)((b << 1) | (digitalRead(IJ_HAT_I2C_SDA) ? 1 : 0));
    hat_scl_low();
  }
  if (ack) hat_sda_low(); else hat_sda_high();
  hat_delay();
  hat_scl_high(); hat_delay();
  hat_scl_low(); hat_sda_high();
  return b;
}

static bool hat_i2c_probe(uint8_t addr) {
  hat_i2c_start();
  bool ack = hat_i2c_write_byte((uint8_t)(addr << 1));
  hat_i2c_stop();
  return ack;
}

static bool hat_i2c_read_reg(uint8_t addr, uint8_t reg, uint8_t* buf, int len) {
  hat_i2c_start();
  if (!hat_i2c_write_byte((uint8_t)(addr << 1))) { hat_i2c_stop(); return false; }
  if (!hat_i2c_write_byte(reg)) { hat_i2c_stop(); return false; }
  hat_i2c_start();
  if (!hat_i2c_write_byte((uint8_t)((addr << 1) | 1))) { hat_i2c_stop(); return false; }
  for (int i = 0; i < len; i++) {
    buf[i] = hat_i2c_read_byte(i < len - 1);
  }
  hat_i2c_stop();
  return true;
}

static bool hat_i2c_read_raw(uint8_t addr, uint8_t* buf, int len) {
  hat_i2c_start();
  if (!hat_i2c_write_byte((uint8_t)((addr << 1) | 1))) { hat_i2c_stop(); return false; }
  for (int i = 0; i < len; i++) {
    buf[i] = hat_i2c_read_byte(i < len - 1);
  }
  hat_i2c_stop();
  return true;
}

static void hat_i2c_scan_devices(void) {
  g_hat_cardkb_present = hat_i2c_probe(0x5F);
  g_hat_joyc_present = hat_i2c_probe(0x38);
  if (!g_hat_cardkb_present && !g_hat_joyc_present) {
    pinMode(IJ_HAT_I2C_SDA, INPUT);
    pinMode(IJ_HAT_I2C_SCL, INPUT);
  }
}
#endif
static SemaphoreHandle_t g_wire_mutex = NULL;

static void ensure_wire_mutex(void) {
  if (!g_wire_mutex) {
    g_wire_mutex = xSemaphoreCreateMutex();
  }
}

static void wire_lock(void) {
  ensure_wire_mutex();
  if (g_wire_mutex) xSemaphoreTake(g_wire_mutex, portMAX_DELAY);
}

static void wire_unlock(void) {
  if (g_wire_mutex) xSemaphoreGive(g_wire_mutex);
}
static bool g_uart1_begun = false;
static bool g_uart1_tx_en = false;
static bool g_uart1_rx_en = false;
static uint32_t g_uart1_baud = 115200;

static bool g_sound_init = false;
static int g_sound_freq = 0;
static bool g_sound_on = false;
static int g_sound_vol = 13; // 0..100 (default ~13% -> ~33/255)
static uint32_t g_last_psg_ms = 0;

static uint32_t g_virtual_led_rgb = 0;

#if IJ_LED_TYPE == IJ_LED_TYPE_RGB
static rmt_obj_t* g_rmt_led = NULL;
static bool g_rmt_init = false;

static void ws2812_send_grb(const uint8_t* grb, int num_leds) {
  if (num_leds <= 0 || num_leds > IJ_LED_COUNT) return;
  if (!g_rmt_init) {
    g_rmt_led = rmtInit(IJ_LED_PIN, RMT_TX_MODE, RMT_MEM_64);
    if (g_rmt_led != NULL) {
      rmtSetTick(g_rmt_led, 100);
    }
    g_rmt_init = true;
  }
  if (!g_rmt_led) return;

  rmt_data_t led_data[IJ_LED_COUNT * 24];
  int idx = 0;
  for (int p = 0; p < num_leds; p++) {
    for (int c = 0; c < 3; c++) {
      uint8_t val = grb[p * 3 + c];
      for (int bit = 7; bit >= 0; bit--) {
        if (val & (1 << bit)) {
          led_data[idx].level0 = 1;
          led_data[idx].duration0 = 8;
          led_data[idx].level1 = 0;
          led_data[idx].duration1 = 4;
        } else {
          led_data[idx].level0 = 1;
          led_data[idx].duration0 = 4;
          led_data[idx].level1 = 0;
          led_data[idx].duration1 = 8;
        }
        idx++;
      }
    }
  }
  rmtWrite(g_rmt_led, led_data, idx);
}
#endif

static uint8_t in_pin_mode(uint8_t pin) {
#if defined(CONFIG_IDF_TARGET_ESP32)
  // On classic ESP32, GPIO 34..39 are input-only without internal pull-up
  return (pin >= 34) ? INPUT : INPUT_PULLUP;
#else
  return INPUT_PULLUP;
#endif
}

static void apply_sound_vol(void) {
#if defined(IJ_USE_M5_SPEAKER)
  M5.Speaker.setVolume((uint8_t)((g_sound_vol * 255) / 100));
#endif
}

static void ensure_buzzer_init(void) {
  if (!g_sound_init) {
    if (g_prefs.begin("ichigojam", true)) {
      g_sound_vol = g_prefs.getInt("vol", 13);
      if (g_sound_vol < 0) g_sound_vol = 0;
      if (g_sound_vol > 100) g_sound_vol = 100;
      g_prefs.end();
    }
#if defined(IJ_USE_M5_SPEAKER)
    apply_sound_vol();
#elif IJ_BUZZER_PIN >= 0
    pinMode(IJ_BUZZER_PIN, OUTPUT);
    digitalWrite(IJ_BUZZER_PIN, LOW);
    ledcSetup(kBuzzerChannel, 1000, 8);
#endif
    g_sound_init = true;
  }
}

extern "C" {
  void ij_push_key(unsigned char ch);

  void ij_delay_ms(uint32_t ms) {
    delay(ms);
  }

  int ij_tick_16ms(void) {
    uint32_t now = millis();
    if (now - g_last_psg_ms >= 16) {
      g_last_psg_ms = now;
      return 1;
    }
    return 0;
  }

  void ij_poll_serial(void) {
    while (Serial.available() > 0) {
      int c = Serial.read();
      if (c >= 0) {
        ij_push_key((unsigned char)c);
      }
    }
    if (g_uart1_begun && g_uart1_rx_en) {
      while (Serial1.available() > 0) {
        int c = Serial1.read();
        if (c >= 0) {
          ij_push_key((unsigned char)c);
        }
      }
    }
  }

  void ij_serial_write_byte(uint8_t b) {
    Serial.write(b);
    if (g_uart1_begun && g_uart1_tx_en) {
      Serial1.write(b);
    }
    ij_micjack_feed_byte(b);
  }

  void ij_serial_write_bytes(const uint8_t* buf, int len) {
    Serial.write(buf, (size_t)len);
    if (g_uart1_begun && g_uart1_tx_en) {
      Serial1.write(buf, (size_t)len);
    }
    for (int i = 0; i < len; i++) {
      ij_micjack_feed_byte(buf[i]);
    }
  }

  int ij_serial_read_byte(void) {
    if (Serial.available() > 0) {
      return Serial.read();
    }
    if (g_uart1_begun && g_uart1_rx_en && Serial1.available() > 0) {
      return Serial1.read();
    }
    return -1;
  }

  void ij_uart_config(int16_t txd, int16_t rxd) {
    g_uart1_tx_en = (txd != 0);
    g_uart1_rx_en = (rxd != 0);
    if ((g_uart1_tx_en || g_uart1_rx_en) && !g_uart1_begun) {
      Serial1.begin(g_uart1_baud, SERIAL_8N1, IJ_UART_RX, IJ_UART_TX);
      g_uart1_begun = true;
    }
  }

  void ij_uart_bps(int bps) {
    if (bps > 0) {
      g_uart1_baud = (uint32_t)bps;
      if (g_uart1_begun) {
        Serial1.updateBaudRate(g_uart1_baud);
      }
    }
  }

  uint32_t ij_get_virtual_led_rgb(void) {
    return g_virtual_led_rgb;
  }

  void ij_led_set(int st) {
    uint8_t b = IJ_LED_BRIGHTNESS;
    uint8_t g = 0, r = 0, bl = 0;
    uint8_t vg = 0, vr = 0, vbl = 0;
    switch (st) {
      case 0: break;
      case 1: r = b; vr = 255; break;
      case 2: g = b; vg = 255; break;
      case 3: r = b; g = (uint8_t)(b * 3 / 4); vr = 255; vg = 192; break;
      case 4: bl = b; vbl = 255; break;
      case 5: r = b; bl = b; vr = 255; vbl = 255; break;
      case 6: g = b; bl = b; vg = 255; vbl = 255; break;
      default: r = b; g = b; bl = b; vr = 255; vg = 255; vbl = 255; break;
    }
    g_virtual_led_rgb = ((uint32_t)vr << 16) | ((uint32_t)vg << 8) | vbl;

#if IJ_LED_TYPE == IJ_LED_TYPE_RGB
    uint8_t buf[IJ_LED_COUNT * 3];
    for (int i = 0; i < IJ_LED_COUNT; i++) {
      buf[i * 3 + 0] = g;
      buf[i * 3 + 1] = r;
      buf[i * 3 + 2] = bl;
    }
    ws2812_send_grb(buf, IJ_LED_COUNT);
#elif IJ_LED_TYPE == IJ_LED_TYPE_GPIO_LOW
    pinMode(IJ_LED_PIN, OUTPUT);
    digitalWrite(IJ_LED_PIN, st ? LOW : HIGH);
#elif IJ_LED_TYPE == IJ_LED_TYPE_GPIO_HIGH
    pinMode(IJ_LED_PIN, OUTPUT);
    digitalWrite(IJ_LED_PIN, st ? HIGH : LOW);
#endif
  }

  void ij_ws_led(int nled, int repeat, const int16_t* arr, int max_len) {
    if (!arr || nled <= 0 || repeat <= 0 || max_len < 3) return;
    uint8_t g0 = (uint8_t)constrain(arr[0], 0, 255);
    uint8_t r0 = (uint8_t)constrain(arr[1], 0, 255);
    uint8_t b0 = (uint8_t)constrain(arr[2], 0, 255);
    g_virtual_led_rgb = ((uint32_t)r0 << 16) | ((uint32_t)g0 << 8) | b0;

#if IJ_LED_TYPE == IJ_LED_TYPE_RGB
    uint8_t buf[IJ_LED_COUNT * 3];
    memset(buf, 0, sizeof(buf));
    int total = 0;
    for (int r = 0; r < repeat && total < IJ_LED_COUNT; r++) {
      for (int i = 0; i < nled && total < IJ_LED_COUNT; i++) {
        int base = i * 3;
        if (base + 2 >= max_len) break;
        buf[total * 3 + 0] = (uint8_t)constrain(arr[base + 0], 0, 255);
        buf[total * 3 + 1] = (uint8_t)constrain(arr[base + 1], 0, 255);
        buf[total * 3 + 2] = (uint8_t)constrain(arr[base + 2], 0, 255);
        total++;
      }
    }
    if (total > 0) {
      ws2812_send_grb(buf, total);
    }
#endif
  }

  int ij_btn_get(void) {
#if defined(IJ_USE_M5_TOUCH_BTN)
    return M5.BtnA.isPressed() ? 1 : 0;
#else
    int b = (IJ_BTN_PIN >= 0 && digitalRead(IJ_BTN_PIN) == LOW) ? 1 : 0;
#if IJ_HAS_HAT_I2C
    if (g_hat_joyc_present && (g_joyc_adc[4] & 0x10)) b = 1;
#endif
    return b;
#endif
  }

  void ij_io_init(void) {
    for (int i = 0; i < 6; i++) {
      if (g_pwm_active[i]) {
        ledcDetachPin(kOutPins[i]);
        g_pwm_active[i] = false;
      }
      g_out_active[i] = false;
      pinMode(kOutPins[i], INPUT);
    }
    for (int i = 0; i < 4; i++) {
      pinMode(kInPins[i], in_pin_mode(kInPins[i]));
    }
    if (IJ_BTN_PIN >= 0) {
      pinMode(IJ_BTN_PIN, IJ_BTN_PULLUP ? INPUT_PULLUP : INPUT);
    }
    extern void ij_cardkb_init(void);
    ij_cardkb_init();
  }

  void ij_out_set(int port, int st) {
    if (port == 0) {
      for (int i = 0; i < 6; i++) {
        if (g_pwm_active[i]) {
          ledcDetachPin(kOutPins[i]);
          g_pwm_active[i] = false;
        }
        g_out_active[i] = true;
        pinMode(kOutPins[i], OUTPUT);
        digitalWrite(kOutPins[i], (st & (1 << i)) ? HIGH : LOW);
      }
    } else if (port >= 1 && port <= 6) {
      int idx = port - 1;
      if (g_pwm_active[idx]) {
        ledcDetachPin(kOutPins[idx]);
        g_pwm_active[idx] = false;
      }
      g_out_active[idx] = true;
      pinMode(kOutPins[idx], OUTPUT);
      digitalWrite(kOutPins[idx], st ? HIGH : LOW);
    } else if (port == 7) {
      ij_led_set(st);
    }
  }

  int ij_in_get(void) {
    int val = 0;
    for (int i = 0; i < 4; i++) {
#if defined(IJ_USE_M5_TOUCH_BTN)
      if (i == 0) {
        if (!M5.BtnB.isPressed()) val |= (1 << 0);
        continue;
      }
      if (i == 1) {
        if (!M5.BtnC.isPressed()) val |= (1 << 1);
        continue;
      }
#endif
      if ((i == 2 && g_out_active[3]) || (i == 3 && g_out_active[4])) {
        if (digitalRead(kInPins[i])) val |= (1 << i);
      } else {
        pinMode(kInPins[i], in_pin_mode(kInPins[i]));
        if (digitalRead(kInPins[i])) val |= (1 << i);
      }
    }
#if IJ_HAS_HAT_I2C
    if (g_hat_joyc_present) {
      if (g_joyc_adc[4] & 0x10) val &= ~(1 << 1); else val |= (1 << 1); // IN(2): Left stick press (active-low)
      if (g_joyc_adc[4] & 0x01) val &= ~(1 << 2); else val |= (1 << 2); // IN(3): Right stick press (active-low)
    }
#endif
    return val;
  }

  int ij_ana_get(int n) {
    if (n < 0 || n >= 6) return 0;
#if IJ_HAS_HAT_I2C
    if (g_hat_joyc_present && n < 4) {
      int v = ((int)g_joyc_adc[n] * 1023) / 200;
      return constrain(v, 0, 1023);
    }
#endif
    return analogRead(kAnaPins[n]) >> 2;
  }

  void ij_pwm_set(int port, int plen, int len) {
    if (port < 1 || port > 6) return;
    int idx = port - 1;
    uint8_t pin = kOutPins[idx];
    if (plen <= 0) {
      if (g_pwm_active[idx]) {
        ledcDetachPin(pin);
        g_pwm_active[idx] = false;
      }
      pinMode(pin, OUTPUT);
      digitalWrite(pin, LOW);
      return;
    }
    int period = (len > 0) ? len : 2000;
    uint32_t duty = (uint32_t)constrain((plen * 255) / period, 0, 255);
    if (!g_pwm_active[idx]) {
      ledcSetup(idx, 1000, 8);
      ledcAttachPin(pin, idx);
      g_pwm_active[idx] = true;
      g_out_active[idx] = true;
    }
    ledcWrite(idx, duty);
  }

  int ij_i2c_xfer(uint8_t writemode, uint16_t* param, uint8_t* ram_area, int offset_ramrom) {
    if (!param || !ram_area) return 2;
    uint8_t addr = (uint8_t)(param[0] & 0x7F);
    int cmd_off = (int)param[1] - offset_ramrom;
    int cmd_len = (int)param[2];
    int dat_off = (int)param[3] - offset_ramrom;
    int dat_len = (int)param[4];

    if (cmd_len < 0 || dat_len < 0) return 2;

    wire_lock();
    if (!g_wire_begun) {
      Wire.begin(IJ_I2C_SDA, IJ_I2C_SCL);
      g_wire_begun = true;
    }

    int ret = 1;
    if (writemode) {
      Wire.beginTransmission(addr);
      for (int i = 0; i < cmd_len; i++) {
        Wire.write(ram_area[cmd_off + i]);
      }
      for (int i = 0; i < dat_len; i++) {
        Wire.write(ram_area[dat_off + i]);
      }
      ret = (Wire.endTransmission() == 0) ? 1 : 0;
    } else {
      if (cmd_len > 0) {
        Wire.beginTransmission(addr);
        for (int i = 0; i < cmd_len; i++) {
          Wire.write(ram_area[cmd_off + i]);
        }
        if (Wire.endTransmission(false) != 0) {
          wire_unlock();
          return 0;
        }
      }
      if (dat_len > 0) {
        int got = Wire.requestFrom((int)addr, dat_len);
        if (got != dat_len) {
          wire_unlock();
          return 0;
        }
        for (int i = 0; i < dat_len && Wire.available(); i++) {
          ram_area[dat_off + i] = (uint8_t)Wire.read();
        }
      }
    }
    wire_unlock();
    return ret;
  }

  void ij_sound_init(void) {
    ensure_buzzer_init();
  }

  void ij_sound_set_vol(int vol) {
    if (vol < 0) vol = 0;
    if (vol > 100) vol = 100;
    g_sound_vol = vol;
    if (g_prefs.begin("ichigojam", false)) {
      g_prefs.putInt("vol", g_sound_vol);
      g_prefs.end();
    }
    ensure_buzzer_init();
    apply_sound_vol();
  }

  int ij_sound_get_vol(void) {
    ensure_buzzer_init();
    return g_sound_vol;
  }

  static void buzzer_play_freq(int freq) {
#if defined(IJ_USE_M5_SPEAKER)
    static bool s_prev_playing = false;
    static int s_prev_freq = 0;
    bool should_play = (g_sound_on && freq > 0 && g_sound_vol > 0);
    if (should_play) {
      if (!s_prev_playing || s_prev_freq != freq) {
        apply_sound_vol();
        M5.Speaker.setChannelVolume(0, 255);
        M5.Speaker.tone((float)freq, UINT32_MAX, 0, true);
        s_prev_playing = true;
        s_prev_freq = freq;
      }
    } else if (s_prev_playing) {
      M5.Speaker.setChannelVolume(0, 0);
      s_prev_playing = false;
      s_prev_freq = 0;
    }
#elif IJ_BUZZER_PIN >= 0
    if (g_sound_on && freq > 0 && g_sound_vol > 0) {
      ledcAttachPin(IJ_BUZZER_PIN, kBuzzerChannel);
      ledcWriteTone(kBuzzerChannel, (double)freq);
      if (g_sound_vol < 100) {
        int duty = (g_sound_vol * 128) / 100;
        if (duty < 1) duty = 1;
        ledcWrite(kBuzzerChannel, (uint32_t)duty);
      }
    } else {
      ledcWriteTone(kBuzzerChannel, 0);
      ledcDetachPin(IJ_BUZZER_PIN);
      pinMode(IJ_BUZZER_PIN, OUTPUT);
      digitalWrite(IJ_BUZZER_PIN, LOW);
    }
#endif
  }

  void ij_sound_tone(int period_us) {
    ensure_buzzer_init();
    g_sound_freq = (period_us > 0) ? (1000000 / period_us) : 0;
    buzzer_play_freq(g_sound_freq);
  }

  void ij_sound_switch(int on) {
    ensure_buzzer_init();
    g_sound_on = (on != 0);
    buzzer_play_freq(g_sound_freq);
  }

  int ij_nvs_save(int n, const uint8_t* list, int size) {
#if IJ_4K_MODE
    if (SPIFFS.begin(true)) {
      SPIFFS.mkdir("/slots");
      char path[24];
      snprintf(path, sizeof(path), "/slots/slot%d.bin", n);
      File f = SPIFFS.open(path, "w");
      if (f) {
        size_t written = f.write(list, (size_t)size);
        f.close();
        if (written == (size_t)size) return 0;
      }
    }
    return -1;
#else
    char key[16];
    snprintf(key, sizeof(key), "slot%d", n);
    if (!g_prefs.begin("ichigojam", false)) return -1;
    size_t written = g_prefs.putBytes(key, list, (size_t)size);
    g_prefs.end();
    return (written == (size_t)size) ? 0 : -1;
#endif
  }

  int ij_nvs_load(int n, uint8_t* list, int max_size) {
#if IJ_4K_MODE
    if (SPIFFS.begin(true)) {
      char path[24];
      snprintf(path, sizeof(path), "/slots/slot%d.bin", n);
      if (SPIFFS.exists(path)) {
        File f = SPIFFS.open(path, "r");
        if (f) {
          size_t len = f.size();
          if (len > 0 && (int)len <= max_size) {
            size_t read_len = f.read(list, len);
            f.close();
            return (int)read_len;
          }
          f.close();
        }
      }
    }
#endif
    char key[16];
    snprintf(key, sizeof(key), "slot%d", n);
    if (!g_prefs.begin("ichigojam", true)) return -1;
    size_t len = g_prefs.getBytesLength(key);
    if (len == 0 || (int)len > max_size) {
      g_prefs.end();
      return -1;
    }
    size_t read_len = g_prefs.getBytes(key, list, (size_t)max_size);
    g_prefs.end();
    return (int)read_len;
  }

  void ij_set_boot_btn(int pressed) {
    g_boot_btn_pressed = (pressed != 0);
  }

  int ij_get_sleep_flag(void) {
    uint8_t hdr[32] = {0};
    size_t total_len = 0;
#if IJ_4K_MODE
    if (SPIFFS.begin(true)) {
      if (SPIFFS.exists("/slots/slot0.bin")) {
        File f = SPIFFS.open("/slots/slot0.bin", "r");
        if (f) {
          total_len = f.size();
          if (total_len > 0) {
            f.read(hdr, total_len < sizeof(hdr) ? total_len : sizeof(hdr));
          }
          f.close();
        }
      }
    }
#endif
    if (total_len == 0 && g_prefs.begin("ichigojam", true)) {
      total_len = g_prefs.getBytesLength("slot0");
      if (total_len > 0 && total_len <= 4096) {
        uint8_t* tmp = (uint8_t*)malloc(total_len);
        if (tmp) {
          if (g_prefs.getBytes("slot0", tmp, total_len) > 0) {
            memcpy(hdr, tmp, total_len < sizeof(hdr) ? total_len : sizeof(hdr));
          }
          free(tmp);
        }
      }
      g_prefs.end();
    }

    if (total_len < 4) return 0;

    // 1. Official IchigoJam compatible: boot while holding main button -> LRUN 0
    if (g_boot_btn_pressed || ij_btn_get()) {
      return 1;
    }

    // 2. Official IchigoJam 1.3.2+ compatible: auto-run if line 1 starts with @ARUN or 'ARUN
    uint16_t line_no = (uint16_t)hdr[0] | ((uint16_t)hdr[1] << 8);
    uint8_t line_len = hdr[2];
    if (line_no != 0 && line_len >= 5) {
      int pos = 3;
      int max_pos = (total_len < sizeof(hdr)) ? (int)total_len : (int)sizeof(hdr);
      while (pos < max_pos && hdr[pos] == ' ') pos++;
      if (pos + 5 <= max_pos && (hdr[pos] == '@' || hdr[pos] == '\'')) {
        char c1 = (char)toupper(hdr[pos + 1]);
        char c2 = (char)toupper(hdr[pos + 2]);
        char c3 = (char)toupper(hdr[pos + 3]);
        char c4 = (char)toupper(hdr[pos + 4]);
        if (c1 == 'A' && c2 == 'R' && c3 == 'U' && c4 == 'N') {
          return 1;
        }
      }
    }
    return 0;
  }

  static void cardkb_push_code(uint8_t c) {
    if (c == 0) return;
    switch (c) {
      case 0x0D: ij_push_key('\n'); break; // Enter
      case 0x08: ij_push_key(0x08); break; // Backspace
      case 0x09: ij_push_key('\t'); break; // Tab
      case 0x1B: ij_push_key(27);   break; // ESC
      case 0xB4: ij_push_key(28);   break; // Left
      case 0xB5: ij_push_key(30);   break; // Up
      case 0xB6: ij_push_key(31);   break; // Down
      case 0xB7: ij_push_key(29);   break; // Right
      default:
        if (c >= 0x20 && c <= 0x7E) {
          ij_push_key(c);
        }
        break;
    }
  }

  void ij_cardkb_init(void) {
    wire_lock();
    if (!g_wire_begun) {
      Wire.begin(IJ_I2C_SDA, IJ_I2C_SCL);
    }
    Wire.beginTransmission(0x5F);
    bool found = (Wire.endTransmission() == 0);
    if (found) {
      g_wire_begun = true;
      g_cardkb_present = true;
    } else {
      if (!g_wire_begun) {
        Wire.end();
      }
      g_cardkb_present = false;
    }
#if IJ_HAS_HAT_I2C
    g_hat_probe_start_ms = millis();
    g_hat_last_probe_ms = g_hat_probe_start_ms;
    hat_i2c_scan_devices();
#endif
    wire_unlock();
  }

  void ij_cardkb_loop(void) {
    uint32_t now = millis();
#if IJ_HAS_HAT_I2C
    if (!g_hat_cardkb_present && !g_hat_joyc_present && (now - g_hat_probe_start_ms) < 5000) {
      if (now - g_hat_last_probe_ms >= 500) {
        g_hat_last_probe_ms = now;
        wire_lock();
        hat_i2c_scan_devices();
        wire_unlock();
      }
    }
    if (!g_cardkb_present && !g_hat_cardkb_present && !g_hat_joyc_present) return;
#else
    if (!g_cardkb_present) return;
#endif
    if (now - g_cardkb_last_ms < 25) return;
    g_cardkb_last_ms = now;

    uint8_t c_grove = 0;
#if IJ_HAS_HAT_I2C
    uint8_t c_hat = 0;
#endif
    wire_lock();
    if (g_cardkb_present && g_wire_begun && Wire.requestFrom(0x5F, 1) == 1 && Wire.available()) {
      c_grove = (uint8_t)Wire.read();
    }
#if IJ_HAS_HAT_I2C
    if (g_hat_cardkb_present) {
      hat_i2c_read_raw(0x5F, &c_hat, 1);
    }
    if (g_hat_joyc_present) {
      hat_i2c_read_reg(0x38, 0x60, g_joyc_adc, 5);
    }
#endif
    wire_unlock();
    cardkb_push_code(c_grove);
#if IJ_HAS_HAT_I2C
    cardkb_push_code(c_hat);
#endif
  }
}
