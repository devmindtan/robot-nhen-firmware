// Robot nhện — firmware bước 1: điều khiển 12 servo qua PCA9685, trang web thử servo thời gian thực.
// Bo: ESP32 D1 mini (WROOM-32). Mạch: docs/mach.md. Cách dùng: firmware/README.md.
//
// Góc "logic" 0–180° của mỗi khớp được đổi ra góc servo thật: 90 + chiều × (góc − 90) + trim.
// Trim, chiều, giới hạn và tư thế đứng lưu trong flash (Preferences), khởi động lại vẫn còn.
// Lệnh từ web đi qua WebSocket (cổng 81) nên servo theo tay gần như tức thời.
#include <WiFi.h>
#include <WebServer.h>
#include <WebSocketsServer.h>
#include <ESPmDNS.h>
#include <ArduinoOTA.h>
#include <Update.h>
#include <Preferences.h>
#include <Wire.h>
#include "cau_hinh.h"
#include "wifi_secrets.h"   // HOME_WIFI_SSID, HOME_WIFI_PASS — không đưa lên git
#include "nhat_ky.h"
#include "trang_web.h"

struct Khop {
  int8_t trim = 0;      // bù lệch lắp ráp, độ
  bool dao = false;     // đảo chiều quay
  uint8_t mn = 30, mx = 150;   // giới hạn góc logic
  uint8_t dung = 90;    // góc trong tư thế đứng
};
Khop khop[SO_SERVO];
float goc[SO_SERVO];      // góc logic hiện tại
float dich[SO_SERVO];     // góc đích khi chạy mượt (tư thế đứng)
bool tha[SO_SERVO];       // đang thả lỏng (không xung)
uint16_t demLenh[SO_SERVO], daVe[SO_SERVO];   // số lệnh góc nhận từ web chưa ghi nhật ký
uint32_t tCuoi[SO_SERVO]; bool dangVe = false;
uint32_t i2cLoi = 0, i2cLoiDaBao = 0;   // số lần ghi PCA9685 thất bại
bool coPCA = false, batXung = false;
float vPin = 0, mvPin = 0;
// kiểm tra mạch
uint8_t i2c[16]; int soI2C = 0;          // địa chỉ I2C tìm thấy
bool coMPU = false; int16_t mpu[7];      // ax ay az nhiệt gx gy gz (thô)
uint8_t mpuId = 0;

WebServer web(80);
WebSocketsServer ws(81);
Preferences bo;

// ---------- PCA9685 ----------
void ghi(uint8_t reg, uint8_t v) {
  Wire.beginTransmission(DIA_CHI_PCA); Wire.write(reg); Wire.write(v); Wire.endTransmission();
}
bool khoiTaoPCA() {
  Wire.beginTransmission(DIA_CHI_PCA);
  if (Wire.endTransmission() != 0) return false;
  ghi(0x00, 0x10); ghi(0xFE, 121);   // ngủ, prescale 121 → 50 Hz
  ghi(0x00, 0x20); delay(5);         // thức, tự tăng địa chỉ
  ghi(0x00, 0xA0); ghi(0x01, 0x04);  // restart, totem-pole
  return true;
}
void xung(int k, int on, int off) {
  Wire.beginTransmission(DIA_CHI_PCA);
  Wire.write(0x06 + 4 * k);
  Wire.write(on & 0xFF); Wire.write(on >> 8); Wire.write(off & 0xFF); Wire.write(off >> 8);
  i2cLoi += Wire.endTransmission() != 0;
}
int usCua(int k) {   // xung µs của khớp k theo góc logic, trim, chiều
  float g = constrain(90 + (khop[k].dao ? -1 : 1) * (goc[k] - 90) + khop[k].trim, 0, 180);
  return US_MIN + (US_MAX - US_MIN) * g / 180;
}
void xuat(int k) {
  if (!coPCA) return;
  if (tha[k]) { xung(KENH(k), 0, 0x1000); return; }
  xung(KENH(k), 0, (long)usCua(k) * 4096 / 20000);
}
void datGoc(int k, float g) {
  goc[k] = dich[k] = constrain(g, khop[k].mn, khop[k].mx);
  tha[k] = false; xuat(k);
}
void datOE(bool bat) { batXung = bat; digitalWrite(CHAN_OE, bat ? LOW : HIGH); }

