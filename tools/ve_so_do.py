#!/usr/bin/env python3
"""Vẽ docs/so-do-mach.svg — sơ đồ mạch robot nhện, chân vẽ đúng thứ tự trên linh kiện thật.

Thứ tự chân lấy từ:
- ESP32-S3-DevKitC-1 v1.1: bảng J1/J3 trong user guide của Espressif
- PCA9685 (bo kiểu Adafruit): hàng chân GND OE SCL SDA VCC V+ (đối chiếu nhãn in trên bo thật)
- GY-521 (MPU6050): VCC GND SCL SDA XDA XCL AD0 INT
Chạy: python3 tools/ve_so_do.py
"""
import pathlib

W, H = 1080, 1000
out = []
C = dict(txt="#1f2328", dim="#59636e", box="#8c959f", red="#d63a3a", gnd="#57606a",
         sda="#1a7f37", scl="#8250df", v33="#bc4c00", oe="#0969da", int_="#bf3989",
         bat="#9a6700", v5="#cf222e", off="#afb8c1")


def t(x, y, s, size=11.5, anchor="start", w=400, fill=C["txt"]):
    out.append(f'<text x="{x}" y="{y}" font-size="{size}" text-anchor="{anchor}" font-weight="{w}" fill="{fill}">{s}</text>')


def box(x, y, w, h, title=None, sub=None):
    out.append(f'<rect x="{x}" y="{y}" width="{w}" height="{h}" rx="8" fill="#fff" stroke="{C["box"]}" stroke-width="1.25"/>')
    if title:
        t(x + 10, y + 20, title, 13, w=600)
    if sub:
        for i, s in enumerate(sub.split("\n")):
            t(x + 10, y + 37 + 15 * i, s, 11, fill=C["dim"])


def path(d, color, width=2):
    out.append(f'<path d="{d}" fill="none" stroke="{color}" stroke-width="{width}"/>')


def dot(x, y, color):
    out.append(f'<circle cx="{x}" cy="{y}" r="3.2" fill="{color}"/>')


def pin(x, y, label, color, right=True):
    """Chấm chân trên mép hộp + nhãn chân bên trong hộp."""
    out.append(f'<circle cx="{x}" cy="{y}" r="4" fill="#fff" stroke="{color}" stroke-width="2"/>')
    t(x - 10 if right else x + 10, y + 4, label, 11.5, "end" if right else "start", 600 if color != C["off"] else 400,
      color if color != C["off"] else C["dim"])


t(24, 30, "Robot nhện — sơ đồ mạch (chân vẽ đúng thứ tự trên linh kiện thật)", 15, w=600)
t(24, 50, "ESP32-S3-DevKitC-1 · PCA9685 16 kênh · MPU6050 (GY-521) · 12 × SG90 · pin 2S 18650. "
          "Servo và vi điều khiển lấy điện từ 2 mạch hạ áp riêng, GND chung.", 11.5, fill=C["dim"])

# ---------------- khối nguồn (hàng trên) ----------------
box(20, 80, 120, 64, "Pin 2S 18650", "6.0–8.4 V")
box(170, 80, 120, 64, "Mạch BMS 2S", "≥ 8 A liên tục")
box(320, 80, 100, 64, "Công tắc", "≥ 5 A")
path("M140 100H170", C["red"]); path("M290 100H320", C["red"])
t(146, 94, "B+", 10, fill=C["red"]); t(296, 94, "P+", 10, fill=C["red"])
path("M420 100H470", C["red"]); dot(450, 100, C["red"])
path("M450 100V200H470", C["red"])
t(444, 92, "7.4 V", 10.5, "end", fill=C["red"])

box(470, 74, 150, 56, "Hạ áp A · 5 A", "chỉnh ra 5.5 V → servo")
box(470, 176, 150, 56, "Hạ áp B · ≥ 1 A", "chỉnh ra 5.1 V → ESP32")
path("M620 100H650V262H200V310", C["v5"], 2.5)
t(656, 150, "5.5 V servo", 10.5, fill=C["v5"])

