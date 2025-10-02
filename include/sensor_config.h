#ifndef SENSOR_CONFIG_H
#define SENSOR_CONFIG_H

// DHT20 Configuration
#define DHT20_ADDRESS 0x38        // I2C address của DHT20
#define DHT20_READING_INTERVAL 2000  // Khoảng thời gian đọc (ms)

// I2C Pins for ESP32
#define I2C_SDA_PIN 21           // GPIO 21 - I2C Data
#define I2C_SCL_PIN 22           // GPIO 22 - I2C Clock
#define I2C_FREQUENCY 100000     // I2C frequency (100kHz)

// GPS NEO-6M Configuration
#define GPS_RX_PIN 16            // GPIO 16 - GPS TX to ESP32 RX
#define GPS_TX_PIN 17            // GPIO 17 - GPS RX to ESP32 TX
#define GPS_BAUD_RATE 9600       // GPS baud rate
#define GPS_READING_INTERVAL 1000 // Khoảng thời gian đọc GPS (ms)

// Serial Configuration
#define SERIAL_BAUD_RATE 115200  // Tốc độ Serial

// Sensor Error Codes
#define SENSOR_OK 0
#define SENSOR_ERROR_NOT_CONNECTED 1
#define SENSOR_ERROR_READ_FAILED 2
#define SENSOR_ERROR_INVALID_DATA 3

// Temperature and Humidity Limits
#define TEMP_MIN_VALID -40.0     // Nhiệt độ tối thiểu hợp lệ (°C)
#define TEMP_MAX_VALID 85.0      // Nhiệt độ tối đa hợp lệ (°C)
#define HUMIDITY_MIN_VALID 0.0   // Độ ẩm tối thiểu hợp lệ (%)
#define HUMIDITY_MAX_VALID 100.0 // Độ ẩm tối đa hợp lệ (%)

#endif // SENSOR_CONFIG_H