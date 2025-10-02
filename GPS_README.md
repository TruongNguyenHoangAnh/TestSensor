# GPS NEO-6M V2 Configuration

## Sơ đồ kết nối

### GPS NEO-6M V2 to ESP32:
- **VCC** → **3.3V** (hoặc 5V)
- **GND** → **GND**
- **TX** → **GPIO 16** (RX của ESP32)
- **RX** → **GPIO 17** (TX của ESP32)

## Thư viện sử dụng

Dự án sử dụng thư viện TinyGPSPlus để xử lý dữ liệu NMEA từ GPS NEO-6M V2.

```ini
lib_deps = 
    tinyu-zhao/TinyGPSPlus-ESP32@^0.0.2
```

## Tính năng chính

### 📍 **Vị trí và Navigation**
- ✅ Đọc tọa độ GPS (Latitude, Longitude)
- ✅ Đọc độ cao (Altitude)
- ✅ Tính toán khoảng cách giữa 2 điểm
- ✅ Tính toán hướng đến mục tiêu

### 🚗 **Chuyển động**
- ✅ Đọc tốc độ (Speed) - km/h
- ✅ Đọc hướng di chuyển (Course) - độ

### 🕐 **Thời gian**
- ✅ Đọc ngày tháng từ GPS
- ✅ Đọc thời gian UTC từ GPS

### 🛰️ **Thông tin tín hiệu**
- ✅ Số lượng vệ tinh kết nối
- ✅ HDOP (Horizontal Dilution of Precision)
- ✅ Kiểm tra chất lượng tín hiệu

## Cách sử dụng

```cpp
#include "gps_neo6m.h"

// Khởi tạo GPS (RX=16, TX=17, Baud=9600)
GPSNeo6M gpsModule(16, 17, 9600);

void setup() {
    Serial.begin(115200);
    
    if (gpsModule.begin()) {
        Serial.println("GPS initialized!");
    }
}

void loop() {
    // Cập nhật dữ liệu GPS
    gpsModule.feedGPS();
    
    if (gpsModule.isDataValid()) {
        // Hiển thị vị trí
        Serial.println("Location: " + gpsModule.getLocationString());
        Serial.println("Speed: " + gpsModule.getSpeedString());
        Serial.println("Satellites: " + String(gpsModule.getSatellites()));
    } else {
        Serial.println("Waiting for GPS fix...");
    }
    
    delay(1000);
}
```

## API Reference

### Khởi tạo
- `GPSNeo6M(rxPin, txPin, baudRate)` - Constructor
- `begin()` - Khởi tạo GPS module
- `end()` - Dừng GPS module

### Đọc dữ liệu
- `readGPS()` - Đọc và cập nhật dữ liệu GPS
- `isDataValid()` - Kiểm tra tính hợp lệ của dữ liệu
- `feedGPS()` - Cập nhật dữ liệu từ serial

### Vị trí
- `getLatitude()` - Vĩ độ
- `getLongitude()` - Kinh độ  
- `getAltitude()` - Độ cao (mét)
- `getLocationString()` - Chuỗi vị trí đã format

### Chuyển động
- `getSpeed()` - Tốc độ (km/h)
- `getCourse()` - Hướng (độ)
- `getSpeedString()` - Chuỗi tốc độ đã format
- `getCourseString()` - Chuỗi hướng đã format

### Thời gian
- `getDateString()` - Ngày tháng
- `getTimeString()` - Thời gian
- `getDateTimeString()` - Ngày giờ

### Tín hiệu
- `getSatellites()` - Số vệ tinh
- `getHDOP()` - HDOP value
- `hasSignal()` - Kiểm tra tín hiệu tốt

### Utility
- `printGPSInfo()` - In thông tin GPS
- `getGPSStatus()` - Trạng thái GPS
- `distanceBetween(lat1, lng1, lat2, lng2)` - Khoảng cách
- `courseTo(lat1, lng1, lat2, lng2)` - Hướng đến điểm

## Lưu ý quan trọng

1. **⚡ Nguồn điện**: GPS NEO-6M có thể dùng 3.3V hoặc 5V
2. **📡 Thời gian khởi động**: GPS cần 30s-2phút để có fix đầu tiên (cold start)
3. **🏢 Vị trí**: GPS hoạt động tốt nhất ở ngoài trời, tránh nhà cao tầng
4. **🔄 Tần số đọc**: Không nên đọc quá nhanh, khuyến nghị 1Hz (1 giây/lần)
5. **💾 Backup pin**: Một số module có pin backup để lưu thông tin vệ tinh

## Troubleshooting

### GPS không có tín hiệu:
- Kiểm tra kết nối RX/TX
- Đảm bảo ở ngoài trời có tầm nhìn rộng
- Chờ đủ thời gian để GPS lock vệ tinh
- Kiểm tra baudrate (thường là 9600)

### Dữ liệu không chính xác:
- Kiểm tra số lượng vệ tinh (>=4 để có fix tốt)
- Kiểm tra HDOP (càng thấp càng tốt)
- Tránh nhiễu điện từ