# diode
path("M620 204H660", C["v5"])
out.append('<path d="M660 196V212L676 204Z" fill="#fff" stroke="#cf222e" stroke-width="1.5"/>')
path("M676 196V212", C["v5"], 1.5)
t(668, 230, "SS34", 10.5, "middle", fill=C["v5"])
path("M676 204H740V276H414V" + str(340 + 20 * 26) + "H430", C["v5"])
t(746, 240, "≈ 4.7 V sau diode", 10.5, fill=C["v5"])
t(746, 255, "→ chân 5V", 10.5, fill=C["v5"])

# cầu phân áp đo pin
box(330, 166, 100, 66, "Phân áp", "100k / 33k\n+ tụ 100 nF")
path("M436 100V152H380V166", C["bat"], 1.5); dot(436, 100, C["red"])
path("M380 232V246H402V" + str(340 + 3 * 26) + "H430", C["bat"])
t(386, 243, "≤ 2.1 V", 10, fill=C["bat"])

# ký hiệu GND cho khối nguồn
t(56, 166, "Các khối nguồn: chân − / GND nối về GND chung (đường xám dưới đáy).", 10.5, fill=C["dim"])

# ---------------- ESP32-S3-DevKitC-1 ----------------
EX0, EX1, EY = 430, 700, 340
J1 = ["3V3", "3V3", "RST", "4", "5", "6", "7", "15", "16", "17", "18", "8", "3", "46", "9", "10", "11", "12",
      "13", "14", "5V", "G"]
J3 = ["G", "TX", "RX", "1", "2", "42", "41", "40", "39", "38", "37", "36", "35", "0", "45", "48", "47", "21",
      "20", "19", "G", "G"]
box(EX0, EY - 40, EX1 - EX0, 22 * 26 + 50)
t((EX0 + EX1) / 2, EY - 22, "ESP32-S3-DevKitC-1 (nhìn từ trên)", 12.5, "middle", 600)
t(EX0 + 8, EY - 6, "J1", 10.5, fill=C["dim"]); t(EX1 - 8, EY - 6, "J3", 10.5, "end", fill=C["dim"])
used = {1: ("3V3", C["v33"]), 4: ("GPIO4 · đo pin", C["bat"]), 5: ("GPIO5 · OE", C["oe"]),
        6: ("GPIO6 · INT", C["int_"]), 12: ("GPIO8 · SDA", C["sda"]), 15: ("GPIO9 · SCL", C["scl"]),
        21: ("5V vào", C["v5"]), 22: ("G", C["gnd"])}
for i, n in enumerate(J1, 1):
    y = EY + (i - 1) * 26
    lab, col = used.get(i, (n if n in ("3V3", "RST", "G", "5V") else f"GPIO{n}", C["off"]))
    pin(EX0, y, f"{i} · {lab}", col, right=False)
for i, n in enumerate(J3, 1):
    y = EY + (i - 1) * 26
    lab = n if n in ("G", "TX", "RX") else f"GPIO{n}"
    if n in ("35", "36", "37"):
        lab += " · PSRAM"
    pin(EX1, y, f"{lab} · {i}", C["off"], right=True)
t((EX0 + EX1) / 2, EY + 22 * 26 + 4, "J3 không dùng", 10.5, "middle", fill=C["dim"])

