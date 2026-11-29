#ifndef __BOARD_CONFIG_H__
#define __BOARD_CONFIG_H__

#include <Arduino.h>

#if defined(CONFIG_IDF_TARGET_ESP32C3)
  // M5Stamp C3U Mate (ESP32-C3 RISC-V)
  #define IJ_BOARD_NAME      "M5Stamp C3U"
  #define IJ_LED_PIN         2
  #define IJ_LED_COUNT       1
  #define IJ_LED_BRIGHTNESS  48
  #define IJ_BTN_PIN         9
  #define IJ_BTN_PULLUP      1
  #define IJ_I2C_SDA         8
  #define IJ_I2C_SCL         10
  #define IJ_UART_TX         21
  #define IJ_UART_RX         20
  #define IJ_BUZZER_PIN      3
  static const uint8_t kOutPins[6] = {0, 1, 3, 4, 5, 6};
  static const uint8_t kInPins[4]  = {7, 10, 4, 5};
  static const uint8_t kAnaPins[6] = {0, 1, 0, 3, 4, 5};

#else
  // M5Atom Lite / M5Atom Matrix (ESP32-PICO-D4)
  #define IJ_BOARD_NAME      "M5Atom Lite/Matrix"
  #define IJ_LED_PIN         27
  #define IJ_LED_COUNT       25   // Works for both Atom Lite (1 LED) and Atom Matrix (5x5=25 LEDs)
  #define IJ_LED_BRIGHTNESS  24   // Safe brightness for 25-LED Matrix
  #define IJ_BTN_PIN         39   // Input-only pin with external 10k pull-up on M5Atom
  #define IJ_BTN_PULLUP      0
  #define IJ_I2C_SDA         26   // Grove Port
  #define IJ_I2C_SCL         32   // Grove Port
  #define IJ_UART_TX         22
  #define IJ_UART_RX         19
  #define IJ_BUZZER_PIN      23
  static const uint8_t kOutPins[6] = {22, 19, 23, 33, 21, 25};
  static const uint8_t kInPins[4]  = {26, 32, 33, 25};
  static const uint8_t kAnaPins[6] = {33, 32, 33, 33, 32, 25};
#endif

#endif
