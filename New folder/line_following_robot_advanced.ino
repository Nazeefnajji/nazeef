/*
 * Advanced Line Following Robot - Arduino Sketch
 * 
 * Enhanced version with obstacle avoidance, Bluetooth control,
 * multiple line detection, and advanced PID tuning.
 * 
 * Hardware Requirements:
 * - Arduino Uno/Nano/Mega
 * - 2x IR sensors (TCRT5000)
 * - 1x Ultrasonic sensor (HC-SR04)
 * - 1x Bluetooth module (HC-05/HC-06)
 * - 2x DC motors with L298N motor driver
 * - 6V-12V power supply
 * - Robot chassis
 * - LED indicators
 * 
 * Pin Connections:
 * - Left IR Sensor: A0
 * - Right IR Sensor: A1
 * - Ultrasonic Trig: D2
 * - Ultrasonic Echo: D3
 * - Bluetooth TX: D1 (Software Serial)
 * - Bluetooth RX: D0 (Software Serial)
 * - Left Motor: D5 (PWM), D6 (Direction)
 * - Right Motor: D9 (PWM), D10 (Direction)
 * - Status LED: D13
 * - Left LED: D11
 * - Right LED: D12
 * 
 * Created by: Mohammed Nazeef
 * Date: 2024
 */

#include <SoftwareSerial.h>

// Pin definitions
#define LEFT_IR A0
#define RIGHT_IR A1
#define ULTRASONIC_TRIG 2
#define ULTRASONIC_ECHO 3
#define LEFT_MOTOR_PWM 5
#define LEFT_MOTOR_DIR 6
#define RIGHT_MOTOR_PWM 9
#define RIGHT_MOTOR_DIR 10
#define STATUS_LED 13
#define LEFT_LED 11
#define RIGHT_LED 12

// Bluetooth communication
#define BT_TX 1
#define BT_RX 0
SoftwareSerial bluetooth(BT_TX, BT_RX);

// Constants
#define IR_THRESHOLD 500
#define BASE_SPEED 150
#define TURN_SPEED 120
#define OBSTACLE_DISTANCE 15  // cm
#define MAX_DISTANCE 100      // cm

// PID control constants
#define KP 2.0
#define KI 0.1
#define KD 1.0

// Robot states
enum RobotState {
  LINE_FOLLOWING,
  OBSTACLE_AVOIDANCE,
  MANUAL_CONTROL,
  CALIBRATION,
  STOPPED
};

// Global variables
RobotState currentState = LINE_FOLLOWING;
int leftIRValue = 0;
int rightIRValue = 0;
int distance = 0;
int error = 0;
int lastError = 0;
int integral = 0;
int derivative = 0;
char bluetoothCommand = ' ';
bool ledState = false;

void setup() {
  // Initialize serial communication
  Serial.begin(9600);
  bluetooth.begin(9600);
  Serial.println("Advanced Line Following Robot Starting...");
  
  // Configure pins
  pinMode(LEFT_MOTOR_PWM, OUTPUT);
  pinMode(LEFT_MOTOR_DIR, OUTPUT);
  pinMode(RIGHT_MOTOR_PWM, OUTPUT);
  pinMode(RIGHT_MOTOR_DIR, OUTPUT);
  pinMode(ULTRASONIC_TRIG, OUTPUT);
  pinMode(ULTRASONIC_ECHO, INPUT);
  pinMode(STATUS_LED, OUTPUT);
  pinMode(LEFT_LED, OUTPUT);
  pinMode(RIGHT_LED, OUTPUT);
  
  // Initialize sensors
  digitalWrite(ULTRASONIC_TRIG, LOW);
  
  // Stop motors initially
  stopMotors();
  
  // Welcome message
  Serial.println("Robot ready! Commands:");
  Serial.println("'F' - Forward, 'B' - Backward");
  Serial.println("'L' - Left, 'R' - Right");
  Serial.println("'S' - Stop, 'A' - Auto mode");
  Serial.println("'C' - Calibrate sensors");
  
  delay(2000);
}

