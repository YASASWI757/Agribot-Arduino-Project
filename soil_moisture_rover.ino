/*
  Bluetooth-Controlled Soil Moisture Rover
  -----------------------------------------
  A 4-motor car-style rover controlled via Bluetooth (HC-05/HC-06),
  with a servo-mounted soil moisture sensor that swings out to take
  readings on command.

  Hardware:
  - Bluetooth Module (HC-05/HC-06): RX -> Arduino TX, TX -> Arduino RX
  - Servo Motor: Signal -> D9
  - Soil Moisture Sensor: Analog Out -> A0
  - Motor Driver (L298N or similar):
      IN1 -> D4, IN2 -> D5 (Motor Pair 1)
      IN3 -> D6, IN4 -> D7 (Motor Pair 2)
      ENA -> D10, ENB -> D11 (PWM speed control)

  Bluetooth Commands (send via Serial Bluetooth Terminal app):
      F - Move Forward
      B - Move Backward
      L - Turn Left
      R - Turn Right
      S - Stop
      M - Swing out sensor and read soil moisture
*/

#include <Servo.h>

// ---- Servo setup ----
Servo soilServo;
const int servoPin = 9;

// ---- Motor driver pins ----
const int motor1Pin1 = 4; // IN1
const int motor1Pin2 = 5; // IN2
const int motor2Pin1 = 6; // IN3
const int motor2Pin2 = 7; // IN4
const int enablePinA = 10; // ENA
const int enablePinB = 11; // ENB

// ---- Soil moisture sensor ----
const int moisturePin = A0;

// ---- Bluetooth ----
char command;

void setup() {
  soilServo.attach(servoPin);

  pinMode(motor1Pin1, OUTPUT);
  pinMode(motor1Pin2, OUTPUT);
  pinMode(motor2Pin1, OUTPUT);
  pinMode(motor2Pin2, OUTPUT);
  pinMode(enablePinA, OUTPUT);
  pinMode(enablePinB, OUTPUT);

  Serial.begin(9600);

  soilServo.write(90); // Center position
  analogWrite(enablePinA, 255);
  analogWrite(enablePinB, 255);
}

void loop() {
  if (Serial.available()) {
    command = Serial.read();

    switch (command) {
      case 'F': moveForward(); break;
      case 'B': moveBackward(); break;
      case 'L': turnLeft(); break;
      case 'R': turnRight(); break;
      case 'S': stopMotors(); break;
      case 'M': moveSoilSensorAndRead(); break;
      default: break;
    }
  }
}

// ---- Motor control ----
void moveForward() {
  digitalWrite(motor1Pin1, HIGH);
  digitalWrite(motor1Pin2, LOW);
  digitalWrite(motor2Pin1, HIGH);
  digitalWrite(motor2Pin2, LOW);
}

void moveBackward() {
  digitalWrite(motor1Pin1, LOW);
  digitalWrite(motor1Pin2, HIGH);
  digitalWrite(motor2Pin1, LOW);
  digitalWrite(motor2Pin2, HIGH);
}

void turnLeft() {
  digitalWrite(motor1Pin1, LOW);
  digitalWrite(motor1Pin2, HIGH);
  digitalWrite(motor2Pin1, HIGH);
  digitalWrite(motor2Pin2, LOW);
}

void turnRight() {
  digitalWrite(motor1Pin1, HIGH);
  digitalWrite(motor1Pin2, LOW);
  digitalWrite(motor2Pin1, LOW);
  digitalWrite(motor2Pin2, HIGH);
}

void stopMotors() {
  digitalWrite(motor1Pin1, LOW);
  digitalWrite(motor1Pin2, LOW);
  digitalWrite(motor2Pin1, LOW);
  digitalWrite(motor2Pin2, LOW);
}

// ---- Servo + sensor ----
void moveSoilSensorAndRead() {
  for (int angle = 90; angle <= 180; angle += 5) {
    soilServo.write(angle);
    delay(50);
  }
  delay(500); // Settle before reading

  int moisture = analogRead(moisturePin);
  Serial.print("Soil Moisture: ");
  Serial.println(moisture);

  for (int angle = 180; angle >= 90; angle -= 5) {
    soilServo.write(angle);
    delay(50);
  }
}
