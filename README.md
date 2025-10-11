# ESP32 AIoT Emotion Recognition Project

## Mô tả dự án / Project Description

Dự án AIoT nhận diện cảm xúc sử dụng ESP32 để nhận cảnh báo từ hệ thống AI và điều khiển thiết bị phần cứng thông qua giao thức MQTT.

This is an AIoT emotion recognition project using ESP32 to receive alerts from an AI system and control hardware devices via MQTT protocol.

## Thành viên dự án / Project Team

- **Trưởng nhóm / Team Leader:** TRƯƠNG CÔNG THÀNH (MSSV: 2212462)
- Dự án nhóm 4 người / Team of 4 members

## Tính năng / Features

- ✅ Kết nối WiFi
- ✅ Giao tiếp MQTT với broker
- ✅ Nhận lệnh điều khiển từ hệ thống AI
- ✅ Điều khiển LED báo hiệu
- ✅ Gửi trạng thái thiết bị
- ✅ Tích hợp với dashboard giám sát

## Công nghệ sử dụng / Technologies

- **Hardware:** ESP32
- **Platform:** Arduino IDE
- **Protocol:** MQTT
- **Libraries:** 
  - WiFi.h
  - PubSubClient.h
  - ArduinoJson.h

## Cấu trúc dự án / Project Structure

```
Esp32/
├── esp32.ino          # Mã nguồn ESP32 / ESP32 source code
├── index.html         # CV/Resume của trưởng nhóm / Team leader's CV
└── README.md          # Tài liệu dự án / Project documentation
```

## Cài đặt / Installation

### Yêu cầu phần cứng / Hardware Requirements
- ESP32 DevKit
- LED tích hợp (hoặc LED ngoài kết nối GPIO 2)

### Yêu cầu phần mềm / Software Requirements
- Arduino IDE
- Thư viện: WiFi, PubSubClient, ArduinoJson

### Các bước cài đặt / Setup Steps

1. Clone repository:
```bash
git clone https://github.com/ThanhTruong2004/Esp32.git
cd Esp32
```

2. Mở file `esp32.ino` trong Arduino IDE

3. Cập nhật thông tin WiFi và MQTT broker:
```cpp
const char *ssid = "YOUR_WIFI_SSID";
const char *password = "YOUR_WIFI_PASSWORD";
const char *mqtt_broker = "YOUR_MQTT_BROKER_IP";
```

4. Cài đặt các thư viện cần thiết trong Arduino IDE:
   - PubSubClient by Nick O'Leary
   - ArduinoJson by Benoit Blanchon

5. Upload code lên ESP32

## Sử dụng / Usage

### MQTT Topics

- **Status Topic:** `esp32/emotion/thanhtruong` - Nhận trạng thái từ ESP32
- **Command Topic:** `esp32/command/thanhtruong` - Gửi lệnh điều khiển

### Lệnh điều khiển / Commands

Gửi JSON đến command topic:

```json
// Bật LED
{"command": "led_on"}

// Tắt LED  
{"command": "led_off"}

// Làm mới trạng thái
{"command": "refresh"}
```

### Trạng thái thiết bị / Device Status

ESP32 gửi trạng thái mỗi 30 giây:

```json
{
  "device": "ESP32",
  "status": "online",
  "led": "on",
  "uptime": 12345,
  "ip": "192.168.1.100",
  "rssi": -45
}
```

## CV/Resume

File `index.html` chứa CV/Resume của trưởng nhóm dự án. Mở file này trong trình duyệt để xem:

```bash
# Trên Windows
start index.html

# Trên Linux/Mac
open index.html
```

Hoặc xem trực tuyến tại: [GitHub Pages URL]

## Demo & Video

- 🎥 Video demo: [Link sẽ được cập nhật]
- 📸 Screenshots: [Link sẽ được cập nhật]
- 📊 Dashboard: [Link sẽ được cập nhật]

## Kết quả đạt được / Achievements

✅ Prototype hoạt động nhận diện cảm xúc trên khuôn mặt  
✅ Gửi cảnh báo tới ESP32 thành công  
✅ Tài liệu hướng dẫn đầy đủ  
✅ Video demo hoàn chỉnh  

## Học hỏi & Cải tiến / Learning & Improvements

### Bài học kinh nghiệm / Lessons Learned
- Kiên trì khắc phục lỗi kết nối MQTT
- Tối ưu hóa việc gửi dữ liệu để tránh spam
- Xử lý sự cố mất kết nối WiFi

### Kế hoạch phát triển / Future Development
- [ ] Thêm nhiều cảm biến
- [ ] Tích hợp buzzer vật lý
- [ ] Nâng cấp dashboard theo thời gian thực
- [ ] Thêm chức năng lưu trữ dữ liệu

## Liên hệ / Contact

**TRƯƠNG CÔNG THÀNH**  
- 📧 Email: your.email@example.com
- 💼 LinkedIn: [your-profile]
- 💻 GitHub: [@ThanhTruong2004](https://github.com/ThanhTruong2004)

## License

MIT License - Xem file LICENSE để biết thêm chi tiết

---

⭐ Nếu dự án này hữu ích, hãy cho một star! / If you find this project useful, please give it a star!
