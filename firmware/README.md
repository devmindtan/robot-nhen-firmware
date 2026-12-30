# Firmware robot nhện

Bước 1: điều khiển 12 servo qua PCA9685, trang web thử từng khớp theo thời gian thực. Bo **ESP32 D1 mini (WROOM-32)**,
nối dây theo [docs/mach.md](../docs/mach.md) (I2C IO21/IO22, OE IO17, đo pin IO36).

## Cài và nạp

- `arduino-cli` + core `esp32:esp32`, thư viện **WebSockets** (Links2004): `arduino-cli lib install WebSockets`.
- Tạo `robot_nhen/wifi_secrets.h` (không đưa lên git):
  ```c
  #define HOME_WIFI_SSID "tên Wi-Fi"
  #define HOME_WIFI_PASS "mật khẩu"
  ```
- Lần đầu qua USB-C: `make upload PORT=/dev/ttyUSB0`. Từ lần sau qua Wi-Fi: `make webota` (hoặc `make webota IP=<địa chỉ>`).
- Mở **http://robot-nhen.local** (hoặc IP in ra ở `make monitor`).

## Nhật ký và kiểm tra mạch (chưa cần cắm servo)

- `make monitor`: lúc khởi động in 6 bước có thanh tiến trình (cấu hình, quét I2C, PCA9685, MPU6050, đo pin, Wi-Fi),
  mỗi dòng có thời gian và dấu ✔ ổn / ⚠ cảnh báo / ✘ lỗi, cuối cùng là dòng tóm tắt.
- Trang web mở sẵn tab **Kiểm tra mạch**: danh sách ✔/✘ từng phần, thanh pin, điện áp IO36, sóng Wi-Fi, RAM,
  số đo MPU6050 trực tiếp, nút thử chân OE (đo bằng đồng hồ), nút quét lại I2C và khởi động lại, cùng nhật ký
  y như Serial (tự cuộn, tải về được).

## Dùng trang web (tab Servo)

- Lúc bật máy servo **chưa có xung** (OE tắt), không giật. Bấm **Bật servo**: các khớp về tư thế đứng đã lưu (mặc định 90°).
  Kéo một khớp bất kỳ cũng tự bật.
- 4 chân xếp đúng vị trí nhìn từ trên xuống (chân 1 trước trái, 2 trước phải, 3 sau phải, 4 sau trái — **chưa chốt với thiết kế**).
  Mỗi chân 3 khớp: hông (xoay), đùi (nâng), gối (gập). Kênh: **0–3 = hông** chân 1–4; từ kênh 4 theo cặp **đùi, gối**: 4–5 chân 1, 6–7 chân 2, 8–9 chân 3, 10–11 chân 4.
- Kéo thanh trượt hoặc bấm −5 / −1 / +1 / +5. Phím: bấm chọn khớp rồi ← → (Shift = 5°), ↑ ↓ đổi khớp, 1–4 chọn chân,
  Space = tư thế đứng, Esc = thả lỏng hết.
- **Chỉnh trim / giới hạn** (ô tích giữa trang): trim bù lệch lắp ráp, "min/max = đây" đặt giới hạn bằng góc đang đứng,
  "đảo chiều" cho servo lắp ngược bên trái/phải. **Lưu tư thế đứng** ghi góc hiện tại của 12 khớp. Tất cả lưu trong bo.
- Thanh trên cùng: đèn kết nối, trạng thái PCA9685, điện áp pin (đỏ khi dưới 6.6 V).

## Kỹ thuật

- Góc logic → góc servo: `90 + chiều × (góc − 90) + trim`, xung 500–2400 µs, 50 Hz.
- Lệnh qua WebSocket cổng 81, trang gộp lệnh theo khung hình (~60 lần/giây), không chờ trả lời; Wi-Fi tắt chế độ ngủ.
- "Tư thế đứng" và "Tất cả 90°" chạy mượt 2° mỗi 15 ms, không giật cả 12 servo cùng lúc.
