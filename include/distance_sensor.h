#pragma once

// HC-SR04 ultrasonic sensor
void setupDistanceSensor();

// Returns distance in cm, or 0 if no echo was received (nothing in range).
int readDistanceCm();
