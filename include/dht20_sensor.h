#ifndef DHT20_SENSOR_H
#define DHT20_SENSOR_H

#include <DHT20.h>
#include <Wire.h>

class DHT20Sensor {
private:
    DHT20 dht;
    bool initialized;
    
public:
    // Constructor
    DHT20Sensor();
    
    // Initialization
    bool begin();
    
    // Reading functions
    float readTemperature();
    float readHumidity();
    bool readSensor();
    
    // Status check
    bool isConnected();
    uint8_t getStatus();
    
    // Utility functions
    void printSensorInfo();
    String getTemperatureString();
    String getHumidityString();
};

#endif // DHT20_SENSOR_H