// ============================================================================
// Gesture Control Robot Kit - Complete Arduino Code
// ============================================================================
// Hardware: Arduino Nano ATmega328P
// Sensor: APDS-9960 Gesture Sensor
// Motor Driver: L298N
// ============================================================================

#include <Arduino_APDS9960.h>

// ============================================================================
// PIN DEFINITIONS
// ============================================================================

// APDS-9960 (I2C)
// SDA → A4 (Hardware I2C)
// SCL → A5 (Hardware I2C)

// L298N Motor Driver
#define ENA 5   // Left motor speed (PWM)
#define ENB 6   // Right motor speed (PWM)
#define IN1 7   // Left motor direction
#define IN2 8   // Left motor direction
#define IN3 9   // Right motor direction
#define IN4 10  // Right motor direction

// LED and Buzzer
#define LED_PIN 13
#define BUZZER_PIN 4

// ============================================================================
// MOTOR SPEED CONFIGURATION
// ============================================================================

int motorSpeed = 180;  // Range: 0-255 (adjustable)

// ============================================================================
// TIMING VARIABLES
// ============================================================================

unsigned long lastGestureTime = 0;
const unsigned long gestureTimeout = 1000;  // Stop after 1 second of no gesture

// ============================================================================
// SETUP FUNCTION
// ============================================================================

void setup() {
  // Initialize Serial Monitor
  Serial.begin(9600);
  while (!Serial);  // Wait for serial port to connect
  
  Serial.println("=================================");
  Serial.println("Gesture Control Robot Starting...");
  Serial.println("=================================");
  
  // Configure motor driver pins
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  
  // Configure LED and Buzzer
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  
  // Ensure motors start stopped (SAFETY)
  stopMotors();
  digitalWrite(LED_PIN, LOW);
  digitalWrite(BUZZER_PIN, LOW);
  
  // Initialize APDS-9960
  if (!APDS.begin()) {
    Serial.println("ERROR: APDS-9960 initialization failed!");
    Serial.println("Please check wiring:");
    Serial.println("  SDA → A4");
    Serial.println("  SCL → A5");
    
    // Continuous LED ON to indicate error
    digitalWrite(LED_PIN, HIGH);
    
    // Halt program - do not continue
    while (1) {
      delay(1000);
    }
  }
  
  Serial.println("APDS-9960 initialized successfully");
  
  // Enable gesture detection
  APDS.setGestureSensitivity(80);  // Sensitivity: 1-100 (default 80)
  
  Serial.println("Gesture detection enabled");
  Serial.println("Motor speed: " + String(motorSpeed));
  Serial.println("Waiting for gestures...");
  Serial.println("=================================");
  
  // Success beep
  beep(100);
  delay(100);
  beep(100);
  
  lastGestureTime = millis();
}

// ============================================================================
// MAIN LOOP
// ============================================================================

void loop() {
  // Check if gesture is available
  if (APDS.gestureAvailable()) {
    int gesture = APDS.readGesture();
    
    // Update last gesture time
    lastGestureTime = millis();
    
    // Process gesture
    switch (gesture) {
      case GESTURE_UP:
        Serial.println("Gesture: UP");
        moveForward();
        feedbackOn();
        break;
        
      case GESTURE_DOWN:
        Serial.println("Gesture: DOWN");
        moveBackward();
        feedbackOn();
        break;
        
      case GESTURE_LEFT:
        Serial.println("Gesture: LEFT");
        turnLeft();
        feedbackOn();
        break;
        
      case GESTURE_RIGHT:
        Serial.println("Gesture: RIGHT");
        turnRight();
        feedbackOn();
        break;
        
      default:
        // Unknown gesture - ignore
        break;
    }
  }
  
  // Auto-stop if no gesture received within timeout period (SAFETY)
  if (millis() - lastGestureTime > gestureTimeout) {
    stopMotors();
    digitalWrite(LED_PIN, LOW);
  }
  
  // Small delay to prevent overwhelming the sensor
  delay(10);
}

// ============================================================================
// MOTOR CONTROL FUNCTIONS
// ============================================================================

void moveForward() {
  // Left motor forward
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  analogWrite(ENA, motorSpeed);
  
  // Right motor forward
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  analogWrite(ENB, motorSpeed);
}

void moveBackward() {
  // Left motor backward
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  analogWrite(ENA, motorSpeed);
  
  // Right motor backward
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  analogWrite(ENB, motorSpeed);
}

void turnLeft() {
  // Left motor stopped
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  analogWrite(ENA, 0);
  
  // Right motor forward
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  analogWrite(ENB, motorSpeed);
}

void turnRight() {
  // Left motor forward
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  analogWrite(ENA, motorSpeed);
  
  // Right motor stopped
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
  analogWrite(ENB, 0);
}

void stopMotors() {
  // Stop both motors
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
}

// ============================================================================
// FEEDBACK FUNCTIONS
// ============================================================================

void feedbackOn() {
  // LED briefly ON
  digitalWrite(LED_PIN, HIGH);
  
  // Short beep
  beep(50);
}

void beep(int duration) {
  digitalWrite(BUZZER_PIN, HIGH);
  delay(duration);
  digitalWrite(BUZZER_PIN, LOW);
}

// ============================================================================
// END OF CODE
// ============================================================================
