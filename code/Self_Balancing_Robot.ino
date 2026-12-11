#include <Wire.h>
#include <MPU6050.h>
#include <math.h>

MPU6050 mpu;

// Motor driver pins
#define ENA 9
#define IN1 8
#define IN2 7
#define IN3 6
#define IN4 5
#define ENB 10

// PID values - tune these according to the robot
double Kp = 25.0;
double Ki = 80.0;
double Kd = 0.5;

double setpoint = -3.0;   // balance angle
double angle = 0;
double error = 0;
double previousAngle = 0;
double integral = 0;
double output = 0;

float compAngle = 0;
unsigned long lastTime = 0;

const unsigned long SAMPLE_TIME = 10000; // 10 ms
const double MAX_TILT = 45.0;

void stopMotors();
void driveMotors(double speed);

void setup() {
  Serial.begin(9600);
  Wire.begin();

  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  stopMotors();

  mpu.initialize();

  if (!mpu.testConnection()) {
    Serial.println("MPU6050 connection failed!");
    while (1) {
      stopMotors();
      delay(100);
    }
  }

  // Read the starting angle from the accelerometer
  int16_t ax, ay, az, gx, gy, gz;
  mpu.getMotion6(&ax, &ay, &az, &gx, &gy, &gz);

  compAngle = atan2((double)ay, (double)az) * 180.0 / PI;
  angle = compAngle;
  previousAngle = angle;

  lastTime = micros();
}

void loop() {
  unsigned long now = micros();

  // Run the control loop every 10 ms
  if (now - lastTime < SAMPLE_TIME) {
    return;
  }

  double dt = (now - lastTime) / 1000000.0;
  lastTime = now;

  if (dt <= 0) {
    stopMotors();
    return;
  }

  int16_t ax, ay, az, gx, gy, gz;
  mpu.getMotion6(&ax, &ay, &az, &gx, &gy, &gz);

  // Calculate angle using the accelerometer and gyroscope
  double accelAngle = atan2((double)ay, (double)az) * 180.0 / PI;
  double gyroRate = gx / 131.0;

  compAngle = 0.98 * (compAngle + gyroRate * dt)
              + 0.02 * accelAngle;

  angle = compAngle;

  // Stop the robot if it has fallen too far
  if (fabs(angle - setpoint) > MAX_TILT) {
    stopMotors();
    integral = 0;
    previousAngle = angle;
    return;
  }

  // PID controller
  error = setpoint - angle;

  double derivative = -(angle - previousAngle) / dt;
  double pidOutput = Kp * error + Ki * integral + Kd * derivative;

  // Limit the motor command
  output = constrain(pidOutput, -200, 200);

  // Prevent integral windup when the output is saturated
  if (pidOutput == output ||
      (pidOutput > 200 && error < 0) ||
      (pidOutput < -200 && error > 0)) {
    integral += error * dt;
    integral = constrain(integral, -180, 180);
  }

  // Recalculate output after updating the integral
  pidOutput = Kp * error + Ki * integral + Kd * derivative;
  output = constrain(pidOutput, -200, 200);

  previousAngle = angle;

  driveMotors(output);

  Serial.print("Angle: ");
  Serial.print(angle);
  Serial.print("  Output: ");
  Serial.println(output);
}

void driveMotors(double speed) {
  int pwm = (int)constrain(fabs(speed), 0, 255);

  if (speed > 0) {
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
    digitalWrite(IN3, HIGH);
    digitalWrite(IN4, LOW);
  } else if (speed < 0) {
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, HIGH);
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, HIGH);
  } else {
    stopMotors();
    return;
  }

  analogWrite(ENA, pwm);
  analogWrite(ENB, pwm);
}

void stopMotors() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);

  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
}