// ---------- kiểm tra mạch ----------
void quetI2C(bool coThanh) {
  soI2C = 0;
  for (uint8_t a = 1; a < 127; a++) {
    Wire.beginTransmission(a);
    if (Wire.endTransmission() == 0 && soI2C < 16) i2c[soI2C++] = a;
    if (coThanh && (a % 6 == 0 || a == 126)) { char b[24]; snprintf(b, sizeof b, "thấy %d thiết bị", soI2C); tienTrinh("Quét I2C 0x01–0x7E", a * 100 / 126, b); }
  }
  String ds;
  for (int i = 0; i < soI2C; i++) { char b[8]; snprintf(b, sizeof b, " 0x%02X", i2c[i]); ds += b; }
  if (soI2C) nk('o', "I2C: %d thiết bị:%s", soI2C, ds.c_str());
  else nk('l', "I2C: không thấy thiết bị nào — kiểm tra SDA=IO%d, SCL=IO%d, VCC 3.3V, GND", CHAN_SDA, CHAN_SCL);
}
bool khoiTaoMPU() {
  mpuId = 0;
  Wire.beginTransmission(0x68); if (Wire.endTransmission() != 0) return false;   // không trả lời địa chỉ: chưa nối
  Wire.beginTransmission(0x68); Wire.write(0x75); Wire.endTransmission(false);
  if (Wire.requestFrom(0x68, 1) != 1) return false;
  mpuId = Wire.read();
  Wire.beginTransmission(0x68); Wire.write(0x6B); Wire.write(0); Wire.endTransmission();   // đánh thức
  return true;
}
void docMPU() {
  if (!coMPU) return;
  Wire.beginTransmission(0x68); Wire.write(0x3B);
  if (Wire.endTransmission(false) != 0) { coMPU = false; nk('l', "MPU6050 mất kết nối"); return; }
  Wire.requestFrom(0x68, 14);
  for (int i = 0; i < 7 && Wire.available() >= 2; i++) mpu[i] = (Wire.read() << 8) | Wire.read();
}
void docPin() {
  uint32_t t = 0; for (int i = 0; i < 16; i++) t += analogReadMilliVolts(CHAN_PIN);
  mvPin = t / 16.0f; vPin = mvPin / 1000.0f * HE_SO_PIN;
}

// ---------- lưu ----------
void docCauHinh() {
  bo.begin("nhen", true);
  if (bo.getBytesLength("khop") == sizeof(khop)) bo.getBytes("khop", khop, sizeof(khop));
  bo.end();
}
void luuCauHinh() { bo.begin("nhen", false); bo.putBytes("khop", khop, sizeof(khop)); bo.end(); }

// ---------- gửi trạng thái ----------
String trangThai() {
  String s = "{\"pca\":" + String(coPCA) + ",\"oe\":" + String(batXung) + ",\"pin\":" + String(vPin, 2) + ",\"k\":[";
  for (int k = 0; k < SO_SERVO; k++) {
    const Khop &c = khop[k];
    s += String(k ? "," : "") + "[" + String((int)lround(goc[k])) + "," + c.trim + "," + c.dao + "," + c.mn + "," + c.mx +
         "," + c.dung + "," + tha[k] + "]";
  }
  s += "],\"kt\":{\"rssi\":" + String(WiFi.RSSI()) + ",\"ip\":\"" + WiFi.localIP().toString() + "\",\"heap\":" + ESP.getFreeHeap() +
       ",\"up\":" + millis() / 1000 + ",\"mv\":" + String(mvPin, 0) + ",\"mpu\":" + String(coMPU) + ",\"id\":" + mpuId + ",\"i2c\":[";
  for (int i = 0; i < soI2C; i++) s += String(i ? "," : "") + i2c[i];
  s += "],\"m\":[";
  for (int i = 0; i < 7; i++) s += String(i ? "," : "") + mpu[i];
  return s + "]}}";
}
void guiTatCa() { String s = trangThai(); ws.broadcastTXT(s); }

