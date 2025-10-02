# DHT20 Sensor Configuration

## Wiring Instructions

### DHT20 to ESP32 Connection:
- **VCC** → **3.3V** (hoặc 5V)
- **GND** → **GND**
- **SDA** → **GPIO 21** (I2C Data)
- **SCL** → **GPIO 22** (I2C Clock)

## DHT20 Sensor Library

Dự án này sử dụng thư viện DHT20 của Rob Tillaart để đọc dữ liệu từ cảm biến DHT20.

### Thư viện đã được cấu hình trong platformio.ini:
```ini
lib_deps = 
    robtillaart/DHT20@^0.3.1
```

## Usage Example

```cpp
#include "dht20_sensor.h"

DHT20Sensor dht20;

void setup() {
    Serial.begin(115200);
    
    if (dht20.begin()) {
        Serial.println("DHT20 initialized successfully!");
    }
}

void loop() {
    if (dht20.readSensor()) {
        float temp = dht20.readTemperature();
        float humidity = dht20.readHumidity();
        
        Serial.print("Temperature: ");
        Serial.print(temp);
        Serial.println(" °C");
        
        Serial.print("Humidity: ");
        Serial.print(humidity);
        Serial.println(" %");
    }
    
    delay(2000);
}
```

## Các tính năng:

1. **Khởi tạo cảm biến**: `begin()`
2. **Đọc nhiệt độ**: `readTemperature()`
3. **Đọc độ ẩm**: `readHumidity()`
4. **Đọc cả hai giá trị**: `readSensor()`
5. **Kiểm tra kết nối**: `isConnected()`
6. **In thông tin cảm biến**: `printSensorInfo()`

## Lưu ý:
- DHT20 sử dụng giao tiếp I2C
- Cần thời gian khởi động 2 giây
- Đọc dữ liệu tối đa mỗi 500ms
- Điện áp hoạt động: 3.3V - 5V