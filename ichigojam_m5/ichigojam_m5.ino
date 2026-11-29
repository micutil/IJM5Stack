#include <Arduino.h>
#include "src/board_config.h"

extern "C" {
  void ichigojam_main(void);
  void ij_led_set(int st);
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
  pinMode(IJ_BTN_PIN, IJ_BTN_PULLUP ? INPUT_PULLUP : INPUT);
  ij_led_set(0);
  Serial.begin(115200);
  delay(500);
  xTaskCreate(ij_task, "ij_task", 16384, NULL, 1, NULL);
}

void loop() {
  delay(1000);
}
