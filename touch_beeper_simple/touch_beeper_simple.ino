/*
 * Simple Touch-Controlled Beeper for CrowPanel ESP32-C3 1.28"
 * NO DISPLAY VERSION - Just beeper and Serial output
 * 
 * This version avoids the TFT_eSPI configuration issue
 * Use this to verify the beeper and touch are working
 * 
 * Pin Configuration:
 * - Beeper: GPIO3
 * - Touch I2C: SDA=4, SCL=5
 * - Button: GPIO1
 */

#include <Arduino.h>
#include <Wire.h>

// PIN DEFINITIONS
#define BEEPER_PIN 3       // Buzzer from schematic
#define I2C_SDA 4          // Touch SDA
#define I2C_SCL 5          // Touch SCL
#define BUTTON_PIN 1       // Onboard button

// Touch controller I2C address
#define CST816S_ADDRESS 0x15

// Touch registers
#define CST816S_REG_TOUCH_POINTS 0x02
#define CST816S_REG_TOUCH1_X_H 0x03
#define CST816S_REG_TOUCH1_Y_H 0x05

// Touch variables
int16_t touchX = 0;
int16_t touchY = 0;
bool touched = false;

// Beeper variables
int currentFreq = 1000;
const int MIN_FREQ = 200;
const int MAX_FREQ = 3000;
bool soundEnabled = false;

void setup() {
  Serial.begin(115200);
  delay(1000);
  
  Serial.println("\n=== CrowPanel Touch Beeper (No Display) ===");
  Serial.println("Beeper: GPIO3");
  Serial.println("Touch I2C: SDA=4, SCL=5\n");
  
  // Initialize beeper pin
  pinMode(BEEPER_PIN, OUTPUT);
  digitalWrite(BEEPER_PIN, LOW);
  Serial.println("✓ Beeper initialized");
  delay(100);
  
  // Initialize I2C
  Serial.println("Initializing I2C...");
  Wire.begin(I2C_SDA, I2C_SCL);
  delay(200);
  
  // Scan for touch controller
  Serial.print("Scanning for CST816S at 0x");
  Serial.print(CST816S_ADDRESS, HEX);
  Serial.print("... ");
  
  Wire.beginTransmission(CST816S_ADDRESS);
  byte error = Wire.endTransmission();
  
  if (error == 0) {
    Serial.println("FOUND ✓");
  } else {
    Serial.println("NOT FOUND ✗");
  }
  delay(100);
  
  // Startup sound sequence
  Serial.println("\nPlaying startup sound...");
  tone(BEEPER_PIN, 1000, 150);
  delay(200);
  tone(BEEPER_PIN, 1500, 150);
  delay(200);
  tone(BEEPER_PIN, 2000, 150);
  delay(300);
  
  Serial.println("\n=== Ready ===");
  Serial.println("Touch the screen and slide up/down!");
  Serial.println("Frequency range: 200-3000 Hz");
  Serial.println("Serial output format: [Y position] -> [Frequency]\n");
}

void loop() {
  // Read touch data
  if (readTouch()) {
    if (!soundEnabled) {
      soundEnabled = true;
      Serial.println(">> Touch detected!");
    }
    
    // Calculate frequency based on Y position
    // Y=0 (top) = high pitch, Y=240 (bottom) = low pitch
    int newFreq = map(touchY, 0, 240, MAX_FREQ, MIN_FREQ);
    newFreq = constrain(newFreq, MIN_FREQ, MAX_FREQ);
    
    // Update if frequency changed significantly
    if (abs(newFreq - currentFreq) > 20) {
      currentFreq = newFreq;
      
      // Play the tone
      tone(BEEPER_PIN, currentFreq);
      
      // Print to serial
      Serial.print("[");
      Serial.print(touchY);
      Serial.print("] -> ");
      Serial.print(currentFreq);
      Serial.print(" Hz");
      
      // Add visual bar
      int barLength = map(currentFreq, MIN_FREQ, MAX_FREQ, 0, 30);
      Serial.print(" |");
      for (int i = 0; i < barLength; i++) {
        Serial.print("=");
      }
      Serial.println("|");
    }
  } else {
    // No touch - stop beeper
    if (soundEnabled) {
      noTone(BEEPER_PIN);
      digitalWrite(BEEPER_PIN, LOW);
      soundEnabled = false;
      Serial.println("<< Touch released\n");
    }
  }
  
  delay(20);
}

bool readTouch() {
  Wire.beginTransmission(CST816S_ADDRESS);
  Wire.write(CST816S_REG_TOUCH_POINTS);
  if (Wire.endTransmission() != 0) {
    return false;
  }
  
  Wire.requestFrom(CST816S_ADDRESS, 6);
  
  if (Wire.available() >= 6) {
    uint8_t points = Wire.read() & 0x0F;
    
    if (points == 0) {
      touched = false;
      return false;
    }
    
    // Read X coordinate
    uint8_t xHigh = Wire.read();
    uint8_t xLow = Wire.read();
    touchX = ((xHigh & 0x0F) << 8) | xLow;
    
    // Read Y coordinate
    uint8_t yHigh = Wire.read();
    uint8_t yLow = Wire.read();
    touchY = ((yHigh & 0x0F) << 8) | yLow;
    
    touched = true;
    return true;
  }
  
  touched = false;
  return false;
}
