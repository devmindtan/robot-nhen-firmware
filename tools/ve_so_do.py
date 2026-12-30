#!/usr/bin/env python3
"""Vẽ 2 sơ đồ của robot nhện:
- docs/so-do-mach.svg : nối dây chi tiết, chân vẽ đúng thứ tự trên linh kiện thật
- docs/so-do-khoi.svg : sơ đồ khối đơn giản (khối nào nối khối nào)

Thứ tự chân lấy từ:
- ESP32 D1 mini (MH-ET LIVE MiniKit, ESP32-WROOM-32): ảnh sơ đồ chân trong tài liệu board của RIOT OS,
  đã khớp từng nhãn với ảnh mặt sau bo thật (docs/anh/). Nhìn từ trên: ăng-ten ở trên, USB ở dưới; 4 cột × 10 hàng.
- PCA9685 (bo kiểu Adafruit): GND OE SCL SDA VCC V+ (đối chiếu nhãn in trên bo thật)
- GY-521 (MPU6050): VCC GND SCL SDA XDA XCL AD0 INT
Chạy: python3 tools/ve_so_do.py
"""
import pathlib

DOCS = pathlib.Path(__file__).resolve().parent.parent / "docs"
C = dict(txt="#1f2328", dim="#59636e", box="#8c959f", red="#d63a3a", gnd="#57606a",
         sda="#1a7f37", scl="#8250df", v33="#bc4c00", oe="#0969da", int_="#bf3989",
         bat="#9a6700", v5="#cf222e", off="#afb8c1", fill="#f6f8fa")


class Svg:
    def __init__(self):
        self.o = []

    def t(self, x, y, s, size=11.5, anchor="start", w=400, fill=C["txt"]):
        self.o.append(f'<text x="{x}" y="{y}" font-size="{size}" text-anchor="{anchor}" '
                      f'font-weight="{w}" fill="{fill}">{s}</text>')

    def box(self, x, y, w, h, title=None, sub=None, center=False, fill="#fff"):
        self.o.append(f'<rect x="{x}" y="{y}" width="{w}" height="{h}" rx="8" fill="{fill}" '
                      f'stroke="{C["box"]}" stroke-width="1.25"/>')
        lines = sub.split("\n") if sub else []
        if center:
            top = y + h / 2 - (len(lines) * 15) / 2 + (4 if lines else 5)
            if title:
                self.t(x + w / 2, top, title, 13, "middle", 600)
            for i, s in enumerate(lines):
                self.t(x + w / 2, top + 17 + 15 * i, s, 11, "middle", fill=C["dim"])
        else:
            if title:
                self.t(x + 12, y + 22, title, 13, w=600)
            for i, s in enumerate(lines):
                self.t(x + 12, y + 40 + 15 * i, s, 11, fill=C["dim"])

    def path(self, d, color, width=2):
        self.o.append(f'<path d="{d}" fill="none" stroke="{color}" stroke-width="{width}" '
                      f'stroke-linejoin="round"/>')

    def dot(self, x, y, color):
        self.o.append(f'<circle cx="{x}" cy="{y}" r="3.5" fill="{color}"/>')

    def pin(self, x, y, label, color, side):
        on = color != C["off"]
        self.o.append(f'<circle cx="{x}" cy="{y}" r="4.5" fill="#fff" stroke="{color}" stroke-width="2"/>')
        self.t(x - 10 if side == "l" else x + 10, y + 4, label, 11.5, "end" if side == "l" else "start",
               600 if on else 400, color if on else C["dim"])

    def arrow(self, x1, y1, x2, y2, color, label=None, lx=0, ly=-6):
        self.o.append(f'<line x1="{x1}" y1="{y1}" x2="{x2}" y2="{y2}" stroke="{color}" stroke-width="2" '
                      f'marker-end="url(#m{color[1:]})"/>')
        if label:
            self.t((x1 + x2) / 2 + lx, (y1 + y2) / 2 + ly, label, 11, "middle", fill=color)

    def save(self, name, w, h, colors=()):
        defs = "".join(
            f'<marker id="m{c[1:]}" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="7" markerHeight="7" '
            f'orient="auto-start-reverse"><path d="M0 0L10 5L0 10Z" fill="{c}"/></marker>' for c in colors)
        (DOCS / name).write_text(
            f'<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 {w} {h}" font-family="system-ui, sans-serif">\n'
            f'<defs>{defs}</defs>\n<rect width="{w}" height="{h}" fill="#ffffff"/>\n' + "\n".join(self.o) + "\n</svg>\n")
        print("docs/" + name)


