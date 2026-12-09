# PILAR — Dual-ESP32 Industrial Process Control & HMI

Sistem kendali dan pemantauan terintegrasi berbasis arsitektur **Dual-ESP32-S3** untuk proses **Pyrolysis, Separator, dan Distillation**. Proyek ini dirancang agar beroperasi penuh secara *offline* dengan pemisahan tugas antara antarmuka pengguna (HMI) dan eksekusi perangkat keras (Controller).

## Arsitektur Sistem

1. **HMI Display (`src_disp` — ESP32-8048S050)**
   * Menjalankan antarmuka grafis berbasis **LVGL** dan **EEZ Studio**.
   * Mengirimkan perintah kontrol operator (`START` / `STOP`) dan menampilkan telemetri proses secara *real-time*.
2. **Main Controller (`src_main` — ESP32-S3 DevKitC-1)**
   * Membaca seluruh sensor lapangan (suhu, api, gas, ultrasonik, viskositas) dan mengendalikan aktuator (relay via I2C expander dan katup gas PWM).
   * Mengirimkan paket telemetri berkala ke unit HMI melalui UART.

## Pemetaan Perangkat Keras (Hardware Pinout)

### Komunikasi Antar-Board (UART — 115200 bps)
| Jalur | ESP32-8048S050 (`src_disp`) | ESP32-S3 DevKitC-1 (`src_main`) |
| :--- | :--- | :--- |
| **RX** | GPIO 44 (`UART0`) | GPIO 18 (`Serial2`) |
| **TX** | GPIO 43 (`UART0`) | GPIO 17 (`Serial2`) |

### Sensor & Aktuator (`src_main` — ESP32-S3 DevKitC-1)
| Periferal | Pin GPIO | Antarmuka / Keterangan |
| :--- | :--- | :--- |
| **6x Thermocouple (MAX6675)** | SCK: `12`, SO: `13`, CS: `14, 15, 16, 21, 47, 48` | SPI (Pyrolysis, Condenser Pyro, Distillation, Condenser Dist) |
| **11x Relay Aktuator (PCF8575)** | SDA: `8`, SCL: `9` (Address: `0x20`) | I2C I/O Expander (Ignition, Water Pump, Oil Valve, Oil Pump) |
| **2x Gas Valve Servo** | Valve 1: `38`, Valve 2: `39` | PWM 50Hz (`0–100%` dipetakan ke `75°–0°`) |
| **3x Flame Sensor** | `5`, `6`, `7` | Digital Input (*Active-LOW*) |
| **Ultrasonic Level Sensor** | TRIG: `10`, ECHO: `11` | Tinggi tangki maksimal `40.0 cm` |
| **Gas Sensors** | Gas 1: `1` (Digital), Gas 2: `2` (ADC1) | Deteksi gas internal & kebocoran gas (`> 500` = DANGER) |
| **Viscosity Sensor** | `4` (ADC1) | Klasifikasi fluida (`None`, `Water`, `Oil`) |

## Protokol Komunikasi Serial

Komunikasi menggunakan paket teks berbasis pemisah spasi (`' '`) yang diakhiri karakter newline (`\n`) dan diproses oleh `Serial_Manager`:

* **Display $\rightarrow$ Controller (2 argumen):**
  ```text
  <START_BTN> <STOP_BTN>\n

* **Controller $\rightarrow$ Display (18 argumen):**
  ```text
  <STATUS> <PYRO_TEMP> <PYRO_FLAME> <PYRO_VALVE> <PYRO_PUMP> <SEP_LEVEL> <SEP_FLAME> <SEP_GAS1> <SEP_GAS2> <SEP_VISC> <OIL_V1> <OIL_V2> <OIL_PUMP> <DIST_TEMP> <DIST_FLAME> <DIST_VALVE> <DIST_PUMP> <ACTIVE_OUT>\n

## Cara Build & Upload (PlatformIO)
1. Buka folder proyek di VS Code dengan ekstensi PlatformIO IDE
2. Pilih environment sesuai board target pada toolbar bawah PlatformIO:env:
   - esp32-8048s050 untuk board layar HMI.
   - env:esp32-devkitc-v1 untuk board kontrol utama.
3. Klik Build atau Upload.

## Status Pengembangan
* [x] Arsitektur dual-board & protokol komunikasi UART non-blocking (Serial_Manager)
* [x] Antarmuka HMI multi-halaman berbasis LVGL & EEZ Studio
* [x] Abstraksi pembacaan seluruh sensor dan kendali dasar aktuator
* [ ] Implementasi mesin state (Finite State Machine) dan logika kendali proses otomatis penuh