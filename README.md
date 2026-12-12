# SMARS

Example programs for a [SMARS](https://www.thingiverse.com/thing:2662828) robot, made for learning. SMARS is a small, 3D-printed tank-style robot driven by an Arduino Uno R3.

Each program in `programs/` is a complete Arduino sketch that gives the robot one behavior. Nothing is hidden in a library: every program sets up its own pins, turns the motors with `digitalWrite` and `analogWrite`, and reads the distance sensor itself. You can read one file from top to bottom and see everything the robot does.

| Program | What it does |
|---|---|
| ObstacleAvoid | Drives forward and stops when something is closer than 10 cm |
| Vacuum | *Not written yet* |
| DriveDistance | *Not written yet* |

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

Each program lists its pin numbers at the top. If your robot is wired differently, change them there.

## Getting started with PlatformIO

[PlatformIO](https://platformio.org/) downloads the board toolchain for you.

1. Install [VS Code](https://code.visualstudio.com/) and the **PlatformIO IDE** extension.
2. Clone this repo and open its folder in VS Code.
3. Plug in the Uno over USB.
4. In the bottom status bar, click the environment selector (it shows `env:ObstacleAvoid` by default) and pick the program you want.
5. Click **→ (Upload)** in the status bar.
6. To see what the robot prints, click **🔌 (Serial Monitor)**.

From the command line, the same steps are:

```bash
pio run -e ObstacleAvoid               # build one program
pio run -e ObstacleAvoid -t upload     # build and upload it
pio device monitor                     # serial monitor (9600 baud)
```

Close the serial monitor before you upload. Both use the same USB port. If the upload can't find the board, run `pio device list` to see the port name. Then add `upload_port = <port>` under `[env]` in `platformio.ini`.

## Getting started with the Arduino IDE

1. Open a program, for example `programs/ObstacleAvoid/ObstacleAvoid.ino`.
2. Select **Arduino Uno** as the board and pick its port.
3. Click **Upload**.

No libraries need to be installed.

## Project layout

```
platformio.ini        one [env:Name] per program
select_program.py     tells PlatformIO where each program lives
programs/
    ObstacleAvoid/ObstacleAvoid.ino
    Vacuum/Vacuum.ino
    DriveDistance/DriveDistance.ino
```

## Adding a program

1. Create `programs/MyProgram/MyProgram.ino`. The folder and the file must have the same name. Copying an existing program is a good way to start, since it already has the pins and the motor and sensor code.
2. Add an `[env:MyProgram]` line at the bottom of `platformio.ini`. The name must match the folder.
3. Start the sketch with `#include <Arduino.h>`. The Arduino IDE doesn't need it, but without it VS Code marks `digitalWrite`, `Serial` and the other Arduino functions as errors.

VS Code checks a program against the environment selected in the status bar. When you edit a different program, select its environment too, or VS Code may show errors that aren't real.

### Why `select_program.py`?

PlatformIO normally builds the one program in `src/`. It also only looks for `.ino` files at the top level of that folder. The script points each environment at its own folder instead: `[env:Vacuum]` builds `programs/Vacuum/Vacuum.ino`. This is what lets every program stay a normal Arduino sketch that also opens in the Arduino IDE.

## Troubleshooting

- **The robot drives backwards instead of forwards:** both motors are wired the other way around. Swap the two wires of each motor on the L298N.
- **The robot spins when it should drive straight:** one motor is wired the other way around. Swap that motor's two wires on the L298N.
- **Changing the speed makes no difference:** pins 2 and 7 can't do PWM on the Uno, so the motors only run at full speed or stop. For real speed control, move ENA and ENB to PWM pins (3, 5, 6, 9, 10 or 11) and change the pin numbers in the program to match. Don't use 9 and 10 while the sensor is on them.
- **Building Vacuum or DriveDistance fails:** those programs are still empty files. A program needs at least a `setup()` and a `loop()` before it builds.
