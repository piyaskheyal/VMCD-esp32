#include <Arduino.h>

// Motor driver pins
#define ENA_PIN 27  // PWM for speed
#define IN1_PIN 25  // Direction control 1
#define IN2_PIN 26  // Direction control 2

// PWM settings
const int PWM_CHANNEL = 0;  // LEDC channel (0-15)
const int PWM_FREQ = 5000;  // PWM frequency in Hz
const int PWM_RESOLUTION = 8;  // 8-bit resolution (0-255)

// Motor state
int currentSpeed = 0;  // PWM value (0-255)
String currentDirection = "clc";  // Default: clockwise
String lastCommand = "";  // Store last received command

void setup() {
  // Initialize serial communication
  Serial.begin(115200);
  delay(1000); // Wait for Serial
  Serial.println("ESP32 Motor Control Initialized");
  Serial.println("Waiting for commands in format: speed,direction (e.g., 128,clc)");

  // Configure pins
  pinMode(IN1_PIN, OUTPUT);
  pinMode(IN2_PIN, OUTPUT);
  pinMode(ENA_PIN, OUTPUT);

  // Initialize PWM
  ledcSetup(PWM_CHANNEL, PWM_FREQ, PWM_RESOLUTION);
  ledcAttachPin(ENA_PIN, PWM_CHANNEL);

  // Set initial motor state (stopped)
  digitalWrite(IN1_PIN, LOW);
  digitalWrite(IN2_PIN, LOW);
  ledcWrite(PWM_CHANNEL, 0);
  Serial.println("Motor stopped: enA=0, in1=LOW, in2=LOW");
}

void loop() {
  // Check for serial data
  if (Serial.available() > 0) {
    String command = Serial.readStringUntil('\n');
    command.trim();  // Remove whitespace
    lastCommand = command;
    Serial.print("Received command: '");
    Serial.print(command);
    Serial.println("'");

    // Parse command (format: speed,direction)
    int commaIndex = command.indexOf(',');
    if (commaIndex == -1) {
      Serial.println("Error: Invalid command format (expected speed,direction)");
      return;
    }

    String speedStr = command.substring(0, commaIndex);
    String direction = command.substring(commaIndex + 1);
    direction.toLowerCase();

    // Validate speed
    int speed = speedStr.toInt();
    if (speedStr.length() == 0 || speed < 0 || speed > 255) {
      Serial.println("Error: Speed must be a number between 0 and 255");
      return;
    }

    // Validate direction
    if (direction != "clc" && direction != "anticlc") {
      Serial.println("Error: Direction must be 'clc' or 'anticlc'");
      return;
    }

    // Update motor state
    currentSpeed = speed;
    currentDirection = direction;

    // Set direction pins
    if (speed == 0) {
      digitalWrite(IN1_PIN, LOW);
      digitalWrite(IN2_PIN, LOW);
      Serial.println("Motor stopped: in1=LOW, in2=LOW");
    } else if (direction == "clc") {
      digitalWrite(IN1_PIN, HIGH);
      digitalWrite(IN2_PIN, LOW);
      Serial.println("Direction set to clockwise: in1=HIGH, in2=LOW");
    } else {  // anticlc
      digitalWrite(IN1_PIN, LOW);
      digitalWrite(IN2_PIN, HIGH);
      Serial.println("Direction set to counterclockwise: in1=LOW, in2=HIGH");
    }

    // Set PWM
    ledcWrite(PWM_CHANNEL, speed);
    Serial.print("Speed set to: ");
    Serial.print(speed);
    Serial.print(" (PWM), Direction: ");
    Serial.println(direction);

    // Print full status
    Serial.print("Status - Speed: ");
    Serial.print(currentSpeed);
    Serial.print(", Direction: ");
    Serial.print(currentDirection);
    Serial.print(", enA: ");
    Serial.print(ledcRead(PWM_CHANNEL));
    Serial.print(", in1: ");
    Serial.print(digitalRead(IN1_PIN) ? "HIGH" : "LOW");
    Serial.print(", in2: ");
    Serial.println(digitalRead(IN2_PIN) ? "HIGH" : "LOW");
  }
}