# =====================================================================================
# 1. Sơ đồ nối dây
# =====================================================================================
s = Svg()
W, H = 1200, 1050
s.t(40, 34, "Robot nhện — sơ đồ nối dây (chân vẽ đúng thứ tự trên linh kiện thật)", 16, w=600)
s.t(40, 56, "ESP32 D1 mini · PCA9685 · MPU6050 (GY-521) · 12 × SG90 · pin 2S 18650 — "
            "servo lấy điện từ XL4015, ESP32 từ MP1584EN, chung GND", 12, fill=C["dim"])

# ---- hàng nguồn: các hộp cao 60, cách đều ----
PY0 = 90                      # mép trên hàng nguồn
RX, NODE = 380, PY0 + 150      # cụm đo pin: cột điện trở 100k, điểm giữa
YL = PY0 + 30                 # đường điện chính
s.box(40, PY0, 140, 60, "Pin 2S 18650", "6.0–8.4 V")
s.box(220, PY0, 140, 60, "BMS 2S 20A", "HX-2S-JH20, cân bằng")
s.box(400, PY0, 120, 60, "KCD1-110 6A", "công tắc bập bênh")
s.box(620, PY0, 160, 60, "XL4015 5A", "chỉnh ra 5.0 V")
s.box(620, PY0 + 100, 160, 60, "MP1584EN", "chỉnh ra 5.1 V")
for a, b in [(180, 220), (360, 400), (520, 620)]:
    s.path(f"M{a} {YL}H{b}", C["red"])
s.t(570, YL - 8, "7.4 V", 11, "middle", fill=C["red"])
s.dot(560, YL, C["red"]); s.dot(590, YL, C["red"])
s.path(f"M590 {YL}V{YL + 100}H620", C["red"])                     # → hạ áp B
s.path(f"M560 {YL}V{PY0 + 80}H{RX}V{PY0 + 100}", C["bat"], 1.5)       # → cụm đo pin
# cụm đo pin vẽ từng linh kiện: 100k nối tiếp 33k xuống GND, điểm giữa → IO36, tụ 100 nF song song 33k
def dien_tro(x, y1, y2, nhan):
    s.o.append(f'<rect x="{x - 7}" y="{y1}" width="14" height="{y2 - y1}" fill="#fff" stroke="{C["bat"]}" stroke-width="2"/>')
    s.t(x + 13, (y1 + y2) / 2 + 4, nhan, 11.5, w=600, fill=C["bat"])
def dat(x, y):
    s.path(f"M{x} {y - 8}V{y}", C["gnd"], 1.5)
    for i, w_ in enumerate((10, 6, 2)):
        s.path(f"M{x - w_} {y + i * 4}H{x + w_}", C["gnd"], 1.5)
dien_tro(RX, PY0 + 100, PY0 + 135, "100 kΩ")
s.path(f"M{RX} {PY0 + 135}V{NODE}", C["bat"], 1.5)
s.dot(RX, NODE, C["bat"])
s.path(f"M300 {NODE}H{RX + 120}", C["bat"], 1.5); s.dot(RX + 60, NODE, C["bat"])
s.path(f"M{RX + 60} {NODE}V{NODE + 10}", C["bat"], 1.5)
dien_tro(RX + 60, NODE + 10, NODE + 38, "33 kΩ")
s.path(f"M{RX + 60} {NODE + 38}V{NODE + 48}", C["gnd"], 1.5); dat(RX + 60, NODE + 56)
cx = RX + 120
s.path(f"M{cx} {NODE}V{NODE + 24}", C["bat"], 1.5)
s.path(f"M{cx - 12} {NODE + 24}H{cx + 12}", C["bat"], 2.5); s.path(f"M{cx - 12} {NODE + 31}H{cx + 12}", C["bat"], 2.5)
s.t(cx + 18, NODE + 32, "tụ 100 nF", 11.5, w=600, fill=C["bat"])
s.path(f"M{cx} {NODE + 31}V{NODE + 48}", C["gnd"], 1.5); dat(cx, NODE + 56)
s.t(RX - 12, PY0 + 113, "Cụm đo pin", 12, "end", 600, C["bat"])
s.t(RX - 12, PY0 + 128, "hàn cạnh ESP32,", 10.5, "end", fill=C["dim"])
s.t(RX - 12, PY0 + 142, "bọc co nhiệt", 10.5, "end", fill=C["dim"])
# mạch sạc: B+ → P+, B− → P− của BMS (sạc qua BMS), trước công tắc → tắt máy vẫn sạc được
s.box(40, PY0 + 100, 140, 70, "Mạch sạc 2S", "Type-C 5 V\n→ 8.4 V 1.1 A")
s.pin(180, PY0 + 115, "B+", C["red"], "l"); s.pin(180, PY0 + 150, "B−", C["gnd"], "l")
s.pin(250, PY0 + 60, "P+", C["red"], "r"); s.pin(330, PY0 + 60, "P−", C["gnd"], "l")
s.path(f"M180 {PY0 + 115}H200V{PY0 + 78}H250V{PY0 + 60}", C["red"])
s.path(f"M180 {PY0 + 150}H210V{PY0 + 90}H330V{PY0 + 60}", C["gnd"])

