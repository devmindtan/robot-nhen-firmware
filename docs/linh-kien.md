# Robot nhện — danh sách linh kiện cần mua

Gom từ [mạch](mach.md) và [thiết kế 3D](https://github.com/devmindtan/forma-designs/tree/main/products/robot-nhen) (bản v1.1.0 + nháp hiện tại).
Cột **Tên khi mua** là chữ để tìm trên Shopee / cửa hàng linh kiện. Cột **Bắt buộc** là thông số phải đúng, mua sai là không chạy.

Cột **Có**: ✅ đã có sẵn, ☐ còn phải mua.

**Tiến độ:** đã có 11 / 27 món (không tính nhựa).

## Điện tử

| # | Có | Tên khi mua | Mua | SL | Bắt buộc | Dùng để |
|---|:-:|---|---|---|---|---|
| 1 | ✅ | **ESP32 D1 mini** (ESP32-WROOM-32, cổng USB-C) |  | 1 | Bản WROOM-32 | Bộ não: tính dáng đi, Wi-Fi |
| 2 | ✅ | **Mạch PCA9685 16 kênh** (bo xanh kiểu Adafruit) |  | 1 | Có cầu đấu xanh V+/GND | Ra xung cho 12 servo |
| 3 | ☐ | **Cảm biến MPU6050 GY-521** | [icdayroi](https://icdayroi.com/cam-bien-goc-gy-521-mpu6050) | 1 | | Đo độ nghiêng để giữ thăng bằng |
| 4 | ☐ | **Servo SG90** | [icdayroi](https://icdayroi.com/servo-sg90) | 12 (+1–2 dự phòng) | Bánh răng nhựa 9 g loại thường | 3 servo mỗi chân × 4 chân |
| 5 | ☐ | **Pin 18650 xả cao 20 A** — Lishen LR1865SZ 2000 mAh | [icdayroi](https://icdayroi.com/pin-cell-18650-4200mah-3-7v) | 2 | **≥ 10 A**, cùng hãng, cùng lô | Nguồn chính 2S (7.4 V) |
| 6 | ☐ | **Hộp đế pin 2 × 18650** (loại thường, không phải loại song song) | [icdayroi](https://icdayroi.com/hop-de-pin-18650-loai-2-cell) | 1 | **Nối tiếp** (lắp pin vào, đo 2 dây ra ~7.4 V). Hộp 73.2 × 40.5 × 20 mm | Giữ pin trên sàn pin |
| 7 | ☐ | **Mạch bảo vệ pin BMS 2S 20A có cân bằng** (mã HX-2S-JH20) | [Tuyết Nga](https://dientutuyetnga.com/products/mach-sac-can-bang-bao-ve-pin-2s-20a-1) | 1 | **≥ 8 A**, có chân BM (cân bằng) | Chống sạc quá, xả cạn, chập |
| 8 | ☐ | **Mạch sạc pin 2S Type-C 8.4V** | [icdayroi](https://icdayroi.com/mach-sac-pin-18650-3-6v-sang-2s-2a-8-4v-type-c) | 1 | Ra 8.4 V | Sạc bằng sạc điện thoại 5 V |
| 9 | ☐ | **Công tắc bập bênh KCD1-110 6A** (2 chân, mặt 21 mm) | [icdayroi](https://icdayroi.com/cong-tac-kcd1-110-6a250v-21mm) | 1 | **≥ 5 A**, lỗ trên thân 19 × 13 mm | Bật/tắt robot |
| 10 | ✅ | **Mạch giảm áp XL4015 5A** (loại 2 biến trở, có giới hạn dòng) |  | 1 | 5 A | Nguồn 5.0 V cho servo |
| 11 | ☐ | **Mạch hạ áp MP1584EN** (mạch nhỏ 22 × 17 mm) | [icdayroi](https://icdayroi.com/mach-nguon-giam-ap-dc-mini-3a) | 1 | | Nguồn 5.1 V cho ESP32 |
| 12 | ☐ | **Diode Schottky SS34** 3A 40V (SMC) | [icdayroi](https://icdayroi.com/diode-ss34-3a-40v-smc-1n5822-ss34c) | 1 (+1) | 3 A | Chặn điện USB chạy ngược |
| 13 | ✅ | **Tụ hoá 1000 µF** (≥ 10 V) |  | 1 | ≥ 10 V | Đỡ sụt áp servo. **Có sẵn trên PCA9685** (1000 µF 10 V, góc trên trái), không cần mua |
| 14 | ☐ | **Điện trở 100 kΩ** 1/2 W | [icdayroi](https://icdayroi.com/dien-tro-100k-1-2w-5-goi-10-con) | 1 (+vài) | | Cầu phân áp đo pin |
| 15 | ☐ | **Điện trở 33 kΩ** 1/4 W | [icdayroi](https://icdayroi.com/dien-tro-33k-1-4w-1-goi-50-con) | 1 (+vài) | | Cầu phân áp đo pin |
| 16 | ☐ | **Tụ gốm 100 nF (mã 104)** 50 V | [icdayroi](https://icdayroi.com/tu-multilayer-ceramic-100nf50v) | 1 (+vài) | | Lọc số đo pin |

## Dây, vật tư lắp điện

| # | Có | Tên khi mua | Mua | SL | Dùng để |
|---|:-:|---|---|---|---|
| 17 | ✅ | **Dây điện silicon 20 AWG** đỏ + đen |  | ~1 m mỗi màu | Dây nguồn: pin, BMS, công tắc, XL4015, PCA9685 |
| 18 | ✅ | **Dây điện 24 AWG** đỏ + đen |  | ~1 m mỗi màu | Mạch sạc, MP1584EN |
| 19 | ✅ | **Dây 26 AWG** nhiều màu (hoặc dây cắm Dupont cái-cái) |  | ~2 m | Tín hiệu: I2C, OE, INT, dây cân bằng BM |
| 20 | ☐ | **Ống co nhiệt** cỡ 2 / 3 / 5 mm |  | 1 bộ | Bọc mối hàn; bọc mũi chân cho bám |
| 21 | ☐ | **Băng keo 2 mặt** loại dày (xốp) |  | 1 cuộn | Dán BMS, MP1584EN, mạch sạc |
| 22 | ☐ | **Dây dán velcro** bản 10 mm |  | ~30 cm | Quai giữ hộp pin qua 2 khe sàn pin |
| 23 | ✅ | Thiếc hàn, nhựa thông |  | | |

## Vít

| # | Có | Tên khi mua | Mua | SL | Dùng để |
|---|:-:|---|---|---|---|
| 24 | ☐ | **Vít M2 × 8** (đầu tròn, kèm đai ốc nếu cần) |  | 52 (+10) | Tai servo 24, vít tâm trục servo 24, cột mạch 4 |
| 25 | ✅ | **Vít M2.5 × 12** |  | 16 | Má trước vào cầu nối (2 vít × 8 má) |
| 26 | ✅ | **Vít M2.5 × 6** |  | 4 | Sàn pin vào cột |
| 27 | ✅ | **Vít M3 + đai ốc khóa (nylon)** |  | 8 bộ | Trục xoay càng U (chịu lực nhất); chiều dài đo theo chi tiết in |

## Nhựa in, vật tư khác

| # | Tên khi mua | Mua | SL | Dùng để |
|---|---|---|---|---|
| 28 | **Nhựa PETG 1.75 mm** |  | 1 cuộn 1 kg (dư) | In toàn bộ chi tiết — *đang có* |
| 29 | **PETG đỏ** (hoặc sơn đỏ) |  | ít | 4 mắt (có thể in màu chính rồi sơn) |
| 30 | **Cao su tấm mỏng** 1–2 mm (hoặc ống co nhiệt to) |  | ít | Dán mũi chân cho chân bám sàn (đệm chân PETG trơn) |

## Dụng cụ cần có

Mỏ hàn, đồng hồ vạn năng (chỉnh XL4015, MP1584EN và kiểm tra cực trước khi cắm), tua vít đầu nhỏ, kìm tuốt dây.

## Lưu ý khi mua

- **Pin 18650:** mua loại có thông số xả rõ (≥ 10 A), tránh pin "dung lượng 9 900 mAh" giá rẻ (thường là pin dỏm, xả yếu).
- **BMS:** đọc kỹ dòng (8 A trở lên) và có chân **BM**. Nếu bo có thêm chân **C−**, xem lại cách nối trong [mạch](mach.md).
- **Servo SG90:** mua dư 1–2 cái; loại rẻ hay có cái lệch góc hoặc rơ.
- Kích thước trong thiết kế 3D đang là **giả định** cho: hộp pin, BMS, XL4015, MP1584EN, mạch sạc, công tắc. Có hàng thì đo và báo bên thiết kế.
