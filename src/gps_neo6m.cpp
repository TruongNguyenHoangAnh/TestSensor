
#include "gps_neo6m.h"
#include <Arduino.h>

GPSNeo6M::GPSNeo6M(int rxPin, int txPin, long baud)
	: _rxPin(rxPin), _txPin(txPin), _baud(baud), _serial(2) {}

void GPSNeo6M::begin() {
	_serial.begin(_baud, SERIAL_8N1, _rxPin, _txPin);
	Serial.println("=== GPS NEO-6M Test ===");
	Serial.println("Waiting for GPS signal...");
}

void GPSNeo6M::read() {
	while (_serial.available() > 0) {
		_gps.encode(_serial.read());
	}
}

void GPSNeo6M::printLocation() {
	if (_gps.location.isUpdated()) {
		Serial.print("Latitude : ");
		Serial.println(_gps.location.lat(), 6);
		Serial.print("Longitude: ");
		Serial.println(_gps.location.lng(), 6);
		Serial.print("Satellites: ");
		Serial.println(_gps.satellites.value());
		Serial.println("-----------------------");
	}
}
