#include <L298NX2.h>

// ENA, IN1, IN2, ENB, IN3, IN4
L298NX2 motors(2, 3, 4, 7, 5, 6);

void setup() {
  Serial.begin(9600);
  Serial.println("Sketch started");
  delay(10000);
}

void loop() {
  motors.setSpeed(200);
  motors.backwardA(); 
  motors.forwardB();
  delay(2000);

  motors.forwardA(); 
  motors.backwardB();
  delay(2000);

} 