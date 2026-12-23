# Huấn luyện tăng cường (RL) cho robot nhện

Mục tiêu: robot **tự học dáng đi** trong mô phỏng, rồi chạy bộ điều khiển đã học trên ESP32 thật.
Trạng thái: **kế hoạch**, chưa bắt đầu. Làm sau khi firmware đi cổ điển (động học ngược + PID) đã chạy trên robot thật.

## Tóm tắt quy trình

| Bước | Việc | Ra cái gì | Ước lượng thời gian |
|---|---|---|---|
| 0 | Firmware đi cổ điển, đo servo thật | Robot đi được; số đo servo | 1–2 tuần |
| 1 | Dựng mô hình mô phỏng MuJoCo | `rl/nhen.xml` | 2–3 ngày |
| 2 | Viết môi trường huấn luyện | `rl/moi_truong.py` | 2–3 ngày |
| 3 | Huấn luyện PPO | File mạng nơ-ron `.zip` | vài giờ – 1 ngày mỗi lần chạy |
| 4 | Ngẫu nhiên hóa, kiểm tra độ bền | Mạng chịu được sai lệch | 2–3 ngày |
| 5 | Đưa lên ESP32 | Firmware có chế độ "đi bằng RL" | 2–3 ngày |
| 6 | Thử trên robot thật, chỉnh lại | Video, số đo | 1 tuần |

## Bước 0 — Vì sao làm firmware cổ điển trước

- Kiểm tra phần cứng thật: servo, nguồn XL4015, MPU6050. Lỗi phần cứng mà đổ cho RL thì mất rất nhiều thời gian.
- Có **dáng đi mẫu** để so sánh: RL phải đi tốt hơn dáng cổ điển mới đáng dùng.
- Dáng đi cổ điển dùng làm **điểm xuất phát** cho RL: mạng chỉ học phần chỉnh thêm, nên học nhanh hơn nhiều.
- **Đo servo SG90 thật** (đưa vào mô phỏng ở bước 1):
  - tốc độ quay: thời gian quay 60° khi không tải và khi đỡ thân robot;
  - độ trễ: từ lúc gửi lệnh tới lúc servo bắt đầu quay;
  - độ rơ: góc lắc được khi servo đang giữ;
  - góc thật ứng với xung 500–2500 µs (mỗi servo lệch một chút).

## Bước 1 — Mô hình mô phỏng (MuJoCo)

