#include <Arduino.h>
#include "dht20_sensor.h"

// Create DHT20 sensor instance
DHT20Sensor dht20;

// Variables for timing
unsigned long lastReading = 0;
const unsigned long readingInterval = 2000; // Read every 2 seconds

void setup() {
  // Initialize serial communication
  Serial.begin(115200);
  Serial.println("DHT20 Sensor Test Starting...");
  
  // Initialize the DHT20 sensor
  if (dht20.begin()) {
    Serial.println("DHT20 sensor initialized successfully!");
    dht20.printSensorInfo();
  } else {
    Serial.println("Failed to initialize DHT20 sensor!");
  }
}

void loop() {
  // Check if it's time to read the sensor
  if (millis() - lastReading >= readingInterval) {
    lastReading = millis();
    
    // Read sensor data
    if (dht20.readSensor()) {
      float temperature = dht20.readTemperature();
      float humidity = dht20.readHumidity();
      
      // Print readings to serial monitor
      Serial.println("--- DHT20 Readings ---");
      Serial.print("Temperature: ");
      Serial.print(temperature, 2);
      Serial.println(" °C");
      Serial.print("Humidity: ");
      Serial.print(humidity, 2);
      Serial.println(" %");
      Serial.println("--------------------");
      
      // Check for valid readings
      if (isnan(temperature) || isnan(humidity)) {
        Serial.println("Warning: Invalid sensor reading!");
      }
    } else {
      Serial.println("Error: Failed to read DHT20 sensor");
    }
  }
  
  // Add a small delay to prevent overwhelming the serial output
  delay(100);
}