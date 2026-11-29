#include <Arduino.h>
#include <Preferences.h>
#include <Wire.h>

static Preferences g_prefs;

// M5Stamp C3U Mate (ESP32-C3) Pin Assignments
static const uint8_t kLedPin = 2;       // Onboard SK6812 RGB LED
static const uint8_t kBtnPin = 9;       // Onboard Button (Active LOW)
static const uint8_t kI2cSdaPin = 8;
static const uint8_t kI2cSclPin = 10;
static const uint8_t kUartTxPin = 21;
static const uint8_t kUartRxPin = 20;
static const uint8_t kBuzzerPin = 3;    // Shared with OUT3 when BEEP/PLAY is used
static const uint8_t kBuzzerChannel = 7;

static const uint8_t kOutPins[6] = {0, 1, 3, 4, 5, 6}; // OUT1..OUT6
static const uint8_t kInPins[4]  = {7, 10, 4, 5};      // IN1..IN4

static bool g_pwm_active[6] = {false};
static bool g_out_active[6] = {false};
static bool g_wire_begun = false;
static bool g_uart1_begun = false;
static bool g_uart1_tx_en = false;
static bool g_uart1_rx_en = false;
static uint32_t g_uart1_baud = 115200;

static bool g_sound_init = false;
static int g_sound_freq = 0;
static bool g_sound_on = false;
static uint32_t g_last_psg_ms = 0;

static void ensure_buzzer_init(void) {
  if (!g_sound_init) {
    ledcSetup(kBuzzerChannel, 1000, 8);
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
  }

  void ij_serial_write_bytes(const uint8_t* buf, int len) {
    Serial.write(buf, (size_t)len);
    if (g_uart1_begun && g_uart1_tx_en) {
      Serial1.write(buf, (size_t)len);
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
      Serial1.begin(g_uart1_baud, SERIAL_8N1, kUartRxPin, kUartTxPin);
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

  void ij_led_set(int st) {
    switch (st) {
      case 0: neopixelWrite(kLedPin, 0, 0, 0); break;       // OFF
      case 1: neopixelWrite(kLedPin, 48, 0, 0); break;      // Red (IchigoJam standard)
      case 2: neopixelWrite(kLedPin, 0, 48, 0); break;      // Green
      case 3: neopixelWrite(kLedPin, 40, 32, 0); break;     // Yellow
      case 4: neopixelWrite(kLedPin, 0, 0, 48); break;      // Blue
      case 5: neopixelWrite(kLedPin, 40, 0, 40); break;     // Magenta
      case 6: neopixelWrite(kLedPin, 0, 36, 40); break;     // Cyan
      default: neopixelWrite(kLedPin, 32, 32, 32); break;   // White
    }
  }

  void ij_ws_led(int nled, int repeat, const int16_t* arr, int max_len) {
    (void)nled;
    (void)repeat;
    if (!arr || max_len < 3) return;
    // IchigoJam WS.LED uses [0]=G, [1]=R, [2]=B
    uint8_t g = (uint8_t)constrain(arr[0], 0, 255);
    uint8_t r = (uint8_t)constrain(arr[1], 0, 255);
    uint8_t b = (uint8_t)constrain(arr[2], 0, 255);
    neopixelWrite(kLedPin, r, g, b);
  }

  int ij_btn_get(void) {
    return (digitalRead(kBtnPin) == LOW) ? 1 : 0;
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
    pinMode(kInPins[0], INPUT_PULLUP);
    pinMode(kInPins[1], INPUT_PULLUP);
    pinMode(kInPins[2], INPUT_PULLUP);
    pinMode(kInPins[3], INPUT_PULLUP);
    pinMode(kBtnPin, INPUT_PULLUP);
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
      // IN3 (G4) and IN4 (G5) are shared with OUT4/OUT5 when configured as output
      if ((i == 2 && g_out_active[3]) || (i == 3 && g_out_active[4])) {
        if (digitalRead(kInPins[i])) val |= (1 << i);
      } else {
        pinMode(kInPins[i], INPUT_PULLUP);
        if (digitalRead(kInPins[i])) val |= (1 << i);
      }
    }
    return val;
  }

  int ij_ana_get(int n) {
    uint8_t pin = 0;
    switch (n) {
      case 0: pin = 0; break;
      case 1: pin = 1; break;
      case 2: pin = 0; break; // Default ANA()
      case 3: pin = 3; break;
      case 4: pin = 4; break;
      case 5: pin = 5; break;
      default: return 0;
    }
    return analogRead(pin) >> 2; // 12-bit (0..4095) -> 10-bit (0..1023)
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
    if (!g_wire_begun) {
      Wire.begin(kI2cSdaPin, kI2cSclPin);
      g_wire_begun = true;
    }
    uint8_t addr = (uint8_t)(param[0] & 0x7F);
    int cmd_off = (int)param[1] - offset_ramrom;
    int cmd_len = (int)param[2];
    int dat_off = (int)param[3] - offset_ramrom;
    int dat_len = (int)param[4];

    if (cmd_len < 0 || dat_len < 0) return 2;

    if (writemode) {
      Wire.beginTransmission(addr);
      for (int i = 0; i < cmd_len; i++) {
        Wire.write(ram_area[cmd_off + i]);
      }
      for (int i = 0; i < dat_len; i++) {
        Wire.write(ram_area[dat_off + i]);
      }
      return (Wire.endTransmission() == 0) ? 1 : 0;
    } else {
      if (cmd_len > 0) {
        Wire.beginTransmission(addr);
        for (int i = 0; i < cmd_len; i++) {
          Wire.write(ram_area[cmd_off + i]);
        }
        if (Wire.endTransmission(false) != 0) {
          return 0;
        }
      }
      if (dat_len > 0) {
        int got = Wire.requestFrom((int)addr, dat_len);
        if (got != dat_len) return 0;
        for (int i = 0; i < dat_len && Wire.available(); i++) {
          ram_area[dat_off + i] = (uint8_t)Wire.read();
        }
      }
      return 1;
    }
  }

  void ij_sound_init(void) {
    ensure_buzzer_init();
  }

  void ij_sound_tone(int period_us) {
    ensure_buzzer_init();
    g_sound_freq = (period_us > 0) ? (1000000 / period_us) : 0;
    if (g_sound_on && g_sound_freq > 0) {
      ledcAttachPin(kBuzzerPin, kBuzzerChannel);
      ledcWriteTone(kBuzzerChannel, (double)g_sound_freq);
    } else if (g_sound_freq == 0) {
      ledcWriteTone(kBuzzerChannel, 0);
      ledcDetachPin(kBuzzerPin);
    }
  }

  void ij_sound_switch(int on) {
    ensure_buzzer_init();
    g_sound_on = (on != 0);
    if (g_sound_on && g_sound_freq > 0) {
      ledcAttachPin(kBuzzerPin, kBuzzerChannel);
      ledcWriteTone(kBuzzerChannel, (double)g_sound_freq);
    } else {
      ledcWriteTone(kBuzzerChannel, 0);
      ledcDetachPin(kBuzzerPin);
    }
  }

  int ij_nvs_save(int n, const uint8_t* list, int size) {
    char key[16];
    snprintf(key, sizeof(key), "slot%d", n);
    if (!g_prefs.begin("ichigojam", false)) return -1;
    size_t written = g_prefs.putBytes(key, list, (size_t)size);
    g_prefs.end();
    return (written == (size_t)size) ? 0 : -1;
  }

  int ij_nvs_load(int n, uint8_t* list, int max_size) {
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
}