// ---------- lệnh WebSocket ----------
// g k v     đặt góc            t k v   trim         d k 0|1  đảo chiều
// l k a b   giới hạn           x k     thả lỏng (k = -1: tất cả)
// o 0|1     bật/tắt xung (OE)  s       về tư thế đứng (mượt)
// S         lưu góc hiện tại làm tư thế đứng      c       về 90° tất cả (mượt)
void xuLy(uint8_t ai, char *m) {
  int k = -1, a = 0, b = 0;
  char lenh = m[0];
  sscanf(m + 1, "%d %d %d", &k, &a, &b);
  bool hopLe = k >= 0 && k < SO_SERVO;
  switch (lenh) {
    case 'g': if (hopLe) { if (!batXung) { datOE(true); nk('i', "Servo bật (OE) vì có lệnh góc"); } datGoc(k, a); demLenh[k]++; tCuoi[k] = millis();
                 char b[24]; int n = snprintf(b, sizeof b, "a %d %d %d", k, (int)lround(goc[k]), usCua(k)); ws.sendTXT(ai, b, n); } return;   // báo nhận ngay từng lệnh
    case 't': if (hopLe) { khop[k].trim = constrain(a, -45, 45); xuat(k); luuCauHinh(); nk('i', "Kênh %d trim %+d°", KENH(k), khop[k].trim); } break;
    case 'd': if (hopLe) { khop[k].dao = a; xuat(k); luuCauHinh(); } break;
    case 'l': if (hopLe) { khop[k].mn = constrain(a, 0, 180); khop[k].mx = constrain(b, khop[k].mn, 180);
                datGoc(k, goc[k]); luuCauHinh(); nk('i', "Kênh %d giới hạn %d–%d°", KENH(k), khop[k].mn, khop[k].mx); } break;
    case 'x': if (k < 0) nk('i', "Thả lỏng tất cả servo");
              for (int i = 0; i < SO_SERVO; i++) if (k < 0 || i == k) { tha[i] = true; xuat(i); } break;
    case 'o': datOE(k); nk('i', "Servo %s (OE)", k ? "bật" : "tắt"); break;
    case 's': for (int i = 0; i < SO_SERVO; i++) { dich[i] = constrain(khop[i].dung, khop[i].mn, khop[i].mx); tha[i] = false; }
              datOE(true); nk('i', "Về tư thế đứng"); break;
    case 'c': for (int i = 0; i < SO_SERVO; i++) { dich[i] = constrain(90, khop[i].mn, khop[i].mx); tha[i] = false; }
              datOE(true); break;
    case 'r': nk('b', "Quét lại I2C (từ web)"); quetI2C(false); coPCA = khoiTaoPCA(); coMPU = khoiTaoMPU(); break;
    case 'R': nk('c', "Khởi động lại (từ web)"); delay(200); ESP.restart(); break;
    case 'e': datOE(k); nk('i', "Thử chân OE (IO%d): %s", CHAN_OE, k ? "LOW = bật xung" : "HIGH = tắt xung"); break;
    case 'S': for (int i = 0; i < SO_SERVO; i++) khop[i].dung = lround(goc[i]); luuCauHinh(); nk('o', "Đã lưu tư thế đứng"); break;
  }
  guiTatCa();
}

void suKien(uint8_t ai, WStype_t t, uint8_t *p, size_t n) {
  if (t == WStype_CONNECTED) {
    String s = trangThai(); ws.sendTXT(ai, s);
    for (int i = 0; i < nkSo; i++) { String d = "L" + nkDong[(nkDau + i) % NK_SO_DONG]; ws.sendTXT(ai, d); }
  }
  else if (t == WStype_TEXT) { p[n] = 0; xuLy(ai, (char *)p); }
}