[MuJoCo](https://github.com/google-deepmind/mujoco) là phần mềm mô phỏng vật lý miễn phí, chạy nhanh trên CPU, dùng nhiều nhất cho robot 4 chân.
Mô hình viết bằng file XML (MJCF), gồm:

| Phần | Lấy từ đâu |
|---|---|
| Hình dạng, kích thước thân, đùi, cẳng chân | [Thiết kế 3D](https://github.com/devmindtan/forma-designs/tree/main/products/robot-nhen) (vị trí trục khớp, chiều dài đốt) |
| Khối lượng từng phần | Cân chi tiết in thật (PETG) + servo 9 g + pin, mạch |
| 12 khớp, giới hạn góc | Giới hạn trong thiết kế (không va chạm) |
| Lực và tốc độ servo | Số đo SG90 ở bước 0 |
| Ma sát chân | Đệm chân PETG + cao su (thử trên sàn thật) |
| Cảm biến | Góc nghiêng, vận tốc góc (giống MPU6050); góc 12 khớp |

Kiểm tra mô hình: cho robot mô phỏng chạy **đúng dáng đi cổ điển** của firmware, so với video robot thật
(tốc độ đi, độ nghiêng thân). Lệch nhiều thì sửa mô hình trước khi huấn luyện.

Tham khảo mô hình robot 4 chân có sẵn: [MuJoCo Menagerie](https://github.com/google-deepmind/mujoco_menagerie),
môi trường mẫu [Gymnasium Ant](https://gymnasium.farama.org/environments/mujoco/ant/) (robot 4 chân 8 khớp).

## Bước 2 — Môi trường huấn luyện

Mỗi bước điều khiển 20 ms (50 lần/giây, ESP32 chạy kịp).

**Robot quan sát được** (đầu vào mạng, toàn bộ là thứ ESP32 thật đo được):

| Đầu vào | Số giá trị | Nguồn trên robot thật |
|---|---|---|
| Góc nghiêng trước-sau, trái-phải | 2 | MPU6050 |
| Vận tốc góc | 3 | MPU6050 |
| Góc 12 servo (lệnh vừa gửi) | 12 | Firmware tự nhớ (SG90 không báo góc) |
| Lệnh 2 bước trước | 12 | Firmware tự nhớ |
| Lệnh người dùng: tiến/lùi, sang ngang, xoay | 3 | Điện thoại / tay cầm |
| Pha dáng đi (sin, cos) | 2 | Đồng hồ trong firmware |

**Robot điều khiển:** góc đích của 12 servo, dạng *dáng cổ điển + phần chỉnh* (giới hạn ±15°).

**Điểm thưởng** mỗi bước:

| Thành phần | Dấu | Ý nghĩa |
|---|---|---|
| Đi đúng tốc độ, đúng hướng lệnh | + | Mục tiêu chính |
| Thân thẳng (ít nghiêng) | + | Giữ thăng bằng |
| Ngã (thân chạm đất / nghiêng quá 45°) | − lớn, kết thúc lượt | |
| Lệnh servo thay đổi đột ngột | − | Servo SG90 rung, nóng, tốn điện |
| Tổng góc quay servo | − | Tiết kiệm pin (XL4015 yếu khi pin dưới 7 V) |
| Chân trượt trên sàn | − | Đi chắc chân |

## Bước 3 — Huấn luyện PPO

- Thuật toán **PPO** từ thư viện [Stable-Baselines3](https://github.com/DLR-RM/stable-baselines3).
- Mạng nhỏ: 2 lớp ẩn × 64 nơ-ron (đủ nhỏ để chạy trên ESP32).
- Khoảng 5–20 triệu bước mô phỏng.
- Chạy trên máy này: **7 môi trường song song** (máy 8 nhân, chừa 1), qua `limited`, một việc nặng mỗi lần.
  Ước lượng vài giờ đến một ngày. Muốn nhanh hơn: máy Windows có GPU.
- Lưu lại mỗi lần chạy: file mạng, cấu hình điểm thưởng, biểu đồ điểm, video robot mô phỏng đi.

Học theo cấp độ (dễ trước khó sau): sàn phẳng, đi thẳng → thêm xoay, đi ngang → sàn gồ ghề, dốc nhẹ.

## Bước 4 — Ngẫu nhiên hóa (để chạy được trên robot thật)

Robot thật không bao giờ giống hệt mô phỏng. Mỗi lượt huấn luyện, thay đổi ngẫu nhiên:

| Thông số | Khoảng thay đổi |
|---|---|
| Khối lượng thân | ±20 % |
| Ma sát sàn | 0.4 – 1.0 |
| Độ trễ servo | 10 – 40 ms |
| Lực servo | ±25 % |
| Lệch góc 0 của từng servo | ±3° |
| Nhiễu MPU6050 | như số đo thật lúc robot đứng yên |
| Điện áp nguồn servo (pin yếu) | 4.6 – 5.0 V → servo chậm, yếu hơn |
| Đẩy ngẫu nhiên vào thân | vài lần mỗi lượt |

Đây là cách làm trong các nghiên cứu đưa dáng đi học từ mô phỏng sang robot thật:
[Sim-to-Real: Learning Agile Locomotion For Quadruped Robots (Tan et al., 2018)](https://arxiv.org/abs/1804.10332),
[Learning to Walk in Minutes Using Massively Parallel Deep RL (Rudin et al., 2021)](https://arxiv.org/abs/2109.11978).

## Bước 5 — Đưa lên ESP32

- Xuất trọng số mạng (khoảng 6 000 số) ra file C `policy.h`; viết hàm tính mạng bằng tay (vài chục dòng, không cần thư viện).
  Cách khác: [ESP-TFLite-Micro](https://github.com/espressif/esp-tflite-micro).
- Mỗi 20 ms: đọc MPU6050 → tính mạng → gửi 12 góc tới PCA9685.
- Kiểm tra trên máy tính trước: cùng đầu vào, kết quả của bản C phải khớp bản Python.
- Firmware giữ cả 2 chế độ: **đi cổ điển** (mặc định, an toàn) và **đi bằng RL** (chọn từ điện thoại).

## Bước 6 — Thử trên robot thật

1. Treo robot lên (chân không chạm đất), bật chế độ RL: xem chân có cử động hợp lý không.
2. Đặt xuống sàn phẳng, lệnh đi chậm. Tay để sẵn gần công tắc.
3. Quay video, so với mô phỏng và với dáng cổ điển: tốc độ, độ lắc, servo có nóng không.
4. Lệch nhiều → sửa mô hình hoặc khoảng ngẫu nhiên hóa, huấn luyện lại.

## An toàn

- Firmware luôn giới hạn góc servo trong khoảng không va chạm, dù mạng ra lệnh gì.
- Nghiêng quá 45° hoặc pin dưới 7.0 V: dừng RL, hạ thân, ngắt servo.
- Không để servo giữ lực lâu khi robot kẹt (SG90 nóng, cháy).

## Thư mục dự kiến

```
robot-nhen-firmware/
└── rl/
    ├── nhen.xml          mô hình MuJoCo
    ├── moi_truong.py     môi trường (quan sát, điều khiển, điểm thưởng, ngẫu nhiên hóa)
    ├── huan_luyen.py     chạy PPO
    ├── xem.py            xem robot mô phỏng đi, quay video
    ├── xuat_c.py         xuất mạng ra firmware/…/policy.h
    └── ket_qua/          mỗi lần chạy một thư mục (không đưa lên git, trừ bản tốt nhất)
```
