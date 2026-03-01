RFID Access Control System
Arduino - MFRC522 - LCD I2C - Servo - Multi User - Room Capacity Management
Giới thiệu

Dự án này triển khai hệ thống kiểm soát ra/vào (Access Control) sử dụng thẻ RFID.
Hệ thống có khả năng:

Nhận diện người dùng bằng UID RFID

Quản lý trạng thái vào / ra

Kiểm soát số lượng người trong phòng

Từ chối truy cập khi phòng đầy

Điều khiển servo mở cửa

Hiển thị trạng thái trên LCD 16x2 I2C

Báo hiệu bằng LED

Có khả năng mở rộng lên 1000 user

Hỗ trợ thêm / xoá user bằng code hoặc thiết bị ngoại vi

Code được module hóa + event + switch case

# Kiến trúc hệ thống
+-------------------+
|     RFID Card     |
+---------+---------+
          |
          v
+-------------------+
|   RFID Module     |
+-------------------+
          |
          v
+------------------------------+
|  Access Manager (Library)    |
| - Lưu database user          |
| - Kiểm tra UID               |
| - Thêm / xoá user            |
| - Quản lý trạng thái IN/OUT  |
| - Quản lý ROOM CAPACITY      |
+--------------+---------------+
               |
               v
+------------------------------+
|        Event System          |
|  EVENT_USER_IN               |
|  EVENT_USER_OUT              |
|  EVENT_ROOM_FULL             |
|  EVENT_WRONG                 |
+--------------+---------------+
               |
               v
+----------------------------+
|  Output Controller         |
| - Servo mở cửa             |
| - LCD hiển thị             |
| - LED Báo trạng thái       |
+----------------------------+

# Phần cứng sử dụng

Arduino UNO / Mega / ESP32 (tuỳ chọn)

Module RFID RC522

LCD 16x2 I2C (địa chỉ 0x27 hoặc 0x3F)

Servo SG90 / MG996

LED Đỏ - LED Xanh

Nút nhấn (cho chức năng thêm / xóa user - tuỳ chọn)

# Kết nối chân cơ bản
Thiết bị	Chân
RC522 SDA	D10
RC522 RST	D9
RC522 SCK	D13
RC522 MOSI	D11
RC522 MISO	D12
LCD SDA	A4
LCD SCL	A5
Servo	D3
LED Đỏ	D6
LED Xanh	D7

# Cơ chế hoạt động
Khi user quét thẻ:

1. Hệ thống kiểm tra UID có tồn tại trong database
2. Nếu không -> EVENT_WRONG
3. Nếu đúng:

Nếu user chưa ở trong phòng -> xử lý IN

Nếu user đang trong phòng -> xử lý OUT

Nếu phòng đầy -> từ chối

# Quản lý sức chứa phòng

MAX_PEOPLE = 2 (có thể thay đổi)

Khi = 0 → LED xanh

Khi ≥ 1 → LED đỏ

Khi đầy → không cho user mới vào

# Mở rộng 1000 User

Hệ thống hỗ trợ:

Lưu tối đa user tuỳ theo RAM

Có thể dùng:

struct User {
  byte uid[4];
  bool valid;
};
User users[1000];


Có cơ chế thêm / xoá trực tiếp trong code

Có thể mở rộng sang EEPROM / SD Card nếu cần lưu lâu dài

# Yêu cầu thư viện Arduino

MFRC522

Wire

LiquidCrystal_I2C

Servo

# Hỗ trợ

If you need support, please contact me: 0866185676 Victor - Hoàng
Telegram or Zalo: 0866185676 (Victor -Nguyễn Việt Hoàng)
LinkedIn

#Notice: This project was created for educational purposes and knowledge sharing. Please contact me for permission before any use.