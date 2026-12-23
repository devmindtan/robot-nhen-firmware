# Kế hoạch thực hiện robot nhện

Làm theo thứ tự, xong giai đoạn trước mới sang giai đoạn sau. Mỗi giai đoạn có điều kiện "xong khi" để biết lúc nào chuyển tiếp.

| # | Giai đoạn | Việc chính | Xong khi | Trạng thái |
|---|---|---|---|---|
| 1 | Mạch | Chốt linh kiện, sơ đồ nguồn, bảng nối dây | Sơ đồ và bảng chân đã đối chiếu tài liệu gốc | ✓ Xong (22/12/2026) |
| 2 | Mua linh kiện | Mua theo [bảng linh kiện](linh-kien.md) | Đủ hàng, đo kích thước thật các mạch (XL4015, BMS, PCA9685) | ○ Chưa |
| 3 | Xác nhận đồ thật | Đối chiếu mục "Còn phải xác nhận" trong [mach.md](mach.md), gửi số đo cho phần thiết kế 3D | Không còn mục nào chờ | ○ Chưa |
| 4 | In và lắp khung | In PETG theo [thiết kế 3D](https://github.com/devmindtan/forma-designs/tree/main/products/robot-nhen), lắp servo, đi dây nguồn | Khung đứng được, nguồn đo đúng 5.0 V / 5.1 V | ○ Chưa |
| 5 | Firmware cơ bản | Đọc pin, MPU6050, điều khiển 12 servo, OTA, chỉnh gốc servo | Mọi servo về đúng góc 90°, đọc được góc nghiêng | ○ Chưa |
| 6 | Dáng đi cổ điển | Động học ngược (IK) từng chân, dáng đi bò/trot, PID cân bằng | Đi thẳng, xoay, đứng vững khi nghiêng nhẹ | ○ Chưa |
| 7 | Huấn luyện tăng cường | Mô phỏng MuJoCo, PPO, đưa mạng lên ESP32 — chi tiết bên dưới | Dáng đi học được tốt hơn dáng cổ điển trên robot thật | ○ Chưa |

## Giai đoạn 5 — Firmware cơ bản

- Khung chương trình: Wi-Fi + OTA, đọc pin qua IO36 (cảnh báo dưới 7.0 V), I²C cho PCA9685 (0x40) và MPU6050 (0x68).
- Lệnh chỉnh gốc từng servo, lưu vào bộ nhớ flash.
- Giới hạn góc mỗi khớp theo khung thật để không bẻ gãy chân.

## Giai đoạn 6 — Dáng đi cổ điển

- Đo chiều dài các đoạn chân trên bản in thật, viết IK 3 khớp.
- Dáng đi bò (3 chân chạm đất) trước, rồi trot (2 chân chéo).
- PID theo góc nghiêng MPU6050 để giữ thân ngang.
- Đây cũng là mốc so sánh cho giai đoạn 7 và là chế độ dự phòng an toàn.

## Giai đoạn 7 — Huấn luyện tăng cường

Quy trình đầy đủ ở mục "Huấn luyện tăng cường (RL)" ngay bên dưới (file [huan-luyen.md](huan-luyen.md)).
