#include "module_RC_IN.h"
volatile uint16_t ch1_val, ch2_val, ch6_val;

void ISR_CH1() {
  static uint32_t start;
  if (digitalRead(SERVO_1_PIN)) start = micros();
  else ch1_val = micros() - start;
}
void ISR_CH2() {
  static uint32_t start;
  if (digitalRead(SERVO_2_PIN)) start = micros();
  else ch2_val = micros() - start;
}
void ISR_CH6() {
  static uint32_t start;
  if (digitalRead(SERVO_3_PIN)) start = micros();
  else ch6_val = micros() - start;
}

void RC_init() {
  pinMode(SERVO_1_PIN, INPUT);
  pinMode(SERVO_2_PIN, INPUT);
  pinMode(SERVO_3_PIN, INPUT);

  attachInterrupt(digitalPinToInterrupt(SERVO_1_PIN), ISR_CH1, CHANGE);
  attachInterrupt(digitalPinToInterrupt(SERVO_2_PIN), ISR_CH2, CHANGE);
  attachInterrupt(digitalPinToInterrupt(SERVO_3_PIN), ISR_CH6, CHANGE);
}

void RC_update() {
  // bisa ditambah filter atau averaging
}
