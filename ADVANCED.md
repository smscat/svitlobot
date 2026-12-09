# Advanced / Technical Documentation / Розширена / Технічна документація

[**🇬🇧 English version**](#english-version)

---

## 🇺🇦 Українська версія

### Архітектура прошивки

Прошивка написана на **Arduino Framework** для **ESP32-C3** (платформа `espressif32`, плата `lolin_c3_mini` — сумісна з WEMOS LOLIN C3 Mini, яка пінізом ідентична ESP32-C3 SuperMini).

#### Основні компоненти

| Файл | Опис |
|------|------|
| `src/main.cpp` | Головний цикл, становий автомат WiFi, кнопка, LED, HTTPS пінги |
| `src/configuration.h/.cpp` | Робота з NVS (збереження WiFi, URL, прапорця репортингу) |
| `src/logging.h/.cpp` | Логування з таймстемпами у серійний порт |

#### Становий автомат WiFi

```
STARTUP
  ├─ Config exists? ── NO ──> CONFIG_AP (force)
  │                    YES
  ├─ BOOT held >5s at boot? ── YES ──> CONFIG_AP (force)
  │                    NO
  └─ Try STA connect
       ├─ Success ──> STA_CONNECTED
       └─ Fail (timeout) ──> STA_CONNECTED (keep trying, no AP fallback)
```

**Важливо:** Config AP **НЕ** запускається при таймауті WiFi. Тільки:
- Порожній пароль WiFi (перший запуск)
- BOOT >5с під час роботи
- BOOT затиснутий при старті

### NVS Storage (Namespace: `svitlobot`)

| Ключ | Тип | Опис |
|------|-----|------|
| `wifi_ssid` | string | SSID мережі (1–32 символи) |
| `wifi_pass` | string | Пароль (0–64 символи) |
| `ping_url` | string | URL для пінгу (1–256, http:// або https://) |
| `report_enabled` | bool | Чи надсилати пінги (за замовчуванням `true`) |

Метод `saveReset()` дозволяє зберегти порожній SSID для скидання конфігурації.

### HTTPS Пінги

- Інтервал: **60 секунд** (drift-corrected через `millis()`)
- Метод: **HTTP GET**
- Таймаут: **10 секунд**
- User-Agent: `Svitlobot/1.0`
- SSL: `client.setInsecure()` — приймає self-signed сертифікати
- Повторні спроби: кожні 60с автоматично

### Веб-сервер

- Порт: **80**
- Режими: **AP (192.168.4.1)** та **STA (LAN IP)**
- Ендпоінти:
  - `GET /` — сторінка конфігурації
  - `POST /save` — збереження конфігурації + ребут
  - `GET /reset` — сторінка підтвердження скидання
  - `POST /reset/confirm` — скидання NVS + ребут в AP

### Кнопка BOOT (GPIO 9, Active LOW, INPUT_PULLUP)

| Дія | Реакція |
|-----|---------|
| >5с у будь-якому стані | Force Config AP, ребут |
| При утриманні під час boot | Force Config AP одразу |

### LED (GPIO 8, Active LOW)

| Стан | LED |
|------|-----|
| Config AP активний | **ON** (solid) |
| STA connecting / connected | OFF |
| Помилка (немає конфігу, AP failed) | Blink 500ms |

### TX Power

Встановлюється **ПІСЛЯ** старту WiFi інтерфейсу:
```cpp
WiFi.setTxPower(WIFI_POWER_8_5dBm);
```
Це критично для SuperMini — антена не витримує вищу потужність.

### Партиціонування (partitions.csv)

```
nvs,      data, nvs,     0x9000,  0x6000,
otadata,  data, ota,     0x2000,  0x2000,
app0,     app,  ota_0,   0x10000, 0x190000,
app1,     app,  ota_1,   0x1A0000, 0x190000,
spiffs,   data, spiffs,  0x330000, 0xD0000,
```

4MB Flash: OTA розділи + SPIFFS для веб-інтерфейсу (якщо потрібно).

### Збірка з PlatformIO

```bash
# Встановлення
pip install platformio

# Збірка
cd firmware
pio run -e esp32c3-supermini

# Прошивка (автовизначення порту)
pio run -e esp32c3-supermini -t upload

# Прошивка з конкретним портом
pio run -e esp32c3-supermini -t upload --upload-port /dev/ttyACM0

# Монітор серійного порту (115200 baud)
pio device monitor -e esp32c3-supermini -b 115200
```

### Прошивка через esptool.py

```bash
pip install esptool

# Тільки firmware.bin (потрібен завантажувач у флеші)
esptool.py --chip esp32c3 --port /dev/ttyACM0 --baud 921600 \
  write_flash 0x10000 firmware.bin

# Повна прошивка (bootloader + partitions + app)
esptool.py --chip esp32c3 --port /dev/ttyACM0 --baud 921600 \
  write_flash \
  0x0 bootloader.bin \
  0x8000 partitions.bin \
  0xe000 boot_app0.bin \
  0x10000 firmware.bin

# Повне стирання (factory reset)
esptool.py --chip esp32c3 --port /dev/ttyACM0 erase_flash
```

### Режим завантажувача (Bootloader Mode)

Якщо автоматична прошивка не працює:

1. **Затисніть BOOT** (GPIO 9)
2. **Натисніть і відпустіть RST** (або вимкніть/уввімкніть живлення)
3. **Відпустіть BOOT**
4. Синій LED має бути **ВИМКНЕНИЙ** (не мигати)
5. Запустіть команду прошивки одразу

### Серійний монітор

- Швидкість: **115200 baud**
- UART0: GPIO 20 (TX), GPIO 21 (RX)
- Кодування: UTF-8
- Line ending: LF або CRLF

### GitHub Actions Release Workflow

При пуші тега `v*` (наприклад `v1.0.0`):
1. Збирає прошивку в чистому Ubuntu середовищі
2. Створює GitHub Release
3. Прикріплює: `firmware.bin`, `bootloader.bin`, `partitions.bin`, `boot_app0.bin`
4. Генерує `manifest.json` для ESP Web Tools
5. (Опційно) Оновлює GitHub Pages для Web Flasher

### Структура репозиторію

```
├── firmware/               # PlatformIO проект
│   ├── src/                # C++ джерела
│   ├── platformio.ini      # Конфігурація збірки
│   └── partitions.csv      # Таблиця партіцій
├── hardware/
│   ├── stl/                # STL файли корпусу
│   └── photos/             # Фото зібраного пристрою
├── docs/                   # Користувацька документація
├── web-flasher/            # Браузерний флешер
│   ├── index.html          # Кастомна сторінка
│   └── manifest.json       # Для ESP Web Tools
├── .github/workflows/      # CI/CD
├── ADVANCED.md             # Цей файл
├── README.md               # Головна сторінка (user-friendly)
├── SPEC.md                 # Специфікація
├── CHANGELOG.md            # Зміни версій
└── LICENSE                 # GPL-3.0
```

---

<a id="english-version"></a>

## 🇬🇧 English Version

### Firmware Architecture

Written in **Arduino Framework** for **ESP32-C3** (platform `espressif32`, board `lolin_c3_mini` — compatible with WEMOS LOLIN C3 Mini, pin-compatible with ESP32-C3 SuperMini).

#### Main Components

| File | Description |
|------|-------------|
| `src/main.cpp` | Main loop, WiFi state machine, button, LED, HTTPS pings |
| `src/configuration.h/.cpp` | NVS operations (WiFi, URL, report flag persistence) |
| `src/logging.h/.cpp` | Timestamped logging to serial |

#### WiFi State Machine

```
STARTUP
  ├─ Config exists? ── NO ──> CONFIG_AP (force)
  │                    YES
  ├─ BOOT held >5s at boot? ── YES ──> CONFIG_AP (force)
  │                    NO
  └─ Try STA connect
       ├─ Success ──> STA_CONNECTED
       └─ Fail (timeout) ──> STA_CONNECTED (keep trying, no AP fallback)
```

**Important:** Config AP does **NOT** start on WiFi timeout. Only triggers:
- Empty WiFi password (first boot)
- BOOT >5s during operation
- BOOT held at startup

### NVS Storage (Namespace: `svitlobot`)

| Key | Type | Description |
|-----|------|-------------|
| `wifi_ssid` | string | Network SSID (1–32 chars) |
| `wifi_pass` | string | Password (0–64 chars) |
| `ping_url` | string | Ping URL (1–256, http:// or https://) |
| `report_enabled` | bool | Send pings flag (default `true`) |

`saveReset()` method allows saving empty SSID to reset config.

### HTTPS Pings

- Interval: **60 seconds** (drift-corrected via `millis()`)
- Method: **HTTP GET**
- Timeout: **10 seconds**
- User-Agent: `Svitlobot/1.0`
- SSL: `client.setInsecure()` — accepts self-signed certificates
- Retries: automatic every 60s

### Web Server

- Port: **80**
- Modes: **AP (192.168.4.1)** and **STA (LAN IP)**
- Endpoints:
  - `GET /` — config page
  - `POST /save` — save config + reboot
  - `GET /reset` — reset confirmation page
  - `POST /reset/confirm` — clear NVS + reboot to AP

### BOOT Button (GPIO 9, Active LOW, INPUT_PULLUP)

| Action | Response |
|--------|----------|
| >5s in any state | Force Config AP, reboot |
| Held during boot | Force Config AP immediately |

### LED (GPIO 8, Active LOW)

| State | LED |
|-------|-----|
| Config AP active | **ON** (solid) |
| STA connecting / connected | OFF |
| Error (no config, AP failed) | Blink 500ms |

### TX Power

Set **AFTER** WiFi interface starts:
```cpp
WiFi.setTxPower(WIFI_POWER_8_5dBm);
```
Critical for SuperMini — antenna can't handle higher power.

### Partition Table (partitions.csv)

```
nvs,      data, nvs,     0x9000,  0x6000,
otadata,  data, ota,     0x2000,  0x2000,
app0,     app,  ota_0,   0x10000, 0x190000,
app1,     app,  ota_1,   0x1A0000, 0x190000,
spiffs,   data, spiffs,  0x330000, 0xD0000,
```

4MB Flash: OTA partitions + SPIFFS for web UI (if needed).

### Building with PlatformIO

```bash
# Install
pip install platformio

# Build
cd firmware
pio run -e esp32c3-supermini

# Flash (auto-detect port)
pio run -e esp32c3-supermini -t upload

# Flash with specific port
pio run -e esp32c3-supermini -t upload --upload-port /dev/ttyACM0

# Serial monitor (115200 baud)
pio device monitor -e esp32c3-supermini -b 115200
```

### Flashing via esptool.py

```bash
pip install esptool

# Firmware only (bootloader must exist)
esptool.py --chip esp32c3 --port /dev/ttyACM0 --baud 921600 \
  write_flash 0x10000 firmware.bin

# Full flash (bootloader + partitions + app)
esptool.py --chip esp32c3 --port /dev/ttyACM0 --baud 921600 \
  write_flash \
  0x0 bootloader.bin \
  0x8000 partitions.bin \
  0xe000 boot_app0.bin \
  0x10000 firmware.bin

# Full erase (factory reset)
esptool.py --chip esp32c3 --port /dev/ttyACM0 erase_flash
```

### Bootloader Mode

If auto-flash fails:

1. **Hold BOOT** (GPIO 9)
2. **Press and release RST** (or unplug/plug power)
3. **Release BOOT**
4. Blue LED should be **OFF** (not blinking)
5. Run flash command immediately

### Serial Monitor

- Speed: **115200 baud**
- UART0: GPIO 20 (TX), GPIO 21 (RX)
- Encoding: UTF-8
- Line ending: LF or CRLF

### GitHub Actions Release Workflow

On tag push `v*` (e.g., `v1.0.0`):
1. Builds firmware in clean Ubuntu environment
2. Creates GitHub Release
3. Attaches: `firmware.bin`, `bootloader.bin`, `partitions.bin`, `boot_app0.bin`
4. Generates `manifest.json` for ESP Web Tools
5. (Optional) Updates GitHub Pages for Web Flasher

### Repository Structure

```
├── firmware/               # PlatformIO project
│   ├── src/                # C++ sources
│   ├── platformio.ini      # Build config
│   └── partitions.csv      # Partition table
├── hardware/
│   ├── stl/                # Case STL files
│   └── photos/             # Assembled device photos
├── docs/                   # User documentation
├── web-flasher/            # Browser flasher
│   ├── index.html          # Custom branded page
│   └── manifest.json       # For ESP Web Tools
├── .github/workflows/      # CI/CD
├── ADVANCED.md             # This file
├── README.md               # Main page (user-friendly)
├── SPEC.md                 # Specification
├── CHANGELOG.md            # Version history
└── LICENSE                 # GPL-3.0
```