// ---------- khởi động ----------
void setup() {
  pinMode(CHAN_OE, OUTPUT); datOE(false);   // tắt xung trước: servo không giật lúc bật máy
  Serial.begin(115200); delay(300);
  Serial.println("\n══════════════════════════════════════════════════════════════");
  Serial.println("  ROBOT NHỆN · khởi động · ESP32 D1 mini");
  Serial.println("══════════════════════════════════════════════════════════════");
  nk('i', "Chip %s rev v%d.%d, %d MHz, flash %u KB, RAM trống %u B", ESP.getChipModel(), ESP.getChipRevision() / 100, ESP.getChipRevision() % 100,
     ESP.getCpuFreqMHz(), ESP.getFlashChipSize() / 1024, ESP.getFreeHeap());
  int buoc = 0; const int TONG = 6;
  #define BUOC(ten) nk('b', "[%d/%d] %s   %s", ++buoc, TONG, ten, thanh(buoc * 100 / TONG, 12).c_str())

  BUOC("Cấu hình đã lưu");
  docCauHinh();
  for (int k = 0; k < SO_SERVO; k++) { goc[k] = dich[k] = constrain(khop[k].dung, khop[k].mn, khop[k].mx); tha[k] = false; }
  nk('o', "Đọc trim/giới hạn/tư thế đứng của %d khớp", SO_SERVO);
  nk('o', "OE (IO%d) = HIGH: servo chưa có xung", CHAN_OE);

  BUOC("I2C");
  Wire.begin(CHAN_SDA, CHAN_SCL, 400000);
  quetI2C(true);

  BUOC("PCA9685 (0x40)");
  coPCA = khoiTaoPCA();
  if (coPCA) { for (int k = 0; k < SO_SERVO; k++) xuat(k); nk('o', "PCA9685 sẵn sàng, 50 Hz, đã nạp góc đứng"); }
  else nk('l', "Không thấy PCA9685 ở 0x40 (chưa nối thì bỏ qua)");

  BUOC("MPU6050 (0x68)");
  coMPU = khoiTaoMPU();
  if (coMPU) { delay(20); docMPU(); nk('o', "MPU6050 WHO_AM_I = 0x%02X%s", mpuId, mpuId == 0x68 ? "" : " (khác 0x68: có thể là MPU6500/clone)"); }
  else nk('c', "Không thấy MPU6050 ở 0x68 (chưa nối thì bỏ qua)");

  BUOC("Đo pin (IO36)");
  analogSetPinAttenuation(CHAN_PIN, ADC_11db);
  docPin();
  if (vPin < 1) nk('c', "Pin: %.0f mV ở IO36 → chưa nối cầu chia hoặc chưa bật công tắc", mvPin);
  else nk(vPin < 6.6 ? 'c' : 'o', "Pin: %.2f V (IO36 = %.0f mV)%s", vPin, mvPin, vPin < 6.6 ? " — yếu, cần sạc" : "");

  BUOC("Wi-Fi");
  WiFi.mode(WIFI_STA);
  WiFi.setSleep(false);   // bớt trễ Wi-Fi
  WiFi.setHostname(TEN_MAY);
  WiFi.begin(HOME_WIFI_SSID, HOME_WIFI_PASS);
  const uint32_t CHO = 15000; uint32_t t0 = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - t0 < CHO) {
    char b[24]; snprintf(b, sizeof b, "%.1f / %.0f s", (millis() - t0) / 1000.0, CHO / 1000.0);
    tienTrinh("Kết nối " HOME_WIFI_SSID, (millis() - t0) * 100 / CHO, b); delay(200);
  }
  if (WiFi.status() == WL_CONNECTED) {
    tienTrinh("Kết nối " HOME_WIFI_SSID, 100, "xong");
    nk('o', "Wi-Fi: IP %s, sóng %d dBm, sau %.1f s", WiFi.localIP().toString().c_str(), WiFi.RSSI(), (millis() - t0) / 1000.0);
  } else { Serial.println(); nk('l', "Wi-Fi: không vào được sau %u s — vẫn thử tiếp ở nền", CHO / 1000); }
  MDNS.begin(TEN_MAY);

  web.on("/", [] { web.send_P(200, "text/html; charset=utf-8", TRANG); });
  web.on("/trangthai", [] { web.send(200, "application/json", trangThai()); });
  // nạp firmware qua web: make webota IP=...
  web.on("/capnhat", HTTP_POST, [] {
    web.send(200, "text/plain", Update.hasError() ? "LOI" : "OK, khoi dong lai");
    delay(300); if (!Update.hasError()) ESP.restart();
  }, [] {
    HTTPUpload &u = web.upload();
    if (u.status == UPLOAD_FILE_START) { datOE(false); Update.begin(UPDATE_SIZE_UNKNOWN); }
    else if (u.status == UPLOAD_FILE_WRITE) Update.write(u.buf, u.currentSize);
    else if (u.status == UPLOAD_FILE_END) Update.end(true);
  });
  web.begin();
  ws.begin(); ws.onEvent(suKien);
  ArduinoOTA.setHostname(TEN_MAY); ArduinoOTA.setPassword(MAT_KHAU_OTA);
  ArduinoOTA.onStart([] { datOE(false); });
  ArduinoOTA.begin();
  nkGuiWeb = [](const String &d) { String m = "L" + d; ws.broadcastTXT(m); };
  Serial.println("──────────────────────────────────────────────────────────────");
  nk('b', "Xong. Mở http://%s.local hoặc http://%s", TEN_MAY, WiFi.localIP().toString().c_str());
  Serial.printf("  Tóm tắt: I2C %d thiết bị · PCA9685 %s · MPU6050 %s · Pin %s · Wi-Fi %s\n", soI2C, coPCA ? "✔" : "✘",
                coMPU ? "✔" : "✘", vPin > 1 ? "✔" : "✘", WiFi.isConnected() ? "✔" : "✘");
  Serial.println("──────────────────────────────────────────────────────────────");
}

