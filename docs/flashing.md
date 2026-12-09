# Flashing Methods / Способи прошивки

[**🇬🇧 English version**](#english-version)

---

## 🇺🇦 Українська версія

### Огляд методів

| Метод | Складність | Платформа | Найкраще для |
|-------|------------|-----------|--------------|
| **Web Flasher** | ⭐ Найпростіше | Chrome/Edge | Звичайні користувачі, без інсталяції |
| **PlatformIO** | ⭐⭐ Легко | Усі | Розробники, CI/CD |
| **esptool.py** | ⭐⭐ Легко | Усі | Автоматизація, headless |
| **ESP Flash Tool** | ⭐⭐ Легко | Windows | GUI користувачі |

---

### 1. Web Flasher (Рекомендовано для користувачів)

#### Вимоги
- **Chrome**, **Edge**, або **Opera** (підтримка Web Serial API)
- USB-C кабель з даними
- ESP32-C3 у режимі завантажувача

#### Кроки
1. Відкрийте: `https://smscat.github.io/svitlobot/`
2. Підключіть ESP32-C3 через USB-C
3. Натисніть **"Підключитися"** → оберіть `USB-Serial` або `ESP32-C3`
4. Натисніть **"Прошити Svitlobot"**
5. Зачекайте "Flash complete" → пристрій сам перезавантажиться

#### Вирішення проблем
| Проблема | Вирішення |
|----------|-----------|
| "No ports found" | Інший USB кабель/порт, встановіть драйвери CP210x/CH340 |
| Permission denied | Дозвольте браузеру доступ до USB у адресній рядку 🔒 |
| Прошивка падає на 99% | Введіть пристрій в режим завантажувача (затисніть BOOT, натисніть RST) |

---

### 2. PlatformIO (Рекомендовано для розробників)

#### Встановлення
```bash
# VS Code Extension (рекомендовано)
# Або CLI:
pip install platformio
```

#### Збірка та прошивка
```bash
cd firmware

# Тільки збірка
pio run -e esp32c3-supermini

# Збірка + Прошивка (автовизначення порту)
pio run -e esp32c3-supermini -t upload

# Прошивка з конкретним портом
pio run -e esp32c3-supermini -t upload --upload-port /dev/ttyACM0

# Монітор серійного порту (115200 baud)
pio device monitor -e esp32c3-supermini -b 115200
```

#### Конфігурація PlatformIO (platformio.ini)
```ini
[env:esp32c3-supermini]
platform = espressif32
board = lolin_c3_mini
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

---

### 3. esptool.py (Командний рядок)

#### Встановлення
```bash
pip install esptool
```

#### Прошивка готового бінарника
```bash
# Завантажте firmware.bin з GitHub Releases
esptool.py --chip esp32c3 --port /dev/ttyACM0 --baud 921600 \
  write_flash 0x10000 firmware.bin
```

#### Прошивка з Bootloader + Partitions
```bash
esptool.py --chip esp32c3 --port /dev/ttyACM0 --baud 921600 \
  write_flash \
  0x0 bootloader.bin \
  0x8000 partitions.bin \
  0xe000 boot_app0.bin \
  0x10000 firmware.bin
```

#### Повне стирання (Factory Reset)
```bash
esptool.py --chip esp32c3 --port /dev/ttyACM0 erase_flash
```

---

### 4. ESP Flash Download Tool (Windows GUI)

#### Завантаження
- Офіційний: [Espressif Flash Download Tools](https://www.espressif.com/en/support/download/other-tools)

#### Налаштування
| Поле | Значення |
|------|----------|
| ChipType | ESP32-C3 |
| COM Port | Ваш USB порт |
| Baud | 921600 |
| SPI Mode | DIO |
| Flash Size | 4MB |

#### Файли для прошивки
| Адреса | Файл |
|--------|------|
| 0x0 | bootloader.bin |
| 0x8000 | partitions.bin |
| 0xe000 | boot_app0.bin |
| 0x10000 | firmware.bin |

Натисніть **START** → зачекайте "FINISH" → пристрій перезавантажиться.

---

### 5. Arduino IDE (Альтернатива)

#### Налаштування
1. File → Preferences → Additional Boards Manager URLs:
   ```
   https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json
   ```
2. Tools → Board → Boards Manager → Search "esp32" → Install **esp32 by Espressif Systems**
3. Tools → Board → **WEMOS LOLIN C3 Mini**
4. Tools → Upload Speed → **921600**
5. Sketch → Upload

---

### Режим завантажувача (Bootloader Mode) — Потрібно для всіх методів

Якщо авто-прошивка не працює:

1. **Затисніть кнопку BOOT** (GPIO 9)
2. **Натисніть і відпустіть RST** (або вимкніть/уввімкніть USB)
3. **Відпустіть BOOT**
4. Синій LED має бути **ВИМКНЕНИМ** (не мигати)
5. Запустіть команду прошивки одразу

> Пристрій входить в ROM bootloader — готовий для будь-якого інструменту прошивки.

---

### Перевірка успішної прошивки

#### Серійний монітор (115200 baud)
```
[INFO] Booting Svitlobot/1.0
[INFO] Reset reason: 1 (POWERON)
[INFO] NVS configuration is missing or unreadable; using defaults
[INFO] BOOT button is LOW at startup; forcing configuration AP
[INFO] Configuration AP started: SSID=Svitlobot detector, IP=192.168.4.1
```

#### WiFi сканування
- Мережа "Svitlobot detector" з'являється (відкрита)

#### Веб-портал
- `http://192.168.4.1/` завантажує сторінку конфігурації

---

### Файли прошивки

Завантажте з [GitHub Releases](https://github.com/smscat/svitlobot/releases):

| Файл | Опис |
|------|------|
| `firmware.bin` | Головний додаток (flash at 0x10000) |
| `bootloader.bin` | Завантажувач (flash at 0x0) |
| `partitions.bin` | Таблиця партіцій (flash at 0x8000) |
| `boot_app0.bin` | Селектор додатку (flash at 0xe000) |
| `manifest.json` | Для ESP Web Tools flasher |

---

### Автоматизований реліз (GitHub Actions)

При пуші тегу (`v1.0.0`):
1. Збирає прошивку в чистому середовищі
2. Створює GitHub Release
3. Прикріплює всі `.bin` файли
4. Генерує `manifest.json` для web flasher
5. Оновлює GitHub Pages (якщо увімкнено)

Дивіться [`.github/workflows/release.yml`](../.github/workflows/release.yml)

---

<a id="english-version"></a>

## 🇬🇧 English Version

### Overview

| Method | Difficulty | Platform | Best For |
|--------|------------|----------|----------|
| **Web Flasher** | ⭐ Easiest | Chrome/Edge | End users, no install |
| **PlatformIO** | ⭐⭐ Easy | All | Developers, CI/CD |
| **esptool.py** | ⭐⭐ Easy | All | Automation, headless |
| **ESP Flash Tool** | ⭐⭐ Easy | Windows | GUI users |

---

### 1. Web Flasher (Recommended for Users)

#### Requirements
- **Chrome**, **Edge**, or **Opera** (Web Serial API support)
- USB-C cable with data lines
- ESP32-C3 in bootloader mode

#### Steps
1. Open: `https://smscat.github.io/svitlobot/`
2. Connect ESP32-C3 via USB-C
3. Click **"Connect"** → select `USB-Serial` or `ESP32-C3`
4. Click **"Flash Svitlobot"**
5. Wait for "Flash complete" → device reboots automatically

#### Troubleshooting
| Issue | Fix |
|-------|-----|
| "No ports found" | Try different USB cable/port, install CP210x/CH340 drivers |
| Permission denied | Allow browser USB access in address bar 🔒 icon |
| Flash fails at 99% | Put device in bootloader mode (hold BOOT, press RST) |

---

### 2. PlatformIO (Recommended for Developers)

#### Install
```bash
# VS Code Extension (recommended)
# Or CLI:
pip install platformio
```

#### Build & Flash
```bash
cd firmware

# Build only
pio run -e esp32c3-supermini

# Build + Flash (auto-detect port)
pio run -e esp32c3-supermini -t upload

# Flash with specific port
pio run -e esp32c3-supermini -t upload --upload-port /dev/ttyACM0

# Monitor serial (115200 baud)
pio device monitor -e esp32c3-supermini -b 115200
```

#### PlatformIO Config (platformio.ini)
```ini
[env:esp32c3-supermini]
platform = espressif32
board = lolin_c3_mini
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

---

### 3. esptool.py (Command Line)

#### Install
```bash
pip install esptool
```

#### Flash Pre-built Binary
```bash
# Download firmware.bin from GitHub Releases
esptool.py --chip esp32c3 --port /dev/ttyACM0 --baud 921600 \
  write_flash 0x10000 firmware.bin
```

#### Flash with Bootloader + Partitions
```bash
esptool.py --chip esp32c3 --port /dev/ttyACM0 --baud 921600 \
  write_flash \
  0x0 bootloader.bin \
  0x8000 partitions.bin \
  0xe000 boot_app0.bin \
  0x10000 firmware.bin
```

#### Erase Flash (Factory Reset)
```bash
esptool.py --chip esp32c3 --port /dev/ttyACM0 erase_flash
```

---

### 4. ESP Flash Download Tool (Windows GUI)

#### Download
- Official: [Espressif Flash Download Tools](https://www.espressif.com/en/support/download/other-tools)

#### Settings
| Field | Value |
|-------|-------|
| ChipType | ESP32-C3 |
| COM Port | Your USB port |
| Baud | 921600 |
| SPI Mode | DIO |
| Flash Size | 4MB |

#### Files to Flash
| Address | File |
|---------|------|
| 0x0 | bootloader.bin |
| 0x8000 | partitions.bin |
| 0xe000 | boot_app0.bin |
| 0x10000 | firmware.bin |

Click **START** → wait for "FINISH" → device reboots.

---

### 5. Arduino IDE (Alternative)

#### Setup
1. File → Preferences → Additional Boards Manager URLs:
   ```
   https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json
   ```
2. Tools → Board → Boards Manager → Search "esp32" → Install **esp32 by Espressif Systems**
3. Tools → Board → **WEMOS LOLIN C3 Mini**
4. Tools → Upload Speed → **921600**
5. Sketch → Upload

---

### Bootloader Mode (Required for All Methods)

If auto-flash fails:

1. **Hold BOOT button** (GPIO 9)
2. **Press and release RST** (or unplug/plug USB)
3. **Release BOOT**
4. Blue LED should be **OFF** (not blinking)
5. Run flash command immediately

> Device enters ROM bootloader — ready for any flash tool.

---

### Verifying Flash Success

#### Serial Monitor (115200 baud)
```
[INFO] Booting Svitlobot/1.0
[INFO] Reset reason: 1 (POWERON)
[INFO] NVS configuration is missing or unreadable; using defaults
[INFO] BOOT button is LOW at startup; forcing configuration AP
[INFO] Configuration AP started: SSID=Svitlobot detector, IP=192.168.4.1
```

#### WiFi Scan
- Network "Svitlobot detector" appears (open)

#### Web Portal
- `http://192.168.4.1/` loads config page

---

### Firmware Files

Download from [GitHub Releases](https://github.com/smscat/svitlobot/releases):

| File | Description |
|------|-------------|
| `firmware.bin` | Main application (flash at 0x10000) |
| `bootloader.bin` | Bootloader (flash at 0x0) |
| `partitions.bin` | Partition table (flash at 0x8000) |
| `boot_app0.bin` | App selector (flash at 0xe000) |
| `manifest.json` | For ESP Web Tools flasher |

---

### Automated Release (GitHub Actions)

On tag push (`v1.0.0`):
1. Builds firmware in clean environment
2. Creates GitHub Release
3. Attaches all `.bin` files
4. Generates `manifest.json` for web flasher
5. Updates GitHub Pages (if enabled)

See [`.github/workflows/release.yml`](../.github/workflows/release.yml)