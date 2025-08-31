#include <Arduino.h>
#include <SimpleDHT.h>

// Pin definitions
#define DHTPIN 2
#define RED_PIN 3
#define GREEN_PIN 5
#define BLUE_PIN 6

// Global variables
SimpleDHT11 dht11(DHTPIN);
unsigned long lastBlinkTime = 0;
unsigned long lastReadTime = 0;
const long sensorReadInterval = 2000; // 2 seconds
byte lastTemperature = 0; // Store the last valid temperature reading

// Set a global dimming factor between 0.0 and 1.0
// 1.0 = full brightness, 0.5 = half brightness, 0.25 = quarter brightness
const float DIM_FACTOR = 0.05; 

// Predefined temperature thresholds for LED colors
const float COLD_TEMP = 21.0;
const float COOL_TEMP = 24.0;
const float LIGHT_TEMP = 27.0;
const float MILD_TEMP = 30.0;
const float WARM_TEMP = 33.0;

// Set RGB LED color with dimming
void setColor(uint8_t r, uint8_t g, uint8_t b) {
  // Apply the dimming factor to each color component
  uint8_t dimmedR = r * DIM_FACTOR;
  uint8_t dimmedG = g * DIM_FACTOR;
  uint8_t dimmedB = b * DIM_FACTOR;
  
  analogWrite(RED_PIN, dimmedR);
  analogWrite(GREEN_PIN, dimmedG);
  analogWrite(BLUE_PIN, dimmedB);
}

void setup() {
  Serial.begin(9600);
  Serial.println(F("Starting temperature measurement ..."));

  // Initialize LED pins
  pinMode(RED_PIN, OUTPUT);
  pinMode(GREEN_PIN, OUTPUT);
  pinMode(BLUE_PIN, OUTPUT);

  // LED Test Sequence
  Serial.println(F("Testing LED colors..."));

  Serial.println(F("Deep Blue..."));
  setColor(0, 0, 255); // Deep Blue
  delay(2000);

  Serial.println(F("Sky Blue..."));
  setColor(0, 150, 255); // Sky Blue
  delay(2000);

  Serial.println(F("Green..."));
  setColor(0, 204, 0); // Green
  delay(2000);

  Serial.println(F("Violett..."));
  setColor(76, 0, 153); // Violet
  delay(2000);
  
  Serial.println(F("Orange..."));
  setColor(255, 128, 0); // Orange
  delay(2000);
  
  Serial.println(F("Red..."));
  setColor(255, 0, 0); // Red
  delay(2000);
  
  Serial.println(F("Off..."));
  setColor(0, 0, 0); // Off
  
  Serial.println(F("LED test complete."));
}
// Update LED color based on temperature
void updateLED(float tempCelsius) {
  if (tempCelsius < COLD_TEMP) {
    setColor(0, 0, 255); // Deep Blue
  } else if (tempCelsius < COOL_TEMP) {
    setColor(0, 150, 255); // Sky Blue
  } else if (tempCelsius < LIGHT_TEMP) {
    setColor(0, 204, 0); // Green
  } else if (tempCelsius < MILD_TEMP) {
    setColor(76, 0, 153); // Violet
  } else if (tempCelsius < WARM_TEMP) {
    setColor(255, 128, 0); // Orange
  } else {
    setColor(255, 0, 0); // Red
  }
}

void loop() {
  unsigned long currentMillis = millis();
  
  // Check if it's time to read the sensor again (once every 2 seconds)
  if (currentMillis - lastReadTime >= sensorReadInterval) {
    lastReadTime = currentMillis;
    
    byte temperature = 0;
    byte humidity = 0;
    
    // Read the sensor
    int err = dht11.read(&temperature, &humidity, NULL);

    // If reading is successful, update the last known temperature
    if (err == 0) {
      lastTemperature = temperature;
      Serial.print("Temperature: ");
      Serial.print((float)lastTemperature);
      Serial.println(" °C");
    } else {
      Serial.print("Failed to read from DHT sensor! Error Code: ");
      Serial.println(err);
    }
  }

  // Always update the LED's state based on the last valid temperature reading
  updateLED(lastTemperature);
} 
