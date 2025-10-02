#include "dht20_sensor.h"

// Constructor
DHT20Sensor::DHT20Sensor() : initialized(false) {
}

// Initialize the sensor
bool DHT20Sensor::begin() {
    Wire.begin();
    dht.begin();
    
    // Wait for sensor to stabilize
    delay(2000);
    
    initialized = isConnected();
    return initialized;
}

// Read temperature in Celsius
float DHT20Sensor::readTemperature() {
    if (!initialized) {
        return NAN;
    }
    
    if (dht.read() == DHT20_OK) {
        return dht.getTemperature();
    }
    return NAN;
}

// Read humidity in percentage
float DHT20Sensor::readHumidity() {
    if (!initialized) {
        return NAN;
    }
    
    if (dht.read() == DHT20_OK) {
        return dht.getHumidity();
    }
    return NAN;
}

// Read both temperature and humidity
bool DHT20Sensor::readSensor() {
    if (!initialized) {
        return false;
    }
    
    return (dht.read() == DHT20_OK);
}

// Check if sensor is connected
bool DHT20Sensor::isConnected() {
    return dht.isConnected();
}

// Get sensor status
uint8_t DHT20Sensor::getStatus() {
    return dht.readStatus();
}

// Print sensor information
void DHT20Sensor::printSensorInfo() {
    Serial.println("=== DHT20 Sensor Info ===");
    Serial.print("Connected: ");
    Serial.println(isConnected() ? "Yes" : "No");
    Serial.print("Status: 0x");
    Serial.println(getStatus(), HEX);
    
    if (initialized && readSensor()) {
        Serial.print("Temperature: ");
        Serial.print(dht.getTemperature(), 2);
        Serial.println(" °C");
        Serial.print("Humidity: ");
        Serial.print(dht.getHumidity(), 2);
        Serial.println(" %");
    }
    Serial.println("========================");
}

// Get temperature as formatted string
String DHT20Sensor::getTemperatureString() {
    if (!initialized) {
        return "N/A";
    }
    
    if (readSensor()) {
        return String(dht.getTemperature(), 2) + " °C";
    }
    return "Error";
}

// Get humidity as formatted string
String DHT20Sensor::getHumidityString() {
    if (!initialized) {
        return "N/A";
    }
    
    if (readSensor()) {
        return String(dht.getHumidity(), 2) + " %";
    }
    return "Error";
}