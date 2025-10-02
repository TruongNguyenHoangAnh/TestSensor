#include <Arduino.h>
#include "dht20_sensor.h"
#include "gps_neo6m.h"
#include "sensor_config.h"

// Create sensor instances
DHT20Sensor dht20;
GPSNeo6M gpsModule(GPS_RX_PIN, GPS_TX_PIN, GPS_BAUD_RATE);

// Variables for timing
unsigned long lastDHTReading = 0;
unsigned long lastGPSReading = 0;

void setup() {
  // Initialize serial communication
  Serial.begin(SERIAL_BAUD_RATE);
  Serial.println("=== Multi Sensor System Starting ===");
  
  // Initialize DHT20 sensor
  Serial.println("Initializing DHT20...");
  if (dht20.begin()) {
    Serial.println("✅ DHT20 sensor initialized successfully!");
  } else {
    Serial.println("❌ Failed to initialize DHT20 sensor!");
  }
  
  // Initialize GPS module
  Serial.println("Initializing GPS NEO-6M...");
  if (gpsModule.begin()) {
    Serial.println("✅ GPS module initialized successfully!");
  } else {
    Serial.println("❌ Failed to initialize GPS module!");
  }
  
  Serial.println("=== System Ready ===\n");
}

void loop() {
  // Read DHT20 sensor
  if (millis() - lastDHTReading >= DHT20_READING_INTERVAL) {
    lastDHTReading = millis();
    
    Serial.println("--- DHT20 Sensor ---");
    if (dht20.readSensor()) {
      float temperature = dht20.readTemperature();
      float humidity = dht20.readHumidity();
      
      Serial.print("🌡️  Temperature: ");
      Serial.print(temperature, 2);
      Serial.println(" °C");
      Serial.print("💧 Humidity: ");
      Serial.print(humidity, 2);
      Serial.println(" %");
    } else {
      Serial.println("❌ Error reading DHT20 sensor");
    }
    Serial.println();
  }
  
  // Read GPS module
  if (millis() - lastGPSReading >= GPS_READING_INTERVAL) {
    lastGPSReading = millis();
    
    Serial.println("--- GPS NEO-6M ---");
    
    // Feed GPS data
    gpsModule.feedGPS();
    
    if (gpsModule.isDataValid()) {
      Serial.print("📍 Location: ");
      Serial.println(gpsModule.getLocationString());
      Serial.print("⛰️  Altitude: ");
      Serial.print(gpsModule.getAltitude(), 2);
      Serial.println(" m");
      Serial.print("🚗 Speed: ");
      Serial.println(gpsModule.getSpeedString());
      Serial.print("🧭 Course: ");
      Serial.println(gpsModule.getCourseString());
      Serial.print("📅 Date/Time: ");
      Serial.println(gpsModule.getDateTimeString());
      Serial.print("🛰️  Satellites: ");
      Serial.println(gpsModule.getSatellites());
    } else {
      Serial.print("📡 GPS Status: ");
      Serial.println(gpsModule.getGPSStatus());
      
      if (gpsModule.getSatellites() > 0) {
        Serial.print("🛰️  Satellites visible: ");
        Serial.println(gpsModule.getSatellites());
      }
    }
    Serial.println();
  }
  
  // Check for new GPS data more frequently
  if (gpsModule.isNewDataAvailable()) {
    // Process new GPS data if needed
  }
  
  delay(100); // Small delay to prevent overwhelming serial output
}