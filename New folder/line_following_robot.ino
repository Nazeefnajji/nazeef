/*
 * Line Following Robot - Arduino Sketch
 * 
 * This robot uses IR sensors to detect a black line on a white surface
 * and follows it autonomously using differential drive control.
 * 
 * Hardware Requirements:
 * - Arduino Uno/Nano/Mega
 * - 2x IR sensors (TCRT5000 or similar)
 * - 2x DC motors with L298N motor driver
 * - 6V-12V power supply
 * - Chassis with wheels
 * 
 * Pin Connections:
 * - Left IR Sensor: A0
 * - Right IR Sensor: A1
 * - Left Motor: D5 (PWM), D6 (Direction)
 * - Right Motor: D9 (PWM), D10 (Direction)
 * - Enable pins: D4 (Left), D7 (Right)
 * 
 * Created by: Mohammed Nazeef
 * Date: 2024
 */

// Pin definitions
#define LEFT_IR_SENSOR A0    // Left IR sensor analog pin
#define RIGHT_IR_SENSOR A1   // Right IR sensor analog pin

#define LEFT_MOTOR_PWM 5     // Left motor PWM speed control
#define LEFT_MOTOR_DIR 6     // Left motor direction control
#define LEFT_MOTOR_EN 4      // Left motor enable

#define RIGHT_MOTOR_PWM 9    // Right motor PWM speed control
#define RIGHT_MOTOR_DIR 10   // Right motor direction control
#define RIGHT_MOTOR_EN 7     // Right motor enable

// Constants
#define IR_THRESHOLD 500     // Threshold for line detection (adjust based on your sensors)
#define BASE_SPEED 150       // Base motor speed (0-255)
#define TURN_SPEED 120       // Speed when turning (0-255)
#define STOP_SPEED 0         // Stop speed

// PID control constants
#define KP 2.0               // Proportional gain
#define KI 0.1               // Integral gain
#define KD 1.0               // Derivative gain

// Global variables
int leftIRValue = 0;
int rightIRValue = 0;
int error = 0;
int lastError = 0;
int integral = 0;
int derivative = 0;

// Function prototypes
void setup();
void loop();
void readIRSensors();
void calculateError();
void applyPIDControl();
void setMotorSpeed(int leftSpeed, int rightSpeed);
void moveForward();
void moveBackward();
void turnLeft();
void turnRight();
void stopMotors();
void calibrateSensors();

void setup() {
  // Initialize serial communication for debugging
  Serial.begin(9600);
  Serial.println("Line Following Robot Starting...");
  
  // Configure motor control pins
  pinMode(LEFT_MOTOR_PWM, OUTPUT);
  pinMode(LEFT_MOTOR_DIR, OUTPUT);
  pinMode(LEFT_MOTOR_EN, OUTPUT);
  
  pinMode(RIGHT_MOTOR_PWM, OUTPUT);
  pinMode(RIGHT_MOTOR_DIR, OUTPUT);
  pinMode(RIGHT_MOTOR_EN, OUTPUT);
  
  // Configure IR sensor pins (analog pins don't need pinMode)
  
  // Enable motors
  digitalWrite(LEFT_MOTOR_EN, HIGH);
  digitalWrite(RIGHT_MOTOR_EN, HIGH);
  
  // Initial stop
  stopMotors();
  
  // Optional: Calibrate sensors
  // calibrateSensors();
  
  Serial.println("Robot ready! Place on line to start.");
  delay(2000); // Give time to position robot
}

void loop() {
  // Read sensor values
  readIRSensors();
  
  // Calculate error for PID control
  calculateError();
  
  // Apply PID control and move motors
  applyPIDControl();
  
  // Small delay for stability
  delay(50);
}

void readIRSensors() {
  leftIRValue = analogRead(LEFT_IR_SENSOR);
  rightIRValue = analogRead(RIGHT_IR_SENSOR);
  
  // Debug output (comment out for production)
  Serial.print("Left IR: ");
  Serial.print(leftIRValue);
  Serial.print(" | Right IR: ");
  Serial.println(rightIRValue);
}

