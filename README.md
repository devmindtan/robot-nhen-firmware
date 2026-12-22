# robot-nhen-firmware

Firmware cho **robot nhện 4 chân tự cân bằng**: 12 servo SG90, ESP32 D1 mini (WROOM-32), PCA9685, MPU6050.

- **Thiết kế 3D:** `~/Documents/forma-designs/products/robot-nhen` (repo forma-designs)
- **Mạch:** [docs/mach.md](docs/mach.md) — linh kiện, nguồn, bảng nối dây theo thứ tự chân thật, các mục đã kiểm tra

![Sơ đồ mạch](docs/so-do-mach.svg)

## Trạng thái

- [x] Bảng mạch đầy đủ, đã đối chiếu tài liệu gốc (2026-12-22)
- [ ] Xác nhận với đồ thật (xem "Còn phải xác nhận" trong docs/mach.md)
- [ ] Firmware: chưa viết

## Vẽ lại sơ đồ

```
python3 tools/ve_so_do.py
```
