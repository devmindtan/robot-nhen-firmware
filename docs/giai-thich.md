# Giải thích mạch robot nhện

Tài liệu này giải thích **từng khối trong mạch làm gì và vì sao cần nó**.
Bảng nối dây chi tiết từng chân nằm ở [mach.md](mach.md). Thiết kế 3D: [forma-designs/products/robot-nhen](https://github.com/devmindtan/forma-designs/tree/main/products/robot-nhen).

![Sơ đồ khối](so-do-khoi.svg)

## 1. Robot gồm 4 phần chính

| Phần | Giống như | Việc nó làm |
|---|---|---|
| **ESP32 D1 mini** | Bộ não | Tính toán bước đi, nhận lệnh từ điện thoại qua Wi-Fi |
| **PCA9685** | Người truyền lệnh | Nhận lệnh từ ESP32, điều khiển cùng lúc 12 servo |
| **12 servo SG90** | Cơ bắp | Mỗi chân 3 servo: xoay hông, nâng đùi, gập gối |
| **MPU6050** | Tai trong (giữ thăng bằng) | Báo robot đang nghiêng bên nào để ESP32 chỉnh chân lại cho khỏi ngã |

## 2. Vì sao cần PCA9685, không cắm servo thẳng vào ESP32?

- Mỗi servo cần một **tín hiệu xung riêng**, phát liên tục suốt lúc chạy. ESP32 vẫn tạo được 12 xung,
  nhưng sẽ tốn 12 chân và luôn bận việc đó.
- PCA9685 tự tạo được 16 xung. ESP32 chỉ cần nói "servo số 5 quay 40°" qua **2 dây** (SDA và SCL),
  rồi rảnh tay tính bước đi và giữ thăng bằng.
- Chân **OE** là "công tắc tắt hết servo". Lúc mới bật máy, ESP32 tắt hết servo trước, đặt sẵn tư thế nghỉ
  rồi mới cho chạy. Nhờ vậy robot không bị giật chân lung tung khi vừa bật.

## 3. Dây tín hiệu: chỉ có 4 sợi

| Dây | Nối giữa | Để làm gì |
|---|---|---|
| **SDA** | ESP32, PCA9685, MPU6050 | Đường dữ liệu chung (I2C) |
| **SCL** | ESP32, PCA9685, MPU6050 | Đường nhịp chung, đi cặp với SDA |
| **OE** | ESP32 → PCA9685 | Bật/tắt toàn bộ xung servo |
| **INT** | MPU6050 → ESP32 | Báo "có số liệu nghiêng mới", để ESP32 khỏi phải hỏi liên tục |

**SDA và SCL dùng chung cho nhiều linh kiện thế nào?** Mỗi linh kiện có một "số nhà" (địa chỉ I2C) riêng:
PCA9685 là **0x40**, MPU6050 là **0x68**. ESP32 gọi đúng số nhà thì chỉ linh kiện đó trả lời.

## 4. Phần nguồn: vì sao phức tạp hơn xe tăng?

Đi theo đường điện từ pin ra:

1. **Pin 2S 18650 (7.4 V):** hai cục pin nối tiếp. Đầy là 8.4 V, cạn là khoảng 6.0 V.
2. **Mạch BMS:** bảo vệ pin không bị sạc quá đầy, xả quá cạn hay chập mạch.
   Phải chịu được **ít nhất 8 A**, vì 12 servo cùng kéo điện rất mạnh.
3. **Mạch sạc USB-C:** cắm sạc điện thoại 5 V, mạch nâng lên 8.4 V để sạc 2 cục pin. Nó nối vào BMS chứ không nối
   thẳng vào pin, vì bản thân mạch sạc không có bảo vệ. Nằm trước công tắc, nên tắt robot vẫn sạc được (và nên tắt khi sạc).
4. **Công tắc:** bật/tắt cả robot.
5. Sau công tắc, điện **chia làm 2 nhánh riêng**:
   - **XL4015 5A** (mạch giảm áp, chỉnh ra 5.0 V): chỉ nuôi 12 servo.
   - **MP1584EN** (mạch hạ áp nhỏ, chỉnh ra 5.1 V): chỉ nuôi ESP32. ESP32 lại cấp 3.3 V cho PCA9685 và MPU6050.

### Vì sao phải tách 2 nhánh?

Khi nhiều servo cùng nhấc chân, chúng hút điện mạnh làm điện áp tụt xuống trong chốc lát.
Nếu ESP32 dùng chung nguồn với servo, lúc tụt áp đó ESP32 sẽ **khởi động lại** và robot đổ sụp.
Xe tăng từng gặp lỗi do sụt nguồn kiểu này (camera mất hình). Tách 2 nhánh thì servo sụt áp cũng không ảnh hưởng ESP32.

### Vì sao servo dùng 5 V?

Servo SG90 chạy được trong khoảng 4.8–6 V. Chỉnh XL4015 ra 5.0 V: vừa đủ khoẻ, và pin xuống thấp hơn mạch vẫn giữ được 5 V.

### Vì sao servo dùng XL4015 5 A, không dùng MP1584?

Mỗi servo lúc chạy kéo vài trăm mA, lúc bị kẹt còn kéo nhiều hơn. Khi đi, nhiều servo cùng chịu sức nặng thân
robot, nên tổng dòng lúc cao điểm có thể vượt 3 A. MP1584EN chỉ chịu khoảng 3 A nên sẽ quá tải. XL4015 chịu 5 A, rẻ và dễ mua.
Điểm yếu: XL4015 cần điện vào cao hơn điện ra khoảng 1.5–2 V, nên khi pin xuống dưới khoảng 7 V servo sẽ yếu đi.
Vì vậy robot coi 7.0 V là pin yếu và tự ngồi xuống để sạc.
(Đây là ước lượng; khi chạy thử sẽ đo dòng thật và ghi lại.)

## 5. Mấy linh kiện nhỏ

| Linh kiện | Nằm ở đâu | Để làm gì |
|---|---|---|
| **Tụ 1000 µF** | Hàn trên PCA9685 | Như một bình chứa điện nhỏ: servo hút mạnh thì tụ bù vào ngay, đỡ sụt áp |
| **Diode Schottky SS34** | Giữa MP1584EN và chân VCC của ESP32 | Van một chiều. Khi cắm USB để nạp code mà robot đang bật, điện USB không chạy ngược vào MP1584EN |
| **Điện trở 100 kΩ + 33 kΩ** | Từ pin xuống chân IO36 | Hạ điện áp pin (tới 8.4 V) xuống khoảng 2 V để ESP32 đo được. Nhờ vậy robot biết **pin còn bao nhiêu** |
| **Tụ 100 nF** | Cạnh chân IO36 | Giữ số đo pin ổn định, không nhảy lung tung |

**Vì sao đo pin bằng IO36?** Chân này thuộc nhóm ADC1, vẫn đo được khi đang bật Wi-Fi.
Xe tăng ESP32-CAM không đo được pin, vì các chân còn trống của nó thuộc nhóm ADC2, mà ADC2 bị Wi-Fi chiếm.

## 6. Vì sao chọn các chân này trên ESP32

- **Gần hết dây nằm liền nhau ở cột phải trong** (hàng 3–8), nên dây ngắn và dễ hàn.
- **IO21 / IO22** là cặp chân I2C mặc định của ESP32.
- **Tránh các chân dễ gây lỗi:**
  - IO0, IO2, IO5, IO12, IO15: quyết định chế độ khởi động; nối sai thì bo không chạy hoặc không nạp được code;
  - IO6–IO11: nối với bộ nhớ flash bên trong, dùng vào là treo máy;
  - TXD / RXD: dùng để nạp code qua USB.
- **Còn trống cho sau này:** IO25, IO26, IO27, IO32, IO4, IO18, IO19, IO23, IO13, IO33.
  Có thể dùng cho còi, đèn mắt, cảm biến khoảng cách…

## 7. Khi có firmware, robot sẽ làm được gì

- Bật máy: đứng dậy từ tư thế nghỉ một cách từ từ (1–2 giây). Tắt máy: hạ thân xuống trước rồi mới ngắt servo.
- Đi tới, đi lui, xoay trái phải theo lệnh từ điện thoại hoặc tay cầm, qua Wi-Fi.
- Tự giữ thăng bằng: bị nghiêng thì tự chỉnh chân.
- Báo mức pin lên điện thoại; pin yếu thì tự ngồi xuống.
- Nạp code qua Wi-Fi giống xe tăng, không cần cắm dây.

## 8. Thứ tự lắp an toàn

1. Chưa nối gì vào XL4015 và MP1584EN. Bật công tắc, vặn biến trở và đo bằng đồng hồ: XL4015 ra **5.0 V**,
   MP1584EN ra **5.1 V**. Vặn sai mà cắm luôn là có thể cháy ESP32.
2. Nối ESP32 với PCA9685 và MPU6050. **Chưa cắm servo.** Nạp chương trình quét I2C: phải thấy **0x40** và **0x68**.
   Có thêm 0x70 cũng đúng (địa chỉ gọi chung của PCA9685).
3. Đo chân IO36: phải bằng khoảng **điện áp pin × 0.25**.
4. Cắm từng servo một, cho chạy về giữa (90°), rồi mới lắp vào chân robot.
   Lắp servo khi chưa về giữa thì chân robot sẽ bị lệch góc.

## Từ ngữ

| Từ | Nghĩa |
|---|---|
| **I2C** | Cách nhiều linh kiện nói chuyện với nhau qua 2 dây SDA và SCL |
| **Xung (PWM)** | Tín hiệu bật/tắt rất nhanh; độ dài mỗi lần bật cho servo biết phải quay tới góc nào |
| **Hạ áp (buck)** | Mạch đổi điện áp cao của pin (7.4 V) xuống thấp hơn (5 V) mà ít hao điện |
| **ADC** | Bộ đo điện áp bên trong ESP32 |
| **GND chung** | Mọi linh kiện phải nối chung đường âm (GND), nếu không tín hiệu giữa chúng sẽ sai |
| **Strapping** | Các chân ESP32 đọc lúc mới bật để quyết định chạy code hay chờ nạp code |
