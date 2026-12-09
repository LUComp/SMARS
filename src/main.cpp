#include <Arduino.h>
#include <L298NX2.h>
#include "distance_sensor.h"

// ENA, IN1, IN2, ENB, IN3, IN4
L298NX2 motors(2, 3, 4, 7, 5, 6);

const int OBSTACLE_THRESHOLD_CM = 10;
const int DRIVE_SPEED = 200;

bool obstacleAhead(int distanceCm) {
  return distanceCm > 0 && distanceCm < OBSTACLE_THRESHOLD_CM;
}

void setup() {
  Serial.begin(9600);
  setupDistanceSensor();
  motors.setSpeed(DRIVE_SPEED);
  Serial.println("Sketch started");
  delay(5000);  // time to put the robot down after reset
}

void loop() {
  int distanceCm = readDistanceCm();
  Serial.println(distanceCm);

  if (obstacleAhead(distanceCm)) {
    motors.stop();
  } else {
    motors.forward();
  }

  delay(50);
}