# ---------------- PCA9685 ----------------
PX0, PX1, PY = 60, 300, 320
box(PX0, PY, PX1 - PX0, 250, "PCA9685 16 kênh", "địa chỉ I2C 0x40\nhàng chân bên phải")
out.append(f'<rect x="170" y="{PY - 10}" width="60" height="18" rx="3" fill="#fff" stroke="{C["v5"]}" stroke-width="1.5"/>')
t(200, PY + 3, "V+  GND", 10, "middle", 600, C["v5"])
t(120, PY - 4, "cầu đấu →", 10, "middle", fill=C["dim"])
t(PX0 + 10, PY + 100, "Tụ 1000 µF ≥ 10 V", 11, fill=C["v5"], w=600)
t(PX0 + 10, PY + 115, "hàn vào lỗ tụ trên bo", 10.5, fill=C["dim"])
t(PX0 + 10, PY + 190, "Kênh 0–11 → 12 servo", 11, w=600)
t(PX0 + 10, PY + 205, "nâu GND · đỏ V+ · cam xung", 10.5, fill=C["dim"])
t(PX0 + 10, PY + 220, "chân 1 = 0–2, chân 2 = 3–5", 10.5, fill=C["dim"])
t(PX0 + 10, PY + 235, "chân 3 = 6–8, chân 4 = 9–11", 10.5, fill=C["dim"])
pca = ["GND", "OE", "SCL", "SDA", "VCC", "V+"]
pcol = [C["gnd"], C["oe"], C["scl"], C["sda"], C["v33"], C["off"]]
P = {}
for k, (n, c) in enumerate(zip(pca, pcol)):
    y = PY + 30 + k * 26
    P[n] = y
    pin(PX1, y, n + (" (để trống)" if n == "V+" else ""), c)

# ---------------- MPU6050 ----------------
MX0, MX1, MY = 60, 300, 620
box(MX0, MY, MX1 - MX0, 240, "MPU6050 (GY-521)", "địa chỉ 0x68 (AD0 = GND)\nhàng chân bên phải")
mpu = ["VCC", "GND", "SCL", "SDA", "XDA", "XCL", "AD0", "INT"]
mcol = [C["v33"], C["gnd"], C["scl"], C["sda"], C["off"], C["off"], C["gnd"], C["int_"]]
M = {}
for k, (n, c) in enumerate(zip(mpu, mcol)):
    y = MY + 30 + k * 26
    M[n] = y
    pin(MX1, y, n + (" (để trống)" if n in ("XDA", "XCL") else ""), c)


def ey(n):
    return EY + (n - 1) * 26


# ---------------- dây nối (mỗi tín hiệu một thanh dọc) ----------------
def net(busx, color, mod_pins, esp_pin=None):
    ys = [y for y in mod_pins]
    if esp_pin:
        ys.append(ey(esp_pin))
    path(f"M{busx} {min(ys)}V{max(ys)}", color)
    for y in mod_pins:
        path(f"M{PX1} {y}H{busx}", color); dot(busx, y, color)
    if esp_pin:
        path(f"M{busx} {ey(esp_pin)}H{EX0}", color); dot(busx, ey(esp_pin), color)


net(342, C["v33"], [P["VCC"], M["VCC"]], 1)
net(354, C["sda"], [P["SDA"], M["SDA"]], 12)
net(366, C["scl"], [P["SCL"], M["SCL"]], 15)
net(378, C["oe"], [P["OE"]], 5)
net(390, C["int_"], [M["INT"]], 6)
# GND chung: PCA GND, MPU GND, AD0, ESP G, và đường đáy cho khối nguồn
gys = [P["GND"], M["GND"], M["AD0"]]
path(f"M330 {min(gys)}V960", C["gnd"])
for y in gys:
    path(f"M{PX1} {y}H330", C["gnd"]); dot(330, y, C["gnd"])
path(f"M330 {ey(22)}H{EX0}", C["gnd"]); dot(330, ey(22), C["gnd"])
path("M40 960H760", C["gnd"])
t(560, 978, "GND chung: pin −, BMS P−, 2 hạ áp, PCA9685 (GND + cầu đấu), MPU6050, ESP32", 10.5, "middle", fill=C["gnd"])
path("M40 960V144", C["gnd"], 1.5); dot(330, 960, C["gnd"])

pathlib.Path(__file__).resolve().parent.parent.joinpath("docs/so-do-mach.svg").write_text(
    f'<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 {W} {H}" font-family="system-ui, sans-serif">\n'
    f'<rect width="{W}" height="{H}" fill="#ffffff"/>\n' + "\n".join(out) + "\n</svg>\n")
print("docs/so-do-mach.svg")