# ---- ESP32 D1 mini ----
BX0, BX1 = 360, 600
XLO, XLI, XRI, XRO = 360, 404, 556, 600
ROW0, DY = 410, 32


def ry(r):
    return ROW0 + (r - 1) * DY


BY0, BY1 = ry(1) - 46, ry(10) + 40
LO = ["GND", "NC", "IO39", "IO35", "IO33", "IO34", "IO14", "NC", "IO9", "IO11"]
LI = ["RST", "IO36", "IO26", "IO18", "IO19", "IO23", "IO5", "3.3V", "IO13", "IO10"]
RI = ["TXD", "RXD", "IO22", "IO21", "IO17", "IO16", "GND", "VCC", "IO15", "IO7"]
RO = ["GND", "IO27", "IO25", "IO32", "IO12", "IO4", "IO0", "IO2", "IO8", "IO6"]
s.box(BX0, BY0, BX1 - BX0, BY1 - BY0, fill=C["fill"])
s.t((BX0 + BX1) / 2, BY0 - 26, "ESP32 D1 mini — nhìn mặt có chip", 13, "middle", 600)
s.t((BX0 + BX1) / 2, BY0 - 10, "ăng-ten ở trên", 11, "middle", fill=C["dim"])
s.t((BX0 + BX1) / 2, BY1 - 12, "cổng USB-C ở dưới", 11, "middle", fill=C["dim"])
for cx, w in [(XLO, "ngoài"), (XLI, "trong"), (XRI, "trong"), (XRO, "ngoài")]:
    s.t(cx, BY0 + 20, w, 10.5, "middle", fill=C["dim"])
used_li = {2: ("IO36 · đo pin", C["bat"]), 8: ("3.3V", C["v33"])}
used_ri = {3: ("SCL · IO22", C["scl"]), 4: ("SDA · IO21", C["sda"]), 5: ("OE · IO17", C["oe"]),
           6: ("INT · IO16", C["int_"]), 7: ("GND", C["gnd"]), 8: ("5V · VCC", C["v5"])}
for r in range(1, 11):
    y = ry(r)
    s.pin(XLO, y, LO[r - 1], C["off"], "l")
    lab, col = used_li.get(r, (LI[r - 1], C["off"]))
    s.pin(XLI, y, lab, col, "r")
    lab, col = used_ri.get(r, (RI[r - 1], C["off"]))
    s.pin(XRI, y, lab, col, "l")
    s.pin(XRO, y, RO[r - 1], C["off"], "r")

# ---- PCA9685 ----
PX0, PX1, PY = 860, 1150, 400
s.box(PX0, PY, PX1 - PX0, 262)
s.t(PX0 + 130, PY + 26, "PCA9685 16 kênh", 13, w=600)
s.t(PX0 + 130, PY + 44, "địa chỉ I2C 0x40", 11, fill=C["dim"])
s.o.append(f'<rect x="{PX0 + 150}" y="{PY - 11}" width="64" height="20" rx="4" fill="#fff" '
           f'stroke="{C["v5"]}" stroke-width="1.5"/>')