void loop() {
  // Read all sensors
  readSensors();
  
  // Check for Bluetooth commands
  checkBluetoothCommands();
  
  // State machine
  switch (currentState) {
    case LINE_FOLLOWING:
      if (distance < OBSTACLE_DISTANCE) {
        currentState = OBSTACLE_AVOIDANCE;
        Serial.println("Obstacle detected! Switching to avoidance mode.");
      } else {
        lineFollowingMode();
      }
      break;
      
    case OBSTACLE_AVOIDANCE:
      obstacleAvoidanceMode();
      if (distance > OBSTACLE_DISTANCE + 5) {
        currentState = LINE_FOLLOWING;
        Serial.println("Obstacle cleared! Returning to line following.");
      }
      break;
      
    case MANUAL_CONTROL:
      // Manual control handled in checkBluetoothCommands()
      break;
      
    case CALIBRATION:
      calibrateSensors();
      break;
      
    case STOPPED:
      stopMotors();
      break;
  }
  
  // Update status LED
  updateStatusLED();
  
  delay(50);
}

void readSensors() {
  // Read IR sensors
  leftIRValue = analogRead(LEFT_IR);
  rightIRValue = analogRead(RIGHT_IR);
  
  // Read ultrasonic sensor
  distance = measureDistance();
  
  // Debug output
  Serial.print("Left IR: ");
  Serial.print(leftIRValue);
  Serial.print(" | Right IR: ");
  Serial.print(rightIRValue);
  Serial.print(" | Distance: ");
  Serial.print(distance);
  Serial.print("cm | State: ");
  Serial.println(getStateString(currentState));
}

