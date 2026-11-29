#include <Arduino.h>

extern "C" {
  void ichigojam_main(void);
}

static void ij_task(void* arg) {
  (void)arg;
  while (!Serial && millis() < 5000) {
    delay(10);
  }
  delay(200);
  Serial.println("\n[IchigoJam M5 Boot]");
  ichigojam_main();
  vTaskDelete(NULL);
}

void setup() {
  pinMode(9, INPUT_PULLUP);
  neopixelWrite(2, 0, 0, 0);
  Serial.begin(115200);
  delay(500);
  xTaskCreate(ij_task, "ij_task", 16384, NULL, 1, NULL);
}

void loop() {
  delay(1000);
}