void loop() {
  web.handleClient(); ws.loop(); ArduinoOTA.handle();
  static uint32_t tMuot = 0, tPin = 0, tPCA = 0;
  uint32_t now = millis();
  if (now - tMuot >= 15) {   // chạy mượt tới góc đích, 2°/15 ms ≈ 130°/s
    tMuot = now;
    for (int k = 0; k < SO_SERVO; k++) if (fabsf(dich[k] - goc[k]) > 0.01f) {
      float d = constrain(dich[k] - goc[k], -2.0f, 2.0f); goc[k] += d; xuat(k);
      if (fabsf(dich[k] - goc[k]) < 0.01f) tPin = 0;   // xong: gửi trạng thái sớm
    }
  }
  static uint32_t tLenh = 0;
  if (now - tLenh >= 100) {   // lệnh góc: Serial vẽ lại tại chỗ 1 dòng; dừng tay 0.5 s thì ghi 1 dòng kết quả vào nhật ký
    tLenh = now;
    static const char *TEN[] = {"hông", "đùi ", "gối "};
    for (int k = 0; k < SO_SERVO; k++) {
      if (demLenh[k] != daVe[k]) {
        daVe[k] = demLenh[k]; int g = lround(goc[k]);
        Serial.printf("\r          C%d %s k%-2d %s %3d°  %4dµs  ×%-4d   ", k / 3 + 1, TEN[k % 3], KENH(k),
                      thanh(g * 100 / 180, 12).substring(0, 38).c_str(), g, usCua(k), demLenh[k]);
        dangVe = true;
      } else if (demLenh[k] && now - tCuoi[k] > 500) {
        if (dangVe) { Serial.print("\r"); dangVe = false; }
        int g = lround(goc[k]);
        nk(coPCA && batXung ? 'o' : 'c', "C%d %s k%-2d %s %3d°  %4dµs  ×%-3d%s", k / 3 + 1, TEN[k % 3], KENH(k),
           thanh(g * 100 / 180, 12).substring(0, 38).c_str(), g, usCua(k), demLenh[k],
           !coPCA ? " chưa có PCA" : !batXung ? " OE tắt" : "");
        demLenh[k] = daVe[k] = 0;
      }
    }
    if (i2cLoi != i2cLoiDaBao) { nk('l', "Ghi PCA9685 lỗi %u lần (dây I2C lỏng?)", i2cLoi - i2cLoiDaBao); i2cLoiDaBao = i2cLoi; }
  }
  if (now - tPin >= 500) {   // số liệu kiểm tra 2 lần/giây
    tPin = now;
    docPin(); docMPU();
    guiTatCa();
    static bool coWifi = true, pinYeu = false;
    if (WiFi.isConnected() != coWifi) { coWifi = WiFi.isConnected(); nk(coWifi ? 'o' : 'l', coWifi ? "Wi-Fi nối lại" : "Wi-Fi mất kết nối"); }
    // pin: chỉ báo khi số đo ổn định 2 s (chân để hở thì nhảy lung tung, không báo), có trễ 6.6 / 6.8 V
    static float vTruoc = 0; static int on = 0;
    on = fabsf(vPin - vTruoc) < 0.15f ? on + 1 : 0; vTruoc = vPin;
    if (on >= 4 && vPin > 5) {
      bool yeu = pinYeu ? vPin < 6.8 : vPin < 6.6;
      if (yeu != pinYeu) { pinYeu = yeu; nk(yeu ? 'c' : 'o', "Pin %s %.2f V %s", thanh((vPin - 6) * 100 / 2.4, 10).c_str(), vPin, yeu ? "yếu, cần sạc" : "ổn"); }
    }
  }
  if (!coPCA && now - tPCA > 2000) { tPCA = now; if ((coPCA = khoiTaoPCA())) { nk('o', "Đã thấy PCA9685"); for (int k = 0; k < SO_SERVO; k++) xuat(k); } }
}