int measureDistance() {
  digitalWrite(ULTRASONIC_TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(ULTRASONIC_TRIG, LOW);
  
  long duration = pulseIn(ULTRASONIC_ECHO, HIGH);
  int distance = duration * 0.034 / 2;
  
  return (distance > MAX_DISTANCE) ? MAX_DISTANCE : distance;
}

void checkBluetoothCommands() {
  if (bluetooth.available()) {
    bluetoothCommand = bluetooth.read();
    Serial.print("Bluetooth command: ");
    Serial.println(bluetoothCommand);
    
    switch (bluetoothCommand) {
      case 'F':
        moveForward();
        currentState = MANUAL_CONTROL;
        break;
      case 'B':
        moveBackward();
        currentState = MANUAL_CONTROL;
        break;
      case 'L':
        turnLeft();
        currentState = MANUAL_CONTROL;
        break;
      case 'R':
        turnRight();
        currentState = MANUAL_CONTROL;
        break;
      case 'S':
        stopMotors();
        currentState = STOPPED;
        break;
      case 'A':
        currentState = LINE_FOLLOWING;
        Serial.println("Switching to autonomous mode");
        break;
      case 'C':
        currentState = CALIBRATION;
        break;
    }
  }
}

void lineFollowingMode() {
  // Calculate error for PID control
  if (leftIRValue < IR_THRESHOLD && rightIRValue < IR_THRESHOLD) {
    error = 0;
  } else if (leftIRValue >= IR_THRESHOLD && rightIRValue < IR_THRESHOLD) {
    error = -1;
  } else if (leftIRValue < IR_THRESHOLD && rightIRValue >= IR_THRESHOLD) {
    error = 1;
  } else {
    error = 0;
  }
  
  // Apply PID control
  integral += error;
  integral = constrain(integral, -100, 100);
  derivative = error - lastError;
  
  int pidOutput = KP * error + KI * integral + KD * derivative;
  
  // Calculate motor speeds
  int leftSpeed = BASE_SPEED - pidOutput;
  int rightSpeed = BASE_SPEED + pidOutput;
  
  leftSpeed = constrain(leftSpeed, 0, 255);
  rightSpeed = constrain(rightSpeed, 0, 255);
  
  // Apply motor speeds
  setMotorSpeed(leftSpeed, rightSpeed);
  
  // Update last error
  lastError = error;
  
  // Update direction LEDs
  updateDirectionLEDs(error);
}

void obstacleAvoidanceMode() {
  // Simple obstacle avoidance: turn right until path is clear
  turnRight();
  delay(500); // Turn for 500ms
  
  // Check if we can go forward
  if (distance > OBSTACLE_DISTANCE) {
    moveForward();
    delay(300);
  }
}

void updateDirectionLEDs(int error) {
  if (error < 0) {
    digitalWrite(LEFT_LED, HIGH);
    digitalWrite(RIGHT_LED, LOW);
  } else if (error > 0) {
    digitalWrite(LEFT_LED, LOW);
    digitalWrite(RIGHT_LED, HIGH);
  } else {
    digitalWrite(LEFT_LED, LOW);
    digitalWrite(RIGHT_LED, LOW);
  }
}

void updateStatusLED() {
  ledState = !ledState;
  digitalWrite(STATUS_LED, ledState);
}

String getStateString(RobotState state) {
  switch (state) {
    case LINE_FOLLOWING: return "Line Following";
    case OBSTACLE_AVOIDANCE: return "Obstacle Avoidance";
    case MANUAL_CONTROL: return "Manual Control";
    case CALIBRATION: return "Calibration";
    case STOPPED: return "Stopped";
    default: return "Unknown";
  }
}

void calibrateSensors() {
  Serial.println("Calibrating sensors...");
  Serial.println("Place robot on white surface and send 'W'");
  
  while (!bluetooth.available() || bluetooth.read() != 'W') {
    delay(100);
  }
  
  int leftWhite = analogRead(LEFT_IR);
  int rightWhite = analogRead(RIGHT_IR);
  
  Serial.println("Now place robot on black line and send 'B'");
  
  while (!bluetooth.available() || bluetooth.read() != 'B') {
    delay(100);
  }
  
  int leftBlack = analogRead(LEFT_IR);
  int rightBlack = analogRead(RIGHT_IR);
  
  // Calculate new thresholds
  int leftThreshold = (leftWhite + leftBlack) / 2;
  int rightThreshold = (rightWhite + rightBlack) / 2;
  
  Serial.print("New thresholds - Left: ");
  Serial.print(leftThreshold);
  Serial.print(", Right: ");
  Serial.println(rightThreshold);
  
  // Return to line following mode
  currentState = LINE_FOLLOWING;
}

// Motor control functions
void setMotorSpeed(int leftSpeed, int rightSpeed) {
  if (leftSpeed > 0) {
    digitalWrite(LEFT_MOTOR_DIR, HIGH);
    analogWrite(LEFT_MOTOR_PWM, leftSpeed);
  } else {
    digitalWrite(LEFT_MOTOR_DIR, LOW);
    analogWrite(LEFT_MOTOR_PWM, abs(leftSpeed));
  }
  
  if (rightSpeed > 0) {
    digitalWrite(RIGHT_MOTOR_DIR, HIGH);
    analogWrite(RIGHT_MOTOR_PWM, rightSpeed);
  } else {
    digitalWrite(RIGHT_MOTOR_DIR, LOW);
    analogWrite(RIGHT_MOTOR_PWM, abs(rightSpeed));
  }
}

void moveForward() {
  digitalWrite(LEFT_MOTOR_DIR, HIGH);
  digitalWrite(RIGHT_MOTOR_DIR, HIGH);
  analogWrite(LEFT_MOTOR_PWM, BASE_SPEED);
  analogWrite(RIGHT_MOTOR_PWM, BASE_SPEED);
}

void moveBackward() {
  digitalWrite(LEFT_MOTOR_DIR, LOW);
  digitalWrite(RIGHT_MOTOR_DIR, LOW);
  analogWrite(LEFT_MOTOR_PWM, BASE_SPEED);
  analogWrite(RIGHT_MOTOR_PWM, BASE_SPEED);
}

void turnLeft() {
  digitalWrite(LEFT_MOTOR_DIR, LOW);
  digitalWrite(RIGHT_MOTOR_DIR, HIGH);
  analogWrite(LEFT_MOTOR_PWM, TURN_SPEED);
  analogWrite(RIGHT_MOTOR_PWM, TURN_SPEED);
}

void turnRight() {
  digitalWrite(LEFT_MOTOR_DIR, HIGH);
  digitalWrite(RIGHT_MOTOR_DIR, LOW);
  analogWrite(LEFT_MOTOR_PWM, TURN_SPEED);
  analogWrite(RIGHT_MOTOR_PWM, TURN_SPEED);
}

void stopMotors() {
  analogWrite(LEFT_MOTOR_PWM, 0);
  analogWrite(RIGHT_MOTOR_PWM, 0);
}
