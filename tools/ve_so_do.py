#!/usr/bin/env python3
"""Vẽ docs/so-do-mach.svg — sơ đồ mạch robot nhện, chân vẽ đúng thứ tự trên linh kiện thật.

Thứ tự chân lấy từ:
- ESP32 D1 mini (MH-ET LIVE MiniKit, ESP32-WROOM-32): ảnh sơ đồ chân trong tài liệu board của RIOT OS.
  Nhìn từ trên, ăng-ten ở trên, cổng USB ở dưới; 4 cột × 10 hàng.
- PCA9685 (bo kiểu Adafruit): hàng chân GND OE SCL SDA VCC V+ (đối chiếu nhãn in trên bo thật)
- GY-521 (MPU6050): VCC GND SCL SDA XDA XCL AD0 INT
Chạy: python3 tools/ve_so_do.py
"""
import pathlib

W, H = 1160, 1000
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


def pin(x, y, label, color, side):
    """Chấm chân + nhãn. side: 'l' nhãn bên trái chấm, 'r' nhãn bên phải."""
    on = color != C["off"]
    out.append(f'<circle cx="{x}" cy="{y}" r="4" fill="#fff" stroke="{color}" stroke-width="2"/>')
    t(x - 9 if side == "l" else x + 9, y + 4, label, 11, "end" if side == "l" else "start",
      600 if on else 400, color if on else C["dim"])


