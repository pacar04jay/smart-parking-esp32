# Smart Parking System - ESP32

Sistem parkir otomatis berbasis ESP32 dengan monitoring real-time via Blynk IoT.

---

## Deskripsi

Proyek ini merupakan sistem parkir cerdas yang mampu mendeteksi kendaraan secara otomatis, membuka dan menutup palang pintu, serta memantau kapasitas parkir secara real-time melalui aplikasi Blynk. Sistem dirancang agar tetap berjalan meskipun koneksi WiFi tidak stabil.

---

## Fitur

- Deteksi kendaraan otomatis menggunakan sensor ultrasonik HC-SR04
- Palang pintu otomatis menggunakan servo motor
- Counter kendaraan yang masuk secara real-time
- Monitoring jarak, jumlah kendaraan, dan slot tersisa via Blynk
- Notifikasi Blynk event setiap kendaraan masuk
- Status parkir: Menunggu Kendaraan, Silahkan Masuk, atau Parkir Penuh
- LED indikator status palang
- Kapasitas maksimal 10 kendaraan

---

## Komponen

| Komponen | Jumlah |
|----------|--------|
| ESP32 Dev Module | 1 |
| Sensor Ultrasonik HC-SR04 | 1 |
| IR Sensor | 1 |
| Servo Motor | 1 |
| LED | 1 |
| Resistor 220 Ohm | 1 |

---

## Konfigurasi Pin

| Komponen | Pin ESP32 |
|----------|-----------|
| Ultrasonik TRIG | GPIO 19 |
| Ultrasonik ECHO | GPIO 27 |
| IR Sensor | GPIO 23 |
| Servo Motor | GPIO 13 |
| LED | GPIO 4 |

---

## Blynk Virtual Pins

| Virtual Pin | Fungsi |
|-------------|--------|
| V0 | Jarak ultrasonik (cm) |
| V1 | Jumlah mobil masuk |
| V2 | Slot parkir tersisa |
| V3 | Status parkir |

---

## Setup dan Instalasi

1. Install library berikut di Arduino IDE:
   - Blynk by Volodymyr Shymanskyy
   - ESP32Servo by Kevin Harrington

2. Buka file smart_parking.ino

3. Sesuaikan kredensial WiFi dan Blynk:
```cpp
char ssid[] = "YOUR_WIFI_SSID";
char pass[] = "YOUR_WIFI_PASSWORD";
#define BLYNK_AUTH_TOKEN "YOUR_BLYNK_TOKEN"
```

4. Upload ke ESP32

5. Buka Serial Monitor dengan baud rate 115200 untuk memantau debug

---

## Cara Kerja

1. Sensor ultrasonik mendeteksi kendaraan yang mendekat dalam jarak kurang dari 15 cm
2. Palang otomatis terbuka dan LED menyala sebagai indikator
3. IR sensor mendeteksi kendaraan yang melewati palang
4. Setelah kendaraan melewati IR sensor, counter bertambah dan palang menutup otomatis
5. Jika kapasitas parkir penuh, palang tidak akan membuka meskipun ada kendaraan yang mendekat
6. Semua data dikirim secara real-time ke dashboard Blynk

---

## Teknologi yang Digunakan

- Arduino IDE
- Blynk IoT Platform
- ESP32 DevKit v1

---

## Link Google Drive
https://drive.google.com/file/d/1yhmaPyjVWWd9nTvUs8P6eyaDwpeF0Tqv/view?usp=drivesdk

## Author

Romauli — Teknik Komputer, Politeknik Negeri Medan
