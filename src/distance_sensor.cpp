#include <Arduino.h>
#include "distance_sensor.h"

const int TRIG_PIN = 9;
const int ECHO_PIN = 10;

// ~30 ms covers the sensor's ~4 m max range; without a timeout pulseIn
// blocks for up to 1 s when nothing echoes back.
const unsigned long ECHO_TIMEOUT_US = 30000;

void setupDistanceSensor() {
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
}

int readDistanceCm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  unsigned long duration = pulseIn(ECHO_PIN, HIGH, ECHO_TIMEOUT_US);
  return duration * 0.034 / 2;
}
