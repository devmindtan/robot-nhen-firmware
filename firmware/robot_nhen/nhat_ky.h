// Nhật ký: in ra Serial, giữ 80 dòng gần nhất, đẩy lên web qua WebSocket.
// thanh(): thanh tiến trình chữ, ví dụ [██████░░░░]  60%
#pragma once
#include <Arduino.h>

#define NK_SO_DONG 80
String nkDong[NK_SO_DONG];
int nkDau = 0, nkSo = 0;
void (*nkGuiWeb)(const String &) = nullptr;   // robot_nhen.ino gán khi WebSocket sẵn sàng

String thoiGian() {
  uint32_t ms = millis();
  char b[16]; snprintf(b, sizeof b, "%3lu.%03lu", ms / 1000, ms % 1000);
  return b;
}

String thanh(int pt, int rong = 20) {
  pt = constrain(pt, 0, 100);
  int day = pt * rong / 100;
  String s = "[";
  for (int i = 0; i < rong; i++) s += i < day ? "█" : "░";
  char b[8]; snprintf(b, sizeof b, "] %3d%%", pt);
  return s + b;
}

// muc: 'i' thông tin, 'o' ổn, 'c' cảnh báo, 'l' lỗi, 'b' bước (tiêu đề)
void nk(char muc, const char *fmt, ...) {
  char b[200];
  va_list a; va_start(a, fmt); vsnprintf(b, sizeof b, fmt, a); va_end(a);
  const char *dau = muc == 'o' ? "✔ " : muc == 'c' ? "⚠ " : muc == 'l' ? "✘ " : muc == 'b' ? "▶ " : "  ";
  String dong = thoiGian() + "  " + dau + b;
  Serial.println(dong);
  nkDong[(nkDau + nkSo) % NK_SO_DONG] = String(muc) + dong;
  if (nkSo < NK_SO_DONG) nkSo++; else nkDau = (nkDau + 1) % NK_SO_DONG;
  if (nkGuiWeb) nkGuiWeb(String(muc) + dong);
}

// Dòng tiến trình trên Serial: vẽ lại tại chỗ bằng \r, xong thì xuống dòng.
void tienTrinh(const char *viec, int pt, const char *them = "") {
  Serial.printf("\r          %-26s %s %s   ", viec, thanh(pt).c_str(), them);
  if (pt >= 100) Serial.println();
}
