/*
 * Simple Line Following Robot - Arduino Sketch
 * 
 * This is a simplified version for beginners to understand the basics
 * of line following robots without complex PID control.
 * 
 * Hardware Requirements:
 * - Arduino Uno/Nano
 * - 2x IR sensors (TCRT5000)
 * - 2x DC motors with L298N motor driver
 * - 6V-12V power supply
 * - Robot chassis
 * 
 * Pin Connections:
 * - Left IR Sensor: A0
 * - Right IR Sensor: A1
 * - Left Motor: D5 (PWM), D6 (Direction)
 * - Right Motor: D9 (PWM), D10 (Direction)
 * 
 * Created by: Mohammed Nazeef
 * Date: 2024
 */

// Pin definitions
#define LEFT_IR A0
#define RIGHT_IR A1
#define LEFT_MOTOR_PWM 5
#define LEFT_MOTOR_DIR 6
#define RIGHT_MOTOR_PWM 9
#define RIGHT_MOTOR_DIR 10

// Constants
#define IR_THRESHOLD 500
#define MOTOR_SPEED 150

void setup() {
  // Initialize serial communication
  Serial.begin(9600);
  Serial.println("Simple Line Following Robot Starting...");
  
  // Configure motor pins
  pinMode(LEFT_MOTOR_PWM, OUTPUT);
  pinMode(LEFT_MOTOR_DIR, OUTPUT);
  pinMode(RIGHT_MOTOR_PWM, OUTPUT);
  pinMode(RIGHT_MOTOR_DIR, OUTPUT);
  
  // Stop motors initially
  stopMotors();
  
  Serial.println("Robot ready! Place on line to start.");
  delay(2000);
}

void loop() {
  // Read sensor values
  int leftValue = analogRead(LEFT_IR);
  int rightValue = analogRead(RIGHT_IR);
  
  // Simple line following logic
  if (leftValue < IR_THRESHOLD && rightValue < IR_THRESHOLD) {
    // Both sensors on white - go forward
    moveForward();
    Serial.println("Forward");
  }
  else if (leftValue >= IR_THRESHOLD && rightValue < IR_THRESHOLD) {
    // Left sensor on black line - turn left
    turnLeft();
    Serial.println("Turn Left");
  }
  else if (leftValue < IR_THRESHOLD && rightValue >= IR_THRESHOLD) {
    // Right sensor on black line - turn right
    turnRight();
    Serial.println("Turn Right");
  }
  else {
    // Both sensors on black - stop or go forward slowly
    moveForward();
    Serial.println("Forward (both sensors on line)");
  }
  
  delay(100);
}

void moveForward() {
  digitalWrite(LEFT_MOTOR_DIR, HIGH);
  digitalWrite(RIGHT_MOTOR_DIR, HIGH);
  analogWrite(LEFT_MOTOR_PWM, MOTOR_SPEED);
  analogWrite(RIGHT_MOTOR_PWM, MOTOR_SPEED);
}

void turnLeft() {
  digitalWrite(LEFT_MOTOR_DIR, LOW);
  digitalWrite(RIGHT_MOTOR_DIR, HIGH);
  analogWrite(LEFT_MOTOR_PWM, MOTOR_SPEED);
  analogWrite(RIGHT_MOTOR_PWM, MOTOR_SPEED);
}

void turnRight() {
  digitalWrite(LEFT_MOTOR_DIR, HIGH);
  digitalWrite(RIGHT_MOTOR_DIR, LOW);
  analogWrite(LEFT_MOTOR_PWM, MOTOR_SPEED);
  analogWrite(RIGHT_MOTOR_PWM, MOTOR_SPEED);
}

void stopMotors() {
  analogWrite(LEFT_MOTOR_PWM, 0);
  analogWrite(RIGHT_MOTOR_PWM, 0);
}