s.t(PX0 + 182, PY + 3, "V+  GND", 10.5, "middle", 600, C["v5"])
s.t(PX0 + 222, PY - 4, "cầu đấu", 10.5, fill=C["dim"])
s.t(PX0 + 130, PY + 84, "Tụ 1000 µF ≥ 10 V", 11.5, fill=C["v5"], w=600)
s.t(PX0 + 130, PY + 100, "có sẵn trên bo (1000 µF 10 V)", 11, fill=C["dim"])
s.t(PX0 + 130, PY + 150, "Kênh 0–11 → 12 servo", 11.5, w=600)
s.t(PX0 + 130, PY + 166, "kênh 0–3: hông chân 1–4", 11, fill=C["dim"])
s.t(PX0 + 130, PY + 181, "kênh 4–11: đùi, gối theo cặp", 11, fill=C["dim"])
s.t(PX0 + 130, PY + 196, "4–5 chân 1 · 6–7 chân 2", 11, fill=C["dim"])
s.t(PX0 + 130, PY + 211, "8–9 chân 3 · 10–11 chân 4", 11, fill=C["dim"])
s.t(PX0 + 130, PY + 230, "dây servo: nâu GND, đỏ V+,", 11, fill=C["dim"])
s.t(PX0 + 130, PY + 245, "cam là dây xung", 11, fill=C["dim"])
P = {}
for k, (n, c) in enumerate(zip(["GND", "OE", "SCL", "SDA", "VCC", "V+"],
                               [C["gnd"], C["oe"], C["scl"], C["sda"], C["v33"], C["off"]])):
    P[n] = PY + 50 + k * 30
    s.pin(PX0, P[n], n + (" — trống" if n == "V+" else ""), c, "r")

# ---- MPU6050 ----
MX0, MX1, MY = 860, 1150, 690
s.box(MX0, MY, MX1 - MX0, 260)
s.t(MX0 + 130, MY + 26, "MPU6050 (GY-521)", 13, w=600)
s.t(MX0 + 130, MY + 44, "địa chỉ I2C 0x68", 11, fill=C["dim"])
s.t(MX0 + 130, MY + 60, "(AD0 nối GND)", 11, fill=C["dim"])
M = {}
for k, (n, c) in enumerate(zip(["VCC", "GND", "SCL", "SDA", "XDA", "XCL", "AD0", "INT"],
                               [C["v33"], C["gnd"], C["scl"], C["sda"], C["off"], C["off"], C["gnd"], C["int_"]])):
    M[n] = MY + 34 + k * 28
    s.pin(MX0, M[n], n + (" — trống" if n in ("XDA", "XCL") else ""), c, "r")

# ---- dây: mỗi tín hiệu một thanh dọc, cách đều 16 px ----
BUS = dict(gnd=700, scl=716, sda=732, oe=748, int_=764, v33=780, v5=812)


def from_ri(r, x, color):
    """Từ cột phải-trong: nhích xuống nửa hàng để đi giữa 2 chân cột phải-ngoài."""
    y = ry(r)
    s.path(f"M{XRI} {y}H{XRI + 14}V{y + DY / 2}H{x}", color)
    s.dot(x, y + DY / 2, color)
    return y + DY / 2


def to_mod(x, ys, color):
    for y in ys:
        s.path(f"M{x} {y}H{PX0}", color); s.dot(x, y, color)


for net, r, mods in [("scl", 3, [P["SCL"], M["SCL"]]), ("sda", 4, [P["SDA"], M["SDA"]]),
                     ("oe", 5, [P["OE"]]), ("int_", 6, [M["INT"]])]:
    x = BUS[net]
    y0 = from_ri(r, x, C[net])
    s.path(f"M{x} {min(mods + [y0])}V{max(mods + [y0])}", C[net])
    to_mod(x, mods, C[net])

# GND chung
GY = 990
y0 = from_ri(7, BUS["gnd"], C["gnd"])
mods = [P["GND"], M["GND"], M["AD0"]]
s.path(f"M{BUS['gnd']} {min(mods + [y0])}V{GY}", C["gnd"])
to_mod(BUS["gnd"], mods, C["gnd"])
s.path(f"M60 {PY0 + 60}V{PY0 + 80}H24V{GY}H{BUS['gnd']}", C["gnd"])
s.dot(BUS["gnd"], GY, C["gnd"])
s.t(380, GY + 20, "GND chung: pin −, BMS P−, mạch sạc, XL4015, MP1584EN, PCA9685 (chân GND + cầu đấu), MPU6050, ESP32",
    11, "middle", fill=C["gnd"])

