#include <Arduino.h>

#include "gps_neo6m.h"

GPSNeo6M gps(16, 17, 9600);

void setup() {
  Serial.begin(115200);
  gps.begin();
}

void loop() {
  gps.read();
  gps.printLocation();
  delay(1000);
}
