// Cấu hình phần cứng robot nhện — ESP32 D1 mini (WROOM-32). Xem docs/mach.md.
#pragma once

// I2C (PCA9685 0x40, MPU6050 0x68)
#define CHAN_SDA 21
#define CHAN_SCL 22
#define DIA_CHI_PCA 0x40

#define CHAN_OE 17          // PCA9685 OE: HIGH = tắt hết xung, LOW = bật
#define CHAN_PIN 36         // SVP: giữa cầu chia 100k/33k
#define HE_SO_PIN (133.0f / 33.0f)   // V pin = V đo × 4.03

// Xung SG90
#define US_MIN 500          // 0°
#define US_MAX 2400         // 180°

#define SO_CHAN 4
#define SO_KHOP 3           // hông (xoay), đùi (nâng), gối (gập)
#define SO_SERVO (SO_CHAN * SO_KHOP)   // kênh 0–11: chân 1 = 0–2, chân 2 = 3–5, …

#define TEN_MAY "robot-nhen"         // http://robot-nhen.local, OTA hostname
#define MAT_KHAU_OTA "nhen123"