void calculateError() {
  // Calculate error based on sensor readings
  // Positive error means robot needs to turn right
  // Negative error means robot needs to turn left
  
  if (leftIRValue < IR_THRESHOLD && rightIRValue < IR_THRESHOLD) {
    // Both sensors on white surface - robot is centered
    error = 0;
  } else if (leftIRValue >= IR_THRESHOLD && rightIRValue < IR_THRESHOLD) {
    // Left sensor on black line - turn left
    error = -1;
  } else if (leftIRValue < IR_THRESHOLD && rightIRValue >= IR_THRESHOLD) {
    // Right sensor on black line - turn right
    error = 1;
  } else {
    // Both sensors on black line - continue straight or slight adjustment
    error = 0;
  }
}

void applyPIDControl() {
  // Calculate PID terms
  integral += error;
  derivative = error - lastError;
  
  // Limit integral to prevent windup
  integral = constrain(integral, -100, 100);
  
  // Calculate PID output
  int pidOutput = KP * error + KI * integral + KD * derivative;
  
  // Calculate motor speeds
  int leftSpeed = BASE_SPEED - pidOutput;
  int rightSpeed = BASE_SPEED + pidOutput;
  
  // Constrain speeds to valid range
  leftSpeed = constrain(leftSpeed, 0, 255);
  rightSpeed = constrain(rightSpeed, 0, 255);
  
  // Apply motor speeds
  setMotorSpeed(leftSpeed, rightSpeed);
  
  // Update last error
  lastError = error;
  
  // Debug output
  Serial.print("Error: ");
  Serial.print(error);
  Serial.print(" | PID: ");
  Serial.print(pidOutput);
  Serial.print(" | Left: ");
  Serial.print(leftSpeed);
  Serial.print(" | Right: ");
  Serial.println(rightSpeed);
}

void setMotorSpeed(int leftSpeed, int rightSpeed) {
  // Left motor control
  if (leftSpeed > 0) {
    digitalWrite(LEFT_MOTOR_DIR, HIGH);  // Forward
    analogWrite(LEFT_MOTOR_PWM, leftSpeed);
  } else {
    digitalWrite(LEFT_MOTOR_DIR, LOW);   // Backward
    analogWrite(LEFT_MOTOR_PWM, abs(leftSpeed));
  }
  
  // Right motor control
  if (rightSpeed > 0) {
    digitalWrite(RIGHT_MOTOR_DIR, HIGH); // Forward
    analogWrite(RIGHT_MOTOR_PWM, rightSpeed);
  } else {
    digitalWrite(RIGHT_MOTOR_DIR, LOW);  // Backward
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
  analogWrite(LEFT_MOTOR_PWM, STOP_SPEED);
  analogWrite(RIGHT_MOTOR_PWM, STOP_SPEED);
}

void calibrateSensors() {
  Serial.println("Calibrating sensors...");
  Serial.println("Place robot on white surface and press any key");
  
  // Wait for user input
  while (!Serial.available()) {
    delay(100);
  }
  
  // Read white surface values
  int leftWhite = analogRead(LEFT_IR_SENSOR);
  int rightWhite = analogRead(RIGHT_IR_SENSOR);
  
  Serial.println("Now place robot on black line and press any key");
  
  // Wait for user input
  while (!Serial.available()) {
    delay(100);
  }
  
  // Read black line values
  int leftBlack = analogRead(LEFT_IR_SENSOR);
  int rightBlack = analogRead(RIGHT_IR_SENSOR);
  
  // Calculate thresholds
  int leftThreshold = (leftWhite + leftBlack) / 2;
  int rightThreshold = (rightWhite + rightBlack) / 2;
  
  Serial.print("Left threshold: ");
  Serial.println(leftThreshold);
  Serial.print("Right threshold: ");
  Serial.println(rightThreshold);
  
  // Clear serial buffer
  while (Serial.available()) {
    Serial.read();
  }
}
