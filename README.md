# SMARS

Firmware for a [SMARS](https://www.thingiverse.com/thing:2662828) robot. SMARS is a small, 3D-printed tank-style robot. This firmware runs on an Arduino Uno R3 and drives the robot forward until its ultrasonic sensor sees something closer than 10 cm. It stops there and moves on again once the way is clear.

## Hardware

- Arduino Uno R3 (or a clone)
- L298N dual motor driver
- 2 × DC gear motors
- HC-SR04 ultrasonic distance sensor
- Battery pack for the motors

## Wiring

| Component | Pin | Arduino pin |
|---|---|---|
| L298N | ENA | 2 |
| L298N | IN1 | 3 |
| L298N | IN2 | 4 |
| L298N | IN3 | 5 |
| L298N | IN4 | 6 |
| L298N | ENB | 7 |
| HC-SR04 | TRIG | 9 |
| HC-SR04 | ECHO | 10 |
| HC-SR04 | VCC / GND | 5V / GND |

Connect the GND of the L298N to the Arduino's GND as well, so the two share a common ground. On most L298N boards you must remove the jumpers on ENA and ENB before wiring those pins to the Arduino.

## Getting started

This project uses [PlatformIO](https://platformio.org/). You don't need the Arduino IDE. PlatformIO downloads the board toolchain and the motor library for you.

1. Install [VS Code](https://code.visualstudio.com/) and the **PlatformIO IDE** extension.
2. Clone this repo and open its folder in VS Code.
3. Plug in the Uno over USB.
4. Click **→ (Upload)** in the bottom status bar.
5. To see the distance readings, click **🔌 (Serial Monitor)**.

The robot waits 10 seconds after a reset before it starts moving, so you have time to put it down.

From the command line, the same steps are:

```bash
pio run                  # build
pio run -t upload        # build and upload
pio device monitor       # serial monitor (9600 baud)
```

Close the serial monitor before you upload. Both use the same USB port. If the upload can't find the board, run `pio device list` to see the port name. Then add `upload_port = <port>` to `platformio.ini`.

> **Arduino IDE:** the project is not set up to open in the Arduino IDE. Use PlatformIO.

## Project layout

```
platformio.ini            board settings and library dependencies
src/main.cpp              motor control and main loop
src/distance_sensor.cpp   HC-SR04 reading
include/distance_sensor.h
```

## Tuning

These settings are near the top of `src/main.cpp`:

- `OBSTACLE_THRESHOLD_CM`: how close an object can get before the robot stops.
- `DRIVE_SPEED`: motor speed (0–255).

## Troubleshooting

- **The robot spins or drives backwards instead of forwards:** one motor is wired the other way around. Swap its two wires on the L298N, or swap its IN pins in the `L298NX2 motors(...)` line.
- **`DRIVE_SPEED` makes no difference:** pins 2 and 7 can't do PWM on the Uno, so the motors only run at full speed or stop. For real speed control, move ENA and ENB to PWM pins (3, 5, 6, 9, 10 or 11) and update the pin list in `src/main.cpp` to match. Don't use 9 and 10 while the sensor is on them.