t(24, 30, "Robot nhện — sơ đồ mạch (chân vẽ đúng thứ tự trên linh kiện thật)", 15, w=600)
t(24, 50, "ESP32 D1 mini (WROOM-32) · PCA9685 16 kênh · MPU6050 (GY-521) · 12 × SG90 · pin 2S 18650. "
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
t(56, 166, "Các khối nguồn: chân − / GND nối về GND chung (đường xám dưới đáy).", 10.5, fill=C["dim"])

# cầu phân áp đo pin
box(330, 166, 100, 66, "Phân áp", "100k / 33k\n+ tụ 100 nF")
path("M436 100V152H380V166", C["bat"], 1.5); dot(436, 100, C["red"])

# ---------------- ESP32 D1 mini ----------------
BX0, BX1, BY0 = 420, 640, 330
XLO, XLI, XRI, XRO = 420, 462, 598, 640          # cột: trái ngoài, trái trong, phải trong, phải ngoài
ROW0, DY = 380, 30


def ry(r):
    return ROW0 + (r - 1) * DY


LO = ["GND", "NC", "IO39", "IO35", "IO33", "IO34", "IO14", "NC", "IO9", "IO11"]
LI = ["RST", "IO36", "IO26", "IO18", "IO19", "IO23", "IO5", "3V3", "IO13", "IO10"]
RI = ["TXD", "RXD", "IO22", "IO21", "IO17", "IO16", "GND", "VCC 5V", "IO15", "IO7"]
RO = ["GND", "IO27", "IO25", "IO32", "IO12", "IO4", "IO0", "IO2", "IO8", "IO6"]
box(BX0, BY0, BX1 - BX0, ry(10) - BY0 + 40)
t((BX0 + BX1) / 2, BY0 - 26, "ESP32 D1 mini (nhìn từ trên)", 12.5, "middle", 600)
t((BX0 + BX1) / 2, BY0 - 10, "ăng-ten phía trên", 10.5, "middle", fill=C["dim"])
t((BX0 + BX1) / 2, ry(10) + 32, "cổng USB phía dưới", 10.5, "middle", fill=C["dim"])
used_ri = {3: ("SCL · IO22", C["scl"]), 4: ("SDA · IO21", C["sda"]), 5: ("OE · IO17", C["oe"]),
           6: ("INT · IO16", C["int_"]), 7: ("GND", C["gnd"]), 8: ("5V · VCC", C["v5"])}
for r in range(1, 11):
    y = ry(r)
    pin(XLO, y, LO[r - 1], C["off"], "l")
    pin(XLI, y, "3V3" if r == 8 else LI[r - 1], C["v33"] if r == 8 else C["off"], "r")
    lab, col = used_ri.get(r, (RI[r - 1], C["off"]))
    pin(XRI, y, lab, col, "l")
    lab, col = (("IO32", C["bat"]) if r == 4 else (RO[r - 1], C["off"]))
    pin(XRO, y, lab, col, "r")
t(BX0 - 60, ry(9) + 4, "IO6–11: flash, cấm", 10, "end", fill=C["dim"])


def from_ri(r, busx, color):
    """Dây từ cột phải-trong: nhích xuống nửa hàng để đi giữa 2 chân cột phải-ngoài."""
    y = ry(r)
    path(f"M{XRI} {y}H{XRI + 14}V{y + 15}H{busx}", color)
    dot(busx, y + 15, color)
    return y + 15


# ---------------- PCA9685 ----------------
PX0, PX1, PY = 860, 1120, 330
box(PX0, PY, PX1 - PX0, 250)
t(PX0 + 70, PY + 20, "PCA9685 16 kênh", 13, w=600)
t(PX0 + 70, PY + 37, "địa chỉ I2C 0x40 · hàng chân bên trái", 10.5, fill=C["dim"])
out.append(f'<rect x="{PX0 + 120}" y="{PY - 10}" width="60" height="18" rx="3" fill="#fff" stroke="{C["v5"]}" stroke-width="1.5"/>')
t(PX0 + 150, PY + 3, "V+  GND", 10, "middle", 600, C["v5"])
t(PX0 + 186, PY - 4, "← cầu đấu", 10, fill=C["dim"])
t(PX0 + 110, PY + 80, "Tụ 1000 µF ≥ 10 V", 11, fill=C["v5"], w=600)
t(PX0 + 110, PY + 95, "hàn vào lỗ tụ trên bo", 10.5, fill=C["dim"])
t(PX0 + 110, PY + 190, "Kênh 0–11 → 12 servo", 11, w=600)
t(PX0 + 110, PY + 205, "nâu GND · đỏ V+ · cam xung", 10.5, fill=C["dim"])
t(PX0 + 110, PY + 220, "chân 1 = 0–2, chân 2 = 3–5", 10.5, fill=C["dim"])
t(PX0 + 110, PY + 235, "chân 3 = 6–8, chân 4 = 9–11", 10.5, fill=C["dim"])
P = {}
for k, (n, c) in enumerate(zip(["GND", "OE", "SCL", "SDA", "VCC", "V+"],
                               [C["gnd"], C["oe"], C["scl"], C["sda"], C["v33"], C["off"]])):
    P[n] = PY + 60 + k * 26
    pin(PX0, P[n], n + (" (để trống)" if n == "V+" else ""), c, "r")

# ---------------- MPU6050 ----------------
MX0, MX1, MY = 860, 1120, 620
box(MX0, MY, MX1 - MX0, 250)
t(MX0 + 110, MY + 20, "MPU6050 (GY-521)", 13, w=600)
t(MX0 + 110, MY + 37, "0x68 (AD0 = GND)", 10.5, fill=C["dim"])
t(MX0 + 110, MY + 52, "hàng chân bên trái", 10.5, fill=C["dim"])
M = {}
for k, (n, c) in enumerate(zip(["VCC", "GND", "SCL", "SDA", "XDA", "XCL", "AD0", "INT"],
                               [C["v33"], C["gnd"], C["scl"], C["sda"], C["off"], C["off"], C["gnd"], C["int_"]])):
    M[n] = MY + 40 + k * 26
    pin(MX0, M[n], n + (" (để trống)" if n in ("XDA", "XCL") else ""), c, "r")


def bus(busx, color, ys_mod, ys_esp):
    ys = ys_mod + ys_esp
    path(f"M{busx} {min(ys)}V{max(ys)}", color)
    for y in ys_mod:
        path(f"M{PX0} {y}H{busx}", color); dot(busx, y, color)


# ---------------- dây nối: mỗi tín hiệu một thanh dọc giữa ESP32 và module ----------------
bus(756, C["scl"], [P["SCL"], M["SCL"]], [from_ri(3, 756, C["scl"])])
bus(768, C["sda"], [P["SDA"], M["SDA"]], [from_ri(4, 768, C["sda"])])
bus(780, C["oe"], [P["OE"]], [from_ri(5, 780, C["oe"])])
bus(792, C["int_"], [M["INT"]], [from_ri(6, 792, C["int_"])])

# GND chung
gy = from_ri(7, 744, C["gnd"])
gys = [P["GND"], M["GND"], M["AD0"]]
path(f"M744 {min(gys + [gy])}V960", C["gnd"])
for y in gys:
    path(f"M{PX0} {y}H744", C["gnd"]); dot(744, y, C["gnd"])
path("M40 960H760", C["gnd"]); dot(744, 960, C["gnd"])
path("M40 960V144", C["gnd"], 1.5)
t(420, 978, "GND chung: pin −, BMS P−, 2 hạ áp, PCA9685 (GND + cầu đấu), MPU6050, ESP32", 10.5, "middle", fill=C["gnd"])

# 3V3: từ cột trái-trong, vòng xuống dưới bo sang thanh 3V3
y8 = ry(8)
path(f"M{XLI} {y8}H{XLI - 14}V{y8 + 15}H400V{ry(10) + 60}H804V{P['VCC']}", C["v33"])
for y in [P["VCC"], M["VCC"]]:
    path(f"M{PX0} {y}H804", C["v33"]); dot(804, y, C["v33"])

# 5V từ hạ áp B qua diode SS34 vào chân VCC (cột phải-trong, hàng 8)
path("M620 204H660", C["v5"])
out.append('<path d="M660 196V212L676 204Z" fill="#fff" stroke="#cf222e" stroke-width="1.5"/>')
path("M676 196V212", C["v5"], 1.5)
t(668, 230, "SS34", 10.5, "middle", fill=C["v5"])
path(f"M676 204H828V{ry(8) + 15}", C["v5"])
from_ri(8, 828, C["v5"])
t(834, 250, "≈ 4.7 V sau diode", 10.5, fill=C["v5"])
t(834, 265, "→ chân VCC (5V)", 10.5, fill=C["v5"])

# servo 5.5 V từ hạ áp A sang cầu đấu PCA9685
path(f"M620 100H1140V300H{PX0 + 135}V{PY - 10}", C["v5"], 2.5)
t(1134, 150, "5.5 V servo", 10.5, "end", fill=C["v5"])

# đo pin: phân áp → IO32 (cột phải-ngoài, hàng 4)
path(f"M380 232V250H816V{ry(4) + 8}H{XRO + 6}V{ry(4)}H{XRO}", C["bat"])
dot(816, ry(4) + 8, C["bat"])
t(386, 246, "≤ 2.1 V", 10, fill=C["bat"])

pathlib.Path(__file__).resolve().parent.parent.joinpath("docs/so-do-mach.svg").write_text(
    f'<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 {W} {H}" font-family="system-ui, sans-serif">\n'
    f'<rect width="{W}" height="{H}" fill="#ffffff"/>\n' + "\n".join(out) + "\n</svg>\n")
print("docs/so-do-mach.svg")
