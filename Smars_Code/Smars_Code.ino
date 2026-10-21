#include <L298NX2.h>

// ENA, IN1, IN2, ENB, IN3, IN4
L298NX2 motors(5, 8, 9, 6, 10, 11);

void setup() {
  Serial.begin(9600);
  Serial.println("Sketch started");}

void loop() {
  Serial.println("Forward");
  motors.setSpeed(200);
  motors.forward();

} 