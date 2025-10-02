#include "gps_neo6m.h"

// Constructor
GPSNeo6M::GPSNeo6M(uint8_t rxPin, uint8_t txPin, uint32_t baudRate) 
    : rxPin(rxPin), txPin(txPin), baudRate(baudRate), initialized(false) {
    gpsSerial = new HardwareSerial(2); // Use Serial2 for ESP32
    
    // Initialize GPS data structure
    currentData.latitude = 0.0;
    currentData.longitude = 0.0;
    currentData.altitude = 0.0;
    currentData.speed = 0.0;
    currentData.course = 0.0;
    currentData.satellites = 0;
    currentData.hdop = 0;
    currentData.valid = false;
}

// Initialize GPS module
bool GPSNeo6M::begin() {
    gpsSerial->begin(baudRate, SERIAL_8N1, rxPin, txPin);
    
    // Wait for GPS module to initialize
    delay(1000);
    
    // Check for GPS data availability
    unsigned long startTime = millis();
    while (millis() - startTime < 5000) { // Wait up to 5 seconds
        feedGPS();
        if (gps.charsProcessed() > 10) {
            initialized = true;
            break;
        }
        delay(100);
    }
    
    return initialized;
}

// Stop GPS communication
void GPSNeo6M::end() {
    if (gpsSerial) {
        gpsSerial->end();
    }
    initialized = false;
}

// Read GPS data
bool GPSNeo6M::readGPS() {
    if (!initialized) return false;
    
    feedGPS();
    
    if (gps.location.isValid()) {
        currentData.latitude = gps.location.lat();
        currentData.longitude = gps.location.lng();
        currentData.valid = true;
    }
    
    if (gps.altitude.isValid()) {
        currentData.altitude = gps.altitude.meters();
    }
    
    if (gps.speed.isValid()) {
        currentData.speed = gps.speed.kmph();
    }
    
    if (gps.course.isValid()) {
        currentData.course = gps.course.deg();
    }
    
    if (gps.satellites.isValid()) {
        currentData.satellites = gps.satellites.value();
    }
    
    if (gps.hdop.isValid()) {
        currentData.hdop = gps.hdop.hdop();
    }
    
    return currentData.valid;
}

// Check if GPS data is valid
bool GPSNeo6M::isDataValid() {
    return currentData.valid && gps.location.isValid();
}

// Get latitude
double GPSNeo6M::getLatitude() {
    return currentData.latitude;
}

// Get longitude
double GPSNeo6M::getLongitude() {
    return currentData.longitude;
}

// Get altitude
double GPSNeo6M::getAltitude() {
    return currentData.altitude;
}

// Get location as string
String GPSNeo6M::getLocationString() {
    if (!isDataValid()) {
        return "No GPS Fix";
    }
    
    return String("Lat: ") + String(currentData.latitude, 6) + 
           ", Lng: " + String(currentData.longitude, 6);
}

// Get speed in km/h
float GPSNeo6M::getSpeed() {
    return currentData.speed;
}

// Get course in degrees
float GPSNeo6M::getCourse() {
    return currentData.course;
}

// Get speed as string
String GPSNeo6M::getSpeedString() {
    if (!gps.speed.isValid()) {
        return "N/A";
    }
    return String(currentData.speed, 2) + " km/h";
}

// Get course as string
String GPSNeo6M::getCourseString() {
    if (!gps.course.isValid()) {
        return "N/A";
    }
    return String(currentData.course, 2) + "°";
}

// Get date as string
String GPSNeo6M::getDateString() {
    if (!gps.date.isValid()) {
        return "Invalid Date";
    }
    
    char dateStr[12];
    sprintf(dateStr, "%02d/%02d/%04d", 
            gps.date.day(), gps.date.month(), gps.date.year());
    return String(dateStr);
}

// Get time as string
String GPSNeo6M::getTimeString() {
    if (!gps.time.isValid()) {
        return "Invalid Time";
    }
    
    char timeStr[10];
    sprintf(timeStr, "%02d:%02d:%02d", 
            gps.time.hour(), gps.time.minute(), gps.time.second());
    return String(timeStr);
}

// Get date and time as string
String GPSNeo6M::getDateTimeString() {
    return getDateString() + " " + getTimeString();
}

// Get number of satellites
uint8_t GPSNeo6M::getSatellites() {
    return currentData.satellites;
}

// Get HDOP (Horizontal Dilution of Precision)
uint32_t GPSNeo6M::getHDOP() {
    return currentData.hdop;
}

// Print GPS information
void GPSNeo6M::printGPSInfo() {
    Serial.println("=== GPS NEO-6M Info ===");
    Serial.print("Status: ");
    Serial.println(getGPSStatus());
    
    if (isDataValid()) {
        Serial.println("Location: " + getLocationString());
        Serial.println("Altitude: " + String(getAltitude(), 2) + " m");
        Serial.println("Speed: " + getSpeedString());
        Serial.println("Course: " + getCourseString());
        Serial.println("Date/Time: " + getDateTimeString());
        Serial.println("Satellites: " + String(getSatellites()));
        Serial.println("HDOP: " + String(getHDOP()));
    }
    Serial.println("=======================");
}

// Get GPS status
String GPSNeo6M::getGPSStatus() {
    if (!initialized) {
        return "Not Initialized";
    }
    
    if (gps.charsProcessed() < 10) {
        return "No Data Received";
    }
    
    if (!gps.location.isValid()) {
        return "Searching for Satellites";
    }
    
    return "GPS Fix Available";
}

// Check if GPS has signal
bool GPSNeo6M::hasSignal() {
    return initialized && gps.location.isValid() && (getSatellites() >= 4);
}

// Calculate distance between two points
double GPSNeo6M::distanceBetween(double lat1, double lng1, double lat2, double lng2) {
    return TinyGPSPlus::distanceBetween(lat1, lng1, lat2, lng2);
}

// Calculate course to target
double GPSNeo6M::courseTo(double lat1, double lng1, double lat2, double lng2) {
    return TinyGPSPlus::courseTo(lat1, lng1, lat2, lng2);
}

// Feed GPS data from serial
void GPSNeo6M::feedGPS() {
    while (gpsSerial->available() > 0) {
        char c = gpsSerial->read();
        gps.encode(c);
    }
}

// Check if new GPS data is available
bool GPSNeo6M::isNewDataAvailable() {
    feedGPS();
    return gps.location.isUpdated() || 
           gps.date.isUpdated() || 
           gps.time.isUpdated() ||
           gps.speed.isUpdated() ||
           gps.course.isUpdated() ||
           gps.altitude.isUpdated() ||
           gps.satellites.isUpdated();
}