# 3.3V: từ cột trái-trong đi xuống giữa 2 cột bên trái, vòng dưới bo sang phải
yb = BY1 + 24
s.path(f"M{XLI} {ry(8)}H{XLI - 14}V{yb}H{BUS['v33']}V{P['VCC']}", C["v33"])
to_mod(BUS["v33"], [P["VCC"], M["VCC"]], C["v33"])

# 5V: hạ áp B → diode SS34 → chân VCC (phải-trong, hàng 8)
yd = PY0 + 130
s.path(f"M780 {yd}H792", C["v5"])
s.o.append(f'<path d="M792 {yd - 8}V{yd + 8}L806 {yd}Z" fill="#fff" stroke="{C["v5"]}" stroke-width="1.5"/>')
s.path(f"M806 {yd - 8}V{yd + 8}", C["v5"], 1.5)
s.t(788, yd - 14, "Diode SS34", 10.5, "start", fill=C["v5"])
s.path(f"M806 {yd}H{BUS['v5']}V{ry(8) + DY / 2}", C["v5"])
from_ri(8, BUS["v5"], C["v5"])
s.t(BUS["v5"] + 8, yd + 50, "≈ 4.7 V", 11, fill=C["v5"])
s.t(BUS["v5"] + 8, yd + 65, "→ chân VCC", 11, fill=C["v5"])

# 5 V servo: XL4015 → cầu đấu PCA9685
s.path(f"M780 {YL}H1170V{PY - 40}H{PX0 + 166}V{PY - 11}", C["v5"], 2.5)
s.t(1162, YL + 50, "5 V", 11, "end", fill=C["v5"])
s.t(1162, YL + 65, "cho servo", 11, "end", fill=C["v5"])
# cực − cầu đấu (GND servo, từ XL4015 OUT−) → GND chung
s.path(f"M{PX0 + 198} {PY - 11}V{PY - 26}H1190V{GY}H{BUS['gnd']}", C["gnd"], 2.5)
s.t(1184, PY + 276, "GND servo (XL4015 OUT−)", 10.5, "end", fill=C["gnd"])

# đo pin: phân áp → IO36 (trái-trong, hàng 2), đi giữa 2 chân cột trái-ngoài
yp = ry(2) + DY / 2
s.path(f"M300 {NODE}V{yp}H{XLI - 14}V{ry(2)}H{XLI}", C["bat"])
s.t(292, NODE + 60, "≤ 2.1 V", 11, "end", fill=C["bat"])

# chú thích
s.box(40, 800, 280, 150, "Chú thích")
s.t(52, 846, "● chân có màu: đang dùng", 11)
s.t(52, 864, "○ chân xám: để trống", 11, fill=C["dim"])
s.t(52, 882, "Chấm đặc trên dây: điểm nối", 11)
s.t(52, 900, "Đỏ đậm: nguồn servo 5 V (XL4015)", 11, fill=C["v5"])
s.t(52, 918, "IO6–IO11: nối flash, cấm dùng", 11, fill=C["dim"])
s.t(52, 936, "IO0/2/5/12/15: chân khởi động, tránh", 11, fill=C["dim"])
s.save("so-do-mach.svg", W, H)

