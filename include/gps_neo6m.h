#ifndef GPS_NEO6M_H
#define GPS_NEO6M_H

#include <TinyGPSPlus.h>
#include <HardwareSerial.h>
#include <Arduino.h>

class GPSNeo6M {
private:
    TinyGPSPlus gps;
    HardwareSerial* gpsSerial;
    uint8_t rxPin;
    uint8_t txPin;
    uint32_t baudRate;
    bool initialized;
    
    // GPS data structure
    struct GPSData {
        double latitude;
        double longitude;
        double altitude;
        float speed;
        float course;
        uint8_t satellites;
        uint32_t hdop;
        bool valid;
    };
    
    GPSData currentData;
    
public:
    // Constructor
    GPSNeo6M(uint8_t rxPin = 16, uint8_t txPin = 17, uint32_t baudRate = 9600);
    
    // Initialization
    bool begin();
    void end();
    
    // Data reading methods
    bool readGPS();
    bool isDataValid();
    
    // Location methods
    double getLatitude();
    double getLongitude();
    double getAltitude();
    String getLocationString();
    
    // Speed and course methods
    float getSpeed();
    float getCourse();
    String getSpeedString();
    String getCourseString();
    
    // Date and time methods
    String getDateString();
    String getTimeString();
    String getDateTimeString();
    
    // Satellite information
    uint8_t getSatellites();
    uint32_t getHDOP();
    
    // Utility methods
    void printGPSInfo();
    String getGPSStatus();
    bool hasSignal();
    
    // Distance calculation
    double distanceBetween(double lat1, double lng1, double lat2, double lng2);
    double courseTo(double lat1, double lng1, double lat2, double lng2);
    
    // Raw NMEA data
    void feedGPS();
    bool isNewDataAvailable();
};

#endif // GPS_NEO6M_H