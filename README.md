# IRON PULSE – Self-Balancing Robot

A two-wheeled self-balancing robot developed by **Team 13 – IRON PULSE** during the **ESRC workshop at MBM University**. We demonstrated the working prototype at the ESRC exhibition on **14 July 2026**.

The robot uses an MPU6050 motion sensor to estimate its tilt and a PID controller to calculate motor corrections. The controller drives the two DC motors through a motor driver to keep the body near its balance setpoint.

## Project highlights

- Two-wheel self-balancing robot prototype
- Arduino-based control
- MPU6050 accelerometer and gyroscope for tilt measurement
- Complementary filter for combining accelerometer and gyroscope readings
- PID-based motor correction
- PWM motor speed control
- Tilt safety cutoff

## Demo

The exhibition demonstration video is available at [`demo/iron-pulse-exhibition-demo.mp4`](demo/iron-pulse-exhibition-demo.mp4).

## Project photos

![IRON PULSE robot – front view](images/robot-front-view.jpg)

![IRON PULSE robot – close-up](images/robot-close-up.jpg)

## Hardware

The following hardware is identifiable from the project and its source code:

- Arduino-compatible microcontroller board
- MPU6050 accelerometer/gyroscope module
- Dual-channel DC motor driver
- Two DC geared motors and wheels
- Robot chassis / enclosure
- Battery or DC power source suitable for the selected board and motors
- Jumper wires and mounting hardware

> Add the exact Arduino board model, motor-driver model, battery rating, and any additional components used by your team before publishing if you have those details.

## Pin connections used in the sketch

| Arduino pin | Connection |
|---|---|
| D9 | Motor driver ENA (left/right channel A enable) |
| D8 | Motor driver IN1 |
| D7 | Motor driver IN2 |
| D6 | Motor driver IN3 |
| D5 | Motor driver IN4 |
| D10 | Motor driver ENB (other channel enable) |
| SDA / SCL | MPU6050 I2C data / clock |
| 5V / GND | Sensor power, according to the module specification |

The motor driver's output terminals connect to the two DC motors. Confirm the left/right motor assignment and power wiring against your actual build; they are not fully specified by the sketch.

## Software

- Arduino IDE
- `Wire` library (included with the Arduino platform)
- A compatible `MPU6050` library exposing `MPU6050`, `initialize()`, `testConnection()`, and `getMotion6()` (for example, the I2Cdevlib MPU6050 library)

Open `code/Self_Balancing_Robot.ino` in Arduino IDE, install the compatible MPU6050 library, select the correct board and port, and upload.

## Control approach

1. Read accelerometer and gyroscope measurements from the MPU6050.
2. Calculate the accelerometer angle and gyroscope angular rate.
3. Combine them using a complementary filter to estimate the robot angle.
4. Compare the measured angle with the balance setpoint.
5. Use PID control to calculate the correction output.
6. Set motor direction and PWM according to the correction output.
7. Stop the motors if the robot tilts beyond the configured safety limit.

## Important tuning and safety notes

- The values of `Kp`, `Ki`, `Kd`, and `setpoint` are starting values from this project sketch; they must be tuned for the actual robot.
- The MPU6050 axis used in the sketch (`ay`, `az`, and `gx`) must match the sensor's physical mounting orientation.
- If the robot drives in the wrong direction when tilted, check motor polarity and the sign convention before testing again.
- Test with the wheels raised first, keep hands clear of the wheels, and use a power source suitable for the motor driver and motors.
- The sketch has a tilt safety cutoff. It does **not** implement verified stall detection: detecting a true motor stall requires feedback such as wheel encoders or motor-current sensing.
- This repository contains the revised sketch. The exhibition video documents the team's demonstrated prototype; the revised code should still be compiled and tested on the actual hardware before being treated as the exact exhibition firmware.

## Team

**Team 13 – IRON PULSE**  
Developed during the ESRC workshop, 15 June – 15 July 2026.  
Demonstrated at the ESRC exhibition, 14 July 2026, MBM University.

---

*Built, tested, and demonstrated as a hands-on robotics project. This repository is intended to document the prototype, code, and learning from the project.*