# =====================================================================================
# 2. Sơ đồ khối
# =====================================================================================
k = Svg()
KW, KH = 1000, 560
k.t(40, 34, "Robot nhện — sơ đồ khối", 16, w=600)
k.t(40, 56, "Đỏ: đường điện · Xanh: đường tín hiệu. Chi tiết từng chân xem so-do-mach.svg", 12, fill=C["dim"])
k.box(40, 100, 150, 70, "Pin 2S 18650", "7.4 V", center=True)
k.box(240, 100, 150, 70, "BMS 2S + KCD1-110", "bảo vệ pin", center=True)
k.box(240, 196, 150, 50, "Mạch sạc 2S Type-C", "5 V → 8.4 V", center=True)
k.arrow(315, 196, 315, 172, C["red"], "sạc", 18, 4)
k.box(470, 90, 170, 70, "XL4015 5A · 5.0 V", "chỉ nuôi servo", center=True)
k.box(470, 200, 170, 70, "MP1584EN · 5.1 V", "chỉ nuôi ESP32", center=True)
k.box(720, 90, 230, 70, "PCA9685", "người truyền lệnh: 16 kênh xung", center=True, fill=C["fill"])
k.box(720, 210, 230, 70, "12 servo SG90", "cơ bắp: 3 servo × 4 chân", center=True)
k.box(400, 360, 230, 80, "ESP32 D1 mini", "bộ não: tính bước đi, Wi-Fi", center=True, fill=C["fill"])
k.box(720, 360, 230, 80, "MPU6050", "tai trong: đo độ nghiêng", center=True)
k.box(40, 360, 230, 80, "Điện thoại / tay cầm", "gửi lệnh đi, xem pin", center=True)
k.box(40, 230, 150, 70, "Phân áp", "đo mức pin", center=True)
cols = [C["red"], C["oe"], C["v33"], C["bat"]]
k.arrow(190, 135, 238, 135, C["red"])
k.path("M390 135H430V112H468", C["red"]); k.path("M430 135V235H468", C["red"])
k.arrow(466, 112, 468, 112, C["red"]); k.arrow(466, 235, 468, 235, C["red"])
k.arrow(640, 112, 718, 112, C["red"], "5 V")
k.arrow(555, 270, 555, 358, C["red"], "5 V", 22, 4)
k.arrow(835, 160, 835, 208, C["oe"], "xung", 24, 4)
k.arrow(630, 385, 718, 385, C["oe"], "I2C", 22, -8)
k.path("M680 385V145H716", C["oe"]); k.arrow(714, 145, 718, 145, C["oe"]); k.dot(680, 385, C["oe"])
k.t(688, 300, "I2C", 11, fill=C["oe"])
k.arrow(400, 400, 272, 400, C["oe"], "Wi-Fi (2 chiều)", 0, -8)
k.path("M190 265H350V375H396", C["bat"]); k.arrow(396, 375, 398, 375, C["bat"])
k.arrow(115, 170, 115, 228, C["bat"])
k.t(270, 284, "mức pin", 11, "middle", fill=C["bat"])
k.box(40, 470, 910, 60)
k.t(56, 496, "Vì sao 2 mạch nguồn riêng: servo hút điện mạnh làm sụt áp chốc lát. Tách riêng thì ESP32 không bị khởi động lại.", 12)
k.t(56, 516, "Vì sao cần PCA9685: ESP32 chỉ cần 2 dây I2C để ra lệnh cho cả 12 servo, PCA9685 tự lo phần tạo xung.", 12)
k.save("so-do-khoi.svg", KW, KH, cols)

# =====================================================================================
# 3. Sơ đồ đi dây nguồn (từng sợi, tên chân in trên bo)
# =====================================================================================
n = Svg()
NW, NH = 1320, 520
n.t(40, 34, "Robot nhện — đi dây nguồn (số trong vòng tròn = số dây trong bảng ở docs/mach.md)", 16, w=600)
n.t(40, 56, "Tên chân ghi theo nhãn in trên bo. Đỏ: dương · Xám: âm/GND · Vàng: dây cân bằng giữa 2 cell", 12, fill=C["dim"])
YEL = "#bf8700"


def gnd(x, y):
    n.path(f"M{x} {y}V{y + 12}M{x - 8} {y + 12}H{x + 8}M{x - 5} {y + 16}H{x + 5}M{x - 2} {y + 20}H{x + 2}", C["gnd"])


def so(x, y, k):
    n.o.append(f'<circle cx="{x}" cy="{y}" r="9" fill="#fff" stroke="{C["txt"]}" stroke-width="1.2"/>')
    n.t(x, y + 4, str(k), 11, "middle", 700)


def pad(x, y, lab, side, col):
    n.o.append(f'<circle cx="{x}" cy="{y}" r="4.5" fill="#fff" stroke="{col}" stroke-width="2"/>')
    n.t(x + (10 if side == "r" else -10), y + 4, lab, 11.5, "start" if side == "r" else "end", 600, col)


