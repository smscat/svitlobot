# Firmware Build Instructions / Інструкції з збірки прошивки

[**🇬🇧 English version**](#english-version)

---

## 🇺🇦 Українська версія

### Передумови

- [PlatformIO](https://platformio.org/install) (VS Code extension або CLI)
- Python 3.8+
- ESP32-C3 SuperMini підключений через USB-C

### Швидка збірка

```bash
cd firmware
pio run -e esp32c3-supermini
```

### Прошивка на пристрій

#### PlatformIO (рекомендовано)
```bash
# Автовизначення порту
pio run -e esp32c3-supermini -t upload

# Вказати порт явно
pio run -e esp32c3-supermini -t upload --upload-port /dev/ttyACM0
```

#### esptool.py (ручно)
```bash
# Після збірки firmware.bin знаходиться в .pio/build/esp32c3-supermini/firmware.bin
esptool.py --chip esp32c3 --port /dev/ttyACM0 --baud 921600 \
  write_flash 0x10000 .pio/build/esp32c3-supermini/firmware.bin
```

#### Режим завантажувача (Bootloader Mode)
Якщо пристрій не входить в bootloader автоматично:
1. Затисніть кнопку **BOOT**
2. Натисніть і відпустіть **RST** (або вимкніть/уввімкніть живлення)
3. Відпустіть **BOOT**
4. Запустіть команду прошивки

### Моніторинг серійного виводу

```bash
pio device monitor -e esp32c3-supermini -b 115200
```

### Структура проекту

```
firmware/
├── src/
│   ├── main.cpp         # Головна логіка додатку
│   ├── configuration.h  # NVS config структура
│   ├── configuration.cpp # NVS persistence
│   ├── logging.h        # Серійне логування
│   └── logging.cpp      # Реалізація логування
├── platformio.ini       # Конфігурація збірки
└── partitions.csv       # Таблиця партіцій 4MB
```

### Ключова конфігурація (platformio.ini)

```ini
[env:esp32c3-supermini]
platform = espressif32
board = lolin_c3_mini        ; Сумісний з SuperMini
framework = arduino
monitor_speed = 115200
upload_speed = 921600
board_build.partitions = partitions.csv
build_flags =
  -D CORE_DEBUG_LEVEL=3
  -D ARDUINO_USB_CDC_ON_BOOT=0
lib_deps =
  bblanchon/ArduinoJson@^7.0.0
```

### Таблиця партіцій (4MB Flash)

| Партіція | Тип | Розмір | Offset |
|----------|-----|------|--------|
| nvs | data | 16 KB | 0x9000 |
| otadata | data | 8 KB | 0xD000 |
| app0 | app | 1.75 MB | 0x10000 |
| app1 | app | 1.75 MB | 0x1F0000 |
| spiffs | data | 192 KB | 0x3D0000 |

### Використання пам'яті (типово)

| Метрика | Використання | % |
|---------|-------------|---|
| RAM | ~39 KB | 11.8% |
| Flash | ~1.25 MB | 63.5% |

### Вирішення проблем зі зборкою

| Проблема | Вирішення |
|----------|-----------|
| `UnknownBoard: lolin_c3_mini` | Оновіть PlatformIO: `pio platform update espressif32` |
| USB не виявлено | Перевірте кабель, спробуйте інший порт, встановіть драйвери CP2102/CH340 |
| Прошивка падає | Переконайтеся що пристрій в bootloader режимі (затисніть BOOT під час ресету) |
| Помилки компіляції | Clean build: `pio run -t clean && pio run` |

### Примітки для розробки

- **TX Power:** Має бути встановлений ПІСЛЯ `WiFi.begin()` / `WiFi.softAP()` — критично для SuperMini
- **HTTPS:** Використовує `http.setInsecure()` для self-signed сертифікатів (Arduino ESP32 core 4.x)
- **NVS Namespace:** `svitlobot` з ключами: `wifi_ssid`, `wifi_pass`, `ping_url`, `report_enabled`
- **Boot Reason:** Логується при старті для дебагінгу

---

<a id="english-version"></a>

## 🇬🇧 English Version

### Prerequisites

- [PlatformIO](https://platformio.org/install) (VS Code extension or CLI)
- Python 3.8+
- ESP32-C3 SuperMini connected via USB-C

### Quick Build

```bash
cd firmware
pio run -e esp32c3-supermini
```

### Flash to Device

#### PlatformIO (recommended)
```bash
# Auto-detects port
pio run -e esp32c3-supermini -t upload

# Specify port explicitly
pio run -e esp32c3-supermini -t upload --upload-port /dev/ttyACM0
```

#### esptool.py (manual)
```bash
# After build, firmware is at .pio/build/esp32c3-supermini/firmware.bin
esptool.py --chip esp32c3 --port /dev/ttyACM0 --baud 921600 \
  write_flash 0x10000 .pio/build/esp32c3-supermini/firmware.bin
```

#### Bootloader Mode
If device doesn't enter bootloader automatically:
1. Hold **BOOT** button
2. Press and release **RST** (or power cycle)
3. Release **BOOT**
4. Run flash command

### Monitor Serial Output

```bash
pio device monitor -e esp32c3-supermini -b 115200
```

### Project Structure

```
firmware/
├── src/
│   ├── main.cpp         # Main application logic
│   ├── configuration.h  # NVS config struct
│   ├── configuration.cpp # NVS persistence
│   ├── logging.h        # Serial logging
│   └── logging.cpp      # Logging implementation
├── platformio.ini       # Build configuration
└── partitions.csv       # 4MB partition table
```

### Key Configuration (platformio.ini)

```ini
[env:esp32c3-supermini]
platform = espressif32
board = lolin_c3_mini        ; Compatible with SuperMini
framework = arduino
monitor_speed = 115200
upload_speed = 921600
board_build.partitions = partitions.csv
build_flags =
  -D CORE_DEBUG_LEVEL=3
  -D ARDUINO_USB_CDC_ON_BOOT=0
lib_deps =
  bblanchon/ArduinoJson@^7.0.0
```

### Partition Table (4MB Flash)

| Partition | Type | Size | Offset |
|-----------|------|------|--------|
| nvs | data | 16 KB | 0x9000 |
| otadata | data | 8 KB | 0xD000 |
| app0 | app | 1.75 MB | 0x10000 |
| app1 | app | 1.75 MB | 0x1F0000 |
| spiffs | data | 192 KB | 0x3D0000 |

### Memory Usage (typical)

| Metric | Usage | % |
|--------|-------|---|
| RAM | ~39 KB | 11.8% |
| Flash | ~1.25 MB | 63.5% |

### Troubleshooting Build

| Issue | Solution |
|-------|----------|
| `UnknownBoard: lolin_c3_mini` | Update PlatformIO: `pio platform update espressif32` |
| USB not detected | Check cable, try different port, install CP2102/CH340 drivers |
| Flash fails | Ensure device in bootloader mode (hold BOOT during reset) |
| Compile errors | Clean build: `pio run -t clean && pio run` |

### Development Notes

- **TX Power**: Must be set AFTER `WiFi.begin()` / `WiFi.softAP()` — critical for SuperMini
- **HTTPS**: Uses `http.setInsecure()` for self-signed certs (Arduino ESP32 core 4.x)
- **NVS Namespace**: `svitlobot` with keys: `wifi_ssid`, `wifi_pass`, `ping_url`, `report_enabled`
- **Boot Reason**: Logged on startup for debugging