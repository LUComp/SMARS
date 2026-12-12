// Obstacle avoidance
//
// The robot drives forward. When the ultrasonic sensor sees something closer
// than OBSTACLE_THRESHOLD_CM, it stops. Once the way is clear, it drives on.

// Arduino.h gives us pinMode, digitalWrite, delay, Serial and the rest of the
// Arduino functions. The Arduino IDE adds this line for you behind the scenes;
// writing it out lets VS Code find those functions too.
#include <Arduino.h>

// ---------------------------------------------------------------------------
// Wiring
// ---------------------------------------------------------------------------

// L298N motor driver. Each motor has one enable pin (on/off and speed) and
// two direction pins.
const int ENA = 2;  // motor A enable
const int IN1 = 3;  // motor A direction
const int IN2 = 4;  // motor A direction
const int ENB = 7;  // motor B enable
const int IN3 = 5;  // motor B direction
const int IN4 = 6;  // motor B direction

// HC-SR04 ultrasonic distance sensor
const int TRIG_PIN = 9;   // we send a pulse here to start a measurement
const int ECHO_PIN = 10;  // the sensor answers on this pin

// ---------------------------------------------------------------------------
// Settings
// ---------------------------------------------------------------------------

const int OBSTACLE_THRESHOLD_CM = 10;
const int DRIVE_SPEED = 200;  // 0 (off) to 255 (full speed)

// ---------------------------------------------------------------------------
// Motors
//
// The two direction pins decide which way a motor spins:
//   IN1 HIGH, IN2 LOW   ->  forwards
//   IN1 LOW,  IN2 HIGH  ->  backwards
//   IN1 LOW,  IN2 LOW   ->  brake
//
// The enable pin sets the speed with analogWrite (0 = off, 255 = full).
// Pins 2 and 7 can't do PWM on the Uno, so there any speed of 128 or more
// means full speed and anything lower means off.
// ---------------------------------------------------------------------------

void driveForward(int speed) {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  analogWrite(ENA, speed);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  analogWrite(ENB, speed);
}

void stopMotors() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  analogWrite(ENA, 255);  // enable on + both direction pins LOW = brake

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
  analogWrite(ENB, 255);
}

// ---------------------------------------------------------------------------
// Distance sensor
// ---------------------------------------------------------------------------

// Sound takes ~23 ms to travel 4 m (the sensor's range) and back. Without a
// timeout, pulseIn waits up to a full second when nothing echoes back.
const unsigned long ECHO_TIMEOUT_US = 30000;

// Returns the distance in cm, or 0 if nothing is in range.
int readDistanceCm() {
  // A 10 microsecond pulse on TRIG sends out an ultrasonic ping.
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // ECHO stays HIGH for as long as the ping took to come back.
  unsigned long duration = pulseIn(ECHO_PIN, HIGH, ECHO_TIMEOUT_US);

  // Sound travels 0.034 cm per microsecond. Halve it for the round trip.
  return duration * 0.034 / 2;
}

// ---------------------------------------------------------------------------
// Program
// ---------------------------------------------------------------------------

void setup() {
  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  Serial.begin(9600);
  Serial.println("Sketch started");
  delay(10000);  // time to put the robot down after reset
}

void loop() {
  int distanceCm = readDistanceCm();
  Serial.println(distanceCm);

  if (distanceCm > 0 && distanceCm < OBSTACLE_THRESHOLD_CM) {
    stopMotors();
  } else {
    driveForward(DRIVE_SPEED);
  }

  delay(50);
}
