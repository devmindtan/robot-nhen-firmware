# Mạch robot nhện

![Sơ đồ mạch](so-do-mach.svg)

Giải thích từng khối: [giai-thich.md](giai-thich.md). Thiết kế 3D: [forma-designs/products/robot-nhen](https://github.com/devmindtan/forma-designs/tree/main/products/robot-nhen). Sơ đồ sinh bằng `python3 tools/ve_so_do.py`. Chân vẽ đúng thứ tự trên linh kiện thật (xem mục [Đã kiểm tra](#đã-kiểm-tra)).

## Linh kiện

Danh sách mua đầy đủ (cả dây, vít, nhựa): [linh-kien.md](linh-kien.md).

| Linh kiện | SL | Yêu cầu | Ghi chú |
|---|---|---|---|
| ESP32 D1 mini (ESP32-WROOM-32, USB-C) | 1 | Có Wi-Fi để nạp OTA | Ảnh bo thật: [mặt trước](anh/esp32-d1-mini-mat-truoc.png), [mặt sau](anh/esp32-d1-mini-mat-sau.png) |
| PCA9685 16 kênh (bo kiểu Adafruit) | 1 | Có cầu đấu V+/GND và lỗ hàn tụ | I2C 0x40 |
| MPU6050 GY-521 | 1 | | I2C 0x68 khi AD0 nối GND |
| Servo SG90 | 12 | | 3 servo mỗi chân |
| Pin 18650 | 2 | **Loại xả cao ≥ 10 A**, cùng hãng, cùng lô | Pin thường xả yếu, servo kéo là sụt áp |
| Mạch bảo vệ pin **BMS 2S 8A có cân bằng** (tìm: "mạch bảo vệ pin 2S 8A cân bằng") | 1 | **≥ 8 A liên tục**, có 3 chân B−, BM, B+ phía pin và P+, P− phía tải | Nhiều mạch BMS 2S bán sẵn chỉ chịu 3 A: đi một lúc là ngắt. Mạch sạc không cân bằng 2 cell, nên chọn BMS có cân bằng |
| **Mạch sạc pin 2S Type-C 8.4V** (trang bán ghi mã VNBD 2S-2A) ([icdayroi](https://icdayroi.com/mach-sac-pin-18650-3-6v-sang-2s-2a-8-4v-type-c)) | 1 | Vào 5 V USB-C, ra 8.4 V 1.1 A | 37 × 18 mm. **Không có bảo vệ pin**: phải sạc qua BMS. Đèn CR: đang sạc, OK: đầy |
| **Công tắc bập bênh KCD1-110 6A** (lỗ 13 × 8.7 mm) | 1 | ≥ 5 A | Không dùng nút nhấn tự khóa 12 × 12: loại đó thường chịu dưới 1 A, không đủ cho 12 servo |
| **Mạch giảm áp XL4015 5A** (có biến trở, cầu đấu IN+ IN− OUT+ OUT−) — nguồn cho servo | 1 | Chỉnh ra **5.0 V**, ≥ 5 A | Rẻ, dễ mua. **Lưu ý:** datasheet ghi điện vào 8–36 V ([datasheet](https://www.promelec.ru/fs/sources/9c/cc/66/b8/30f0a9c338b6e8bc0a2ae490.pdf)), pin 2S chỉ 6–8.4 V: xem mục "XL4015 với pin 2S" bên dưới |
| **Mạch hạ áp MP1584EN** (mạch nhỏ 22 × 17 mm, có biến trở) — nguồn cho ESP32 | 1 | Vào 4.5–28 V, chỉnh ra **5.1 V**, ≤ 3 A | ESP32 chỉ cần khoảng 0.5 A |
| **Diode Schottky SS34** (3 A 40 V, dán SMD) hoặc **1N5822** (3 A 40 V, chân cắm) | 1 | | Chặn điện USB chạy ngược vào MP1584 khi cắm USB nạp code |
| **Tụ hoá 1000 µF** | 1 | | Có sẵn trên PCA9685 (1000 µF 10 V, hàn sẵn ở góc trên trái bo) |
| **Điện trở 100 kΩ + 33 kΩ** (1/4 W) và **tụ gốm 100 nF (104)** | 1 bộ | | Cầu phân áp đo pin |
| Dây | | Dây nguồn servo ≥ 20 AWG | Dây tín hiệu thường |

## Nguồn

```
USB-C 5 V → mạch sạc 2S → 8.4 V ─┐
Pin 2S (6.0–8.4 V) → BMS 2S (P+/P−) ←┘→ công tắc KCD1-110 ─┬→ XL4015 5.0 V → cầu đấu V+ PCA9685 (+ tụ 1000 µF) → 12 servo
                                                          ├→ MP1584EN 5.1 V → diode SS34 → chân VCC (5V) ESP32 → 3.3V → PCA9685 VCC, MPU6050
                                                          └→ điện trở 100k/33k → IO36 (đo pin)
```

### Đi dây nguồn từng sợi

![Đi dây nguồn](so-do-nguon.svg)

Vị trí linh kiện theo [thiết kế 3D](https://github.com/devmindtan/forma-designs/tree/main/products/robot-nhen):
tầng dưới (trong thân) có mạch sạc phía sau và công tắc trên thành thân; tầng 1 (sàn mạch) có ESP32 và PCA9685;
tầng 2 (sàn pin) có hộp pin, XL4015 phía y− (kê 2 thanh cao 3 mm), BMS và MP1584 dán trên nắp hộp pin. Dây đi giữa các tầng luồn qua
lỗ chữ nhật phía sau của sàn mạch và sàn pin.

| Dây | Từ | Đến | Cỡ dây | Ghi chú |
|---|---|---|---|---|
| 1 | Cực − của pin 1 | BMS **B−** | 20 AWG | |
| 2 | Điểm giữa 2 cell (+ pin 1 nối − pin 2) | BMS **BM** | 24–26 AWG | Dây cân bằng: thiếu dây này BMS không biết từng cell đầy chưa. **Hộp pin chỉ có sẵn 2 dây (− và +)**: tự hàn dây này vào lá đồng / lò xo nối 2 pin ở đầu hộp (chỗ + pin 1 gặp − pin 2), luồn ra ngoài. Hàn khi **chưa lắp pin** |
| 3 | Cực + của pin 2 | BMS **B+** | 20 AWG | |
| 4 | Mạch sạc **B+** | BMS **P+** | 22–24 AWG | Từ thân lên tầng 2 |
| 5 | Mạch sạc **B−** | BMS **P−** (hoặc **C−** nếu BMS có chân này) | 22–24 AWG | |
| 6 | BMS **P+** | Công tắc, chân 1 | 20 AWG | Từ tầng 2 xuống thân |
| 7 | Công tắc, chân 2 | Điểm chia (hàn nối hoặc cầu đấu nhỏ) | 20 AWG | |
| 8 | Điểm chia | XL4015 **IN+** | 20 AWG | |
| 9 | Điểm chia | MP1584EN **IN+** | 22–24 AWG | |
| 10 | XL4015 **OUT+** | Cầu đấu **V+** PCA9685 | 20 AWG | Xuống tầng 1 |
| 11 | MP1584EN **OUT+** | Diode SS34 → chân **VCC** ESP32 | 24 AWG | Vạch trên diode quay về phía ESP32 |
| GND | BMS **P−** | XL4015 IN− và OUT−, MP1584EN IN− và OUT−, cầu đấu GND PCA9685, GND ESP32 | 20 AWG | Mọi ký hiệu ⏚ trên hình về chung một điểm P− |

**Mạch sạc:** cắm USB-C 5 V, mạch tăng lên 8.4 V và sạc tối đa 1.1 A. Ngõ ra nối vào **P+/P− của BMS**
(cùng chỗ với dây đi ra công tắc), không nối thẳng vào pin. Mạch sạc không có bảo vệ pin, nên đi qua BMS để BMS
cắt khi cell quá đầy hoặc chập. Nối trước công tắc nên tắt công tắc vẫn sạc được. Nên **tắt công tắc khi sạc**:
servo có thể kéo vài A, mạch sạc chỉ cấp 1.1 A, nên vừa chạy vừa sạc thì pin vẫn tụt. Pin 2 × 2500 mAh sạc từ cạn mất
khoảng 2.5–3 giờ. Cổng USB-C ló ra ở thành sau thân, cạnh công tắc (xem [thiết kế 3D](https://github.com/devmindtan/forma-designs/tree/main/products/robot-nhen)).

**Vì sao 2 mạch nguồn riêng (XL4015 cho servo, MP1584EN cho ESP32):** servo kéo dòng giật làm sụt áp. Nếu ESP32 dùng chung nguồn với servo,
nó dễ bị khởi động lại giữa chừng (xe tăng từng bị lỗi tương tự với camera). Mỗi bên một mạch, chỉ chung GND.

**Ước lượng dòng (chưa đo):** mỗi SG90 kéo vài trăm mA khi chạy và nhiều hơn khi kẹt. Khi đi, nhiều servo
chịu tải cùng lúc, nên dòng đỉnh tổng có thể vượt 3 A. Vì vậy mạch nguồn servo chọn loại 5 A (XL4015). Đo dòng thật khi chạy thử rồi ghi lại vào đây.

**Servo 5.0 V:** SG90 chạy 4.8–6 V. Chỉnh XL4015 ra 5.0 V (không chỉnh 5.5 V): điện ra càng thấp thì pin càng
xuống thấp mà mạch vẫn giữ được.

**XL4015 với pin 2S:** chọn XL4015 vì rẻ và dễ mua (người dùng chốt 2026-12-23). Chip này ghi điện vào tối thiểu 8 V
và cần điện vào cao hơn điện ra khoảng 1.5–2 V. Thực tế nhiều mạch vẫn chạy ở 7 V, nhưng khi pin xuống dưới khoảng
7.0 V (hoặc lúc 12 servo cùng kéo làm áp tụt) thì ngõ ra tụt dưới 5 V, servo yếu đi. Cách xử lý:
- Firmware coi **7.0 V là pin yếu** (không đợi tới 6.0 V): báo lên điện thoại, cho robot ngồi xuống, sạc lại.
- Khi chạy thử: đo điện ra XL4015 lúc pin khoảng 7.2 V và lúc robot đang đi; ghi số đo vào đây.
- Nếu servo yếu rõ khi pin còn khá: thay bằng UBEC 5V 5A loại 2-5S (cùng cách nối, không phải sửa mạch khác).

**Diode SS34:** chân VCC của bo nối thẳng với nguồn 5 V từ cổng USB. Khi cắm USB để nạp mà pin đang bật,
diode chặn điện USB chạy ngược vào MP1584EN. Sau diode còn khoảng 4.7 V, vẫn đủ cho bộ ổn áp 3.3 V trên bo.

**Đo pin:** 8.4 V × 33 / (100 + 33) ≈ 2.08 V, nằm trong tầm đo ADC. IO36 (in trên bo là SVP) thuộc ADC1, dùng được khi đang bật Wi-Fi
(ADC2 thì không: xe tăng ESP32-CAM từng không đo được pin vì lý do này). Cầu phân áp chỉ tốn khoảng 63 µA.

## Nối dây

Chân ghi theo thứ tự trên bo thật.

### ESP32 D1 mini

Nhìn từ mặt có chip, ăng-ten ở trên, cổng USB-C ở dưới. Mỗi bên có 2 cột: cột trong (sát chip) và cột ngoài (sát mép).
Hàng 1 là hàng trên cùng, sát ăng-ten.

| Cột / hàng | Tên in trên bo | Nối tới |
|---|---|---|
| Phải trong, hàng 3 | IO22 | SCL: PCA9685 SCL, MPU6050 SCL |
| Phải trong, hàng 4 | IO21 | SDA: PCA9685 SDA, MPU6050 SDA |
| Phải trong, hàng 5 | IO17 | PCA9685 OE |
| Phải trong, hàng 6 | IO16 | MPU6050 INT |
| Phải trong, hàng 7 | GND | GND chung |
| Phải trong, hàng 8 | VCC | 5V từ MP1584EN qua diode SS34 (vạch trên diode quay về phía ESP32) |
| Trái trong, hàng 2 | SVP (IO36) | Giữa cầu phân áp 100k/33k, tụ 100 nF xuống GND |
| Trái trong, hàng 8 | 3.3V | PCA9685 VCC, MPU6050 VCC |

Toàn bộ cột ở hai bên:

| Hàng | Trái ngoài | Trái trong | Phải trong | Phải ngoài |
|---|---|---|---|---|
| 1 | GND | RST | TXD (IO1) | GND |
| 2 | NC | **SVP (IO36)** | RXD (IO3) | IO27 |
| 3 | SVN (IO39) | IO26 | **IO22** | IO25 |
| 4 | IO35 | IO18 | **IO21** | IO32 |
| 5 | IO33 | IO19 | **IO17** | TDI (IO12) |
| 6 | IO34 | IO23 | **IO16** | IO4 |
| 7 | TMS (IO14) | IO5 | **GND** | IO0 |
| 8 | NC | **3.3V** | **VCC** | IO2 |
| 9 | SD2 (IO9) | TCK (IO13) | TD0 (IO15) | SD1 (IO8) |
| 10 | CMD (IO11) | SD3 (IO10) | SD0 (IO7) | CLK (IO6) |

Nhìn từ mặt sau thì hai bên trái/phải đảo nhau. Đối chiếu bằng tên in trên bo, đừng đếm theo vị trí.

### PCA9685, hàng chân (thứ tự GND, OE, SCL, SDA, VCC, V+)

| Chân | Nối tới |
|---|---|
| GND | GND chung |
| OE | ESP32 IO17 |
| SCL | ESP32 IO22 |
| SDA | ESP32 IO21 |
| VCC | ESP32 3.3V (**không** nối 5 V) |
| V+ | Để trống. Nguồn servo vào bằng cầu đấu |
| Cầu đấu V+ / GND | XL4015 OUT+ / OUT− |
| Kênh 0–11 | Servo: kênh 0–3 = hông chân 1–4; từ kênh 4 theo cặp đùi, gối: 4–5 chân 1, 6–7 chân 2, 8–9 chân 3, 10–11 chân 4 |

Servo cắm dây nâu (GND) về phía mép bo, dây cam (xung) vào chân PWM.

### MPU6050 GY-521 (thứ tự VCC, GND, SCL, SDA, XDA, XCL, AD0, INT)

| Chân | Nối tới |
|---|---|
| VCC | ESP32 3.3V |
| GND | GND chung |
| SCL | ESP32 IO22 |
| SDA | ESP32 IO21 |
| XDA, XCL | Để trống |
| AD0 | GND (địa chỉ 0x68) |
| INT | ESP32 IO16 |

## Vì sao chọn các chân này

- Gần hết dây nằm ở **cột phải trong, hàng 3–8**, liền nhau. Bên trái chỉ có 3.3V và chân đo pin. Dây ngắn và dễ hàn.
- **IO21 (SDA) / IO22 (SCL)** là chân I2C mặc định của Arduino cho ESP32.
- **Tránh** các chân sau:
  - strapping IO0, IO2, IO5, IO12, IO15: ảnh hưởng chế độ khởi động;
  - IO6–IO11: flash;
  - IO1/IO3: cổng nạp code;
  - IO34–39: chỉ đọc được, không xuất tín hiệu.
- **IO16 / IO17 dùng được** vì module WROOM-32 không có PSRAM. Loại WROVER thì không dùng được hai chân này,
  nhưng module WROVER dài hơn hẳn, còn bo trong ảnh là WROOM.
- **OE nối IO17:** lúc khởi động, firmware kéo OE lên HIGH để tắt hết xung servo. Firmware đặt xong góc tư thế nghỉ
  rồi mới kéo OE xuống LOW, nên servo không giật lúc bật máy. Trên bo PCA9685, OE có điện trở kéo xuống (mặc định bật xung),
  nên nếu đứt dây OE thì robot vẫn chạy.
- **INT nối IO16:** MPU6050 báo khi có số liệu mới. Chưa bắt buộc, nhưng nối sẵn để firmware khỏi phải hỏi liên tục.
- Còn trống cho sau này: IO25, IO26, IO27, IO32, IO4, IO18, IO19, IO23, IO13, IO33. Ví dụ dùng cho còi hoặc đèn mắt.

## Đã kiểm tra

| Kiểm tra | Kết quả |
|---|---|
| Thứ tự 40 chân của bo | Khớp ảnh sơ đồ chân trong tài liệu board RIOT OS, **và** khớp từng nhãn in trên ảnh mặt sau bo thật (2026-12-22) |
| Module | Bo thật là ESP32-WROOM (cỡ ngắn, không PSRAM) → IO16/17 dùng được |
| IO36 là ADC1 | Bảng GPIO của ESP-IDF: ADC1 = IO32–39 (IO36 = ADC1_CH0, chỉ đọc, hợp để đo). ADC2 không dùng được khi bật Wi-Fi |
| Chân strapping | Datasheet ESP32: IO0, IO2, IO5, IO12 (MTDI), IO15 (MTDO) → không dùng |
| PCA9685 VCC 3.3 V | VCC nhận 3–5 V; điện trở kéo SDA/SCL 10 kΩ nối lên VCC, nên I2C ở mức 3.3 V, an toàn cho ESP32 |
| PCA9685 V+ | Hướng dẫn: 5–6 V cho servo. Adafruit khuyên cấp nguồn qua cầu đấu xanh vì có chống cắm ngược cực (bo clone có thể không có) |
| Tụ trên V+ | Hướng dẫn: n × 100 µF với n là số servo → 12 × 100 = 1200 µF, dùng 1000 µF |
| MPU6050 cấp 3.3 V | Module nhận 3–5 V |
| Địa chỉ I2C | PCA9685 0x40 (Adafruit). MPU6050 0x68 khi AD0 = GND: chưa đối chiếu được (trang datasheet InvenSense lỗi 503) → xác nhận bằng bước quét I2C bên dưới |
| Đo pin | 8.4 V → 2.08 V, trong tầm đo ADC |
| Thiết kế cũ ghi "hạ áp 5 A loại nhỏ 22 × 17" | **Không ổn:** module cỡ đó (MP1584) thường chỉ khoảng 3 A → tách thành 2 mạch như trên |
| XL4015 cho servo | **Chạy ngoài thông số khi pin dưới 8 V** (datasheet: vào 8–36 V). Vẫn dùng vì rẻ, dễ mua; pin yếu tính từ 7.0 V; thay UBEC 2-5S nếu servo yếu |
| Thiết kế cũ ghi ESP32-S3 DevKit 69 × 26 | Đổi sang ESP32 D1 mini (nhỏ hơn) → bên thiết kế cần sửa sàn mạch |

## Còn phải xác nhận với đồ thật

1. **Hàng chân PCA9685:** bo clone có thể xếp khác thứ tự GND, OE, SCL, SDA, VCC, V+. Đọc nhãn in trên bo.
2. **Mạch BMS:** đọc số A trên mạch hoặc trang bán.
3. **Kích thước bo D1 mini và XL4015:** đo thật rồi báo bên thiết kế để sửa sàn mạch và sàn pin.
4. **Thứ tự đánh số chân 1–4 trên thân** (chân trước trái là chân 1?): cần thống nhất với bên thiết kế trước khi viết firmware.

## Trước khi cắm servo lần đầu

1. Chưa nối gì vào XL4015 và MP1584EN. Bật công tắc, đo bằng đồng hồ: vặn biến trở XL4015 cho ra 5.0 V, MP1584EN cho ra 5.1 V.
2. Nối ESP32 và PCA9685, MPU6050. **Chưa cắm servo.** Nạp chương trình quét I2C: phải thấy **0x40**, **0x68** (và 0x70 là địa chỉ gọi chung của PCA9685).
3. Đo IO36: điện áp pin × 0.248.
4. Cắm từng servo một, cho chạy về 90°, rồi mới lắp vào chân.

## Tham khảo

- [MH-ET LIVE MiniKit for ESP32 (ESP32 D1 mini) — tài liệu board, RIOT OS](https://doc.riot-os.org/group__boards__esp32__mh-et-live-minikit.html)
- [Ảnh sơ đồ chân MH-ET LIVE MiniKit (RIOT OS)](https://gitlab.com/gschorcht/RIOT.wiki-Images/raw/master/esp32/MH-ET_LIVE_D1_mini_ESP32_pinout.png?inline=false)
- [Wemos D1 Mini ESP32 — bảng chân (espboards.dev)](https://www.espboards.dev/esp32/d1-mini32/)
- [ESP32 GPIO, ADC1/ADC2, chân flash (ESP-IDF)](https://docs.espressif.com/projects/esp-idf/en/latest/esp32/api-reference/peripherals/gpio.html)
- [ESP32 datasheet, chân strapping (Espressif)](https://www.espressif.com/sites/default/files/documentation/esp32_datasheet_en.pdf)
- [PCA9685 16 kênh — các chân (Adafruit)](https://learn.adafruit.com/16-channel-pwm-servo-driver/pinouts)
- [PCA9685 16 kênh — bản PDF đầy đủ, tụ trên V+ (Adafruit)](https://cdn-learn.adafruit.com/downloads/pdf/16-channel-pwm-servo-driver.pdf)
- [Module MPU6050 GY-521 — các chân (Components101)](https://components101.com/sensors/mpu6050-module)