# hộp pin 2 × 18650
n.box(40, 100, 170, 180, "Hộp pin 2 × 18650", "nối tiếp: 7.4 V\nhộp chỉ có 2 dây;\ndây giữa tự hàn")
n.t(52, 185, "vào lá đồng nối", 11, fill=C["dim"]); n.t(52, 200, "giữa 2 pin", 11, fill=C["dim"]); n.t(52, 228, "nằm trên sàn pin", 11, fill=C["dim"])
pad(210, 130, "− pin 1", "l", C["gnd"]); pad(210, 190, "giữa", "l", YEL); pad(210, 250, "+ pin 2", "l", C["red"])
# BMS
n.box(340, 100, 160, 180, None)
n.t(420, 210, "BMS 2S 20A", 13, "middle", 600); n.t(420, 228, "HX-2S-JH20", 11, "middle", fill=C["dim"])
n.t(420, 244, "dán trên nắp hộp pin", 11, "middle", fill=C["dim"])
pad(340, 130, "B−", "r", C["gnd"]); pad(340, 190, "BM", "r", YEL); pad(340, 250, "B+", "r", C["red"])
pad(500, 150, "P+", "l", C["red"]); pad(500, 230, "P−", "l", C["gnd"])
n.path("M210 130H340", C["gnd"]); n.path("M210 190H340", YEL); n.path("M210 250H340", C["red"])
so(275, 130, 1); so(275, 190, 2); so(275, 250, 3)
# mạch sạc
n.box(580, 330, 170, 80, None)
n.t(665, 368, "Mạch sạc 2S Type-C", 13, "middle", 600); n.t(665, 386, "trong thân, phía sau", 11, "middle", fill=C["dim"])
pad(580, 360, "B−", "r", C["gnd"]); pad(660, 330, "B+", "r", C["red"])
n.t(665, 432, "▲ cổng USB-C ló qua lỗ thành sau thân", 11, "middle", fill=C["dim"])
n.path("M500 230H540V360H580", C["gnd"]); n.dot(540, 230, C["gnd"]); so(560, 360, 5)
n.path("M660 330V150", C["red"]); n.dot(660, 150, C["red"]); so(660, 280, 4)
gnd(540, 410); n.path("M540 360V410", C["gnd"]); n.t(528, 445, "GND chung", 11, "end", fill=C["gnd"])
# công tắc
n.box(720, 120, 100, 60, "KCD1-110 6A", "bập bênh")
pad(720, 150, "", "l", C["red"]); pad(820, 150, "", "r", C["red"])
n.path("M500 150H720", C["red"]); so(600, 150, 6)
# 2 mạch hạ áp
for y0, ten, sub, k_in, k_out, ra, nh in ((60, "XL4015 5A", "chỉnh 5.0 V · trên sàn pin", 8, 10, "→ cầu đấu V+ PCA9685", ("IN+", "IN−", "OUT+", "OUT−")),
                                       (220, "MP1584EN", "chỉnh 5.1 V · nắp hộp pin", 9, 11, "→ chân VCC ESP32", ("IN+", "IN−", "OUT+", "OUT−"))):
    yp, ym = y0 + 25, y0 + 75
    n.box(920, y0, 170, 100, None)
    n.t(1005, y0 + 48, ten, 13, "middle", 600); n.t(1005, y0 + 66, sub, 11, "middle", fill=C["dim"])
    pad(920, yp, nh[0], "r", C["red"]); pad(920, ym, nh[1], "r", C["gnd"])
    pad(1090, yp, nh[2], "l", C["red"]); pad(1090, ym, nh[3], "l", C["gnd"])
    n.path(f"M920 {ym}H900", C["gnd"]); gnd(900, ym); n.path(f"M1090 {ym}H1110", C["gnd"]); gnd(1110, ym)
    n.path(f"M1090 {yp}H1300", C["red"]); so(1125, yp, k_out); n.t(1180, yp - 10, ra, 11, fill=C["red"])
    so(895, yp, k_in)
n.path("M820 150H870V85H920", C["red"]); n.path("M870 150V245H920", C["red"]); n.dot(870, 150, C["red"]); so(845, 150, 7)
n.o.append('<path d="M1150 238V252L1162 245Z" fill="#fff" stroke="#d63a3a" stroke-width="1.5"/>'
           '<path d="M1162 238V252" stroke="#d63a3a" stroke-width="2"/>')
n.t(1156, 266, "Diode SS34", 10.5, "middle", fill=C["red"])
n.t(920, 352, "⏚ = nối về P− (GND chung)", 11, fill=C["gnd"])
n.box(40, 460, 1240, 44)
n.t(56, 487, "Sạc: tắt công tắc, cắm USB-C. Đèn CR = đang sạc, OK = đầy. Dây 4 và 5 nối vào P+/P− (không vào B+/B−); "
             "nếu BMS có chân C− thì dây 5 vào C−.", 12)
n.save("so-do-nguon.svg", NW, NH)
