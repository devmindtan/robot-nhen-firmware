# robot-nhen-firmware

Firmware cho **robot nhện 4 chân tự cân bằng**: 12 servo SG90, ESP32 D1 mini (WROOM-32), PCA9685, MPU6050.

- **Thiết kế 3D:** [forma-designs/products/robot-nhen](https://github.com/devmindtan/forma-designs/tree/main/products/robot-nhen)
- **Linh kiện cần mua:** [docs/linh-kien.md](docs/linh-kien.md) — một bảng tổng cho điện tử, dây, vít, nhựa
- **Giải thích mạch:** [docs/giai-thich.md](docs/giai-thich.md)
- **Mạch:** [docs/mach.md](docs/mach.md) — linh kiện, nguồn, bảng nối dây theo thứ tự chân thật, các mục đã kiểm tra
- **Kế hoạch thực hiện:** [docs/ke-hoach.md](docs/ke-hoach.md) — các giai đoạn từ mua linh kiện tới huấn luyện
- **Huấn luyện tăng cường (RL):** [docs/huan-luyen.md](docs/huan-luyen.md) — quy trình dạy robot tự học dáng đi

![Sơ đồ khối](docs/so-do-khoi.svg)

![Sơ đồ mạch](docs/so-do-mach.svg)

## Trạng thái

- [x] Bảng mạch đầy đủ, đã đối chiếu tài liệu gốc (2026-12-22)
- [ ] Xác nhận với đồ thật (xem "Còn phải xác nhận" trong docs/mach.md)
- [ ] Firmware: chưa viết
- Firmware: [firmware/](firmware/) — bước 1: kiểm tra mạch + thử 12 servo qua web
- [ ] Huấn luyện RL: kế hoạch (docs/huan-luyen.md), làm sau firmware đi cổ điển

## Vẽ lại sơ đồ

```
python3 tools/ve_so_do.py
```
