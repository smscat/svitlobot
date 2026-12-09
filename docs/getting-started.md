# Getting Started / Перші кроки

[**🇬🇧 English version**](#english-version)

---

## 🇺🇦 Українська версія

### Що потрібно

- Плата **ESP32-C3 SuperMini**
- USB-C кабель (з передачею даних)
- Комп'ютер з USB портом
- WiFi мережа **тільки 2.4 GHz**
- URL для пінгу (опційно, для відправки статусу)

![ESP32-C3 Super Mini](../img/ESP32-C3_super_mini.jpg)

### Крок 1: Прошивка прошивки

#### Варіант А: Web Flasher (найпростіше)

1. Відкрийте [Web Flasher](https://smscat.github.io/svitlobot/) у **Chrome** або **Edge**
2. Підключіть ESP32-C3 через USB-C
3. Натисніть **«Підключитися»** → оберіть порт пристрою
4. Натисніть **«Прошити Svitlobot»** → чекайте завершення
5. Пристрій сам перезавантажиться

#### Варіант Б: PlatformIO

```bash
# Клонування репозиторію
git clone https://github.com/smscat/svitlobot.git
cd svitlobot/firmware

# Збірка та прошивка
pio run -e esp32c3-supermini -t upload
```

#### Варіант В: esptool.py

```bash
# Завантажте firmware.bin з Releases
esptool.py --chip esp32c3 --port /dev/ttyACM0 --baud 921600 \
  write_flash 0x10000 firmware.bin
```

> **Режим завантажувача:** Якщо прошивка не йде — затисніть **BOOT**, натисніть і відпустіть **RST**, відпустіть **BOOT**, потім спробуйте знову.

### Крок 2: Початкова конфігурація

1. **Подайте живлення** на пристрій (USB-C)
2. **Зачекайте 5–10 секунд** — синій LED загоріться **постійно**

![Пристрій під живленням, готовий до налаштування](../hardware/photos/powered_ready_to_config.jpg)

3. **Відкрийте WiFi налаштування** на телефоні/ноутбуці
4. **Підключіться до** `"Svitlobot detector"` (відкрита мережа, без пароля)
5. **Відкрийте браузер** → перейдіть за адресою `http://192.168.4.1`
6. **Заповніть форму**:
   - **WiFi SSID** — назва вашої 2.4 GHz мережі
   - **WiFi Password** — пароль від мережі
   - **URL пінгу** — ваш API endpoint (наприклад, `https://api.svitlobot.in.ua/channelPing?channel_key=ВашКлюч`)
   - **Відправляти статус кожні 60 секунд** — увімкніть/вимкніть пінги
7. **Натисніть** `"Зберегти та перезавантажити"`

![Сторінка конфігурації](../img/config-page.png)

### Крок 3: Перевірка роботи

1. Пристрій перезавантажиться, синій LED **згасне**
2. Відкрийте серійний монітор (115200 baud) — має з'явитися:
   ```
   [INFO] [timestamp] WiFi connected, IP=192.168.1.42
   [INFO] [timestamp] Status reporting enabled
   [INFO] [timestamp] Sending HTTP GET ping to https://...
   [INFO] [timestamp] HTTP ping returned status 200
   ```
3. **Налаштування пізніше** доступне за LAN IP пристрою: `http://192.168.1.42/`

### Крок 4: Налаштування endpoint для пінгу (опційно)

Ваш endpoint отримує HTTP GET запити кожні 60 секунд.

**Очікуваний формат URL:** `https://your-api.com/endpoint?param=value`

**Заголовки:**
```
User-Agent: Svitlobot/1.0
```

**Обробка відповідей:**
- 2xx/3xx → Успіх (логірується)
- 4xx/5xx → Попередження в логах, повторна спроба через хвилину
- Таймаут (10с) → Помилка в логах, повторна спроба через хвилину

### Вирішення проблем при першому запуску

| Симптом | Вирішення |
|---------|-----------|
| Немає мережі "Svitlobot detector" | Затисніть BOOT >5с для примусового режиму конфігурації |
| Не відкривається 192.168.4.1 | Спробуйте `http://192.168.4.1/` (з слешем в кінці) |
| WiFi не підключається | Перевірте: 2.4 GHz, правильний пароль, немає captive portal |
| Синій LED мигає | Немає валідної конфігурації — йдіть до Кроку 2 |
| У серіалі сміття | Переконайтеся: 115200 baud, правильний порт |

### Наступні кроки

- [Повний гід по конфігурації](configuration.md) — всі налаштування
- [Способи прошивки](flashing.md) — альтернативні інструменти
- [Вирішення проблем](troubleshooting.md) — поширені питання

---

<a id="english-version"></a>

## 🇬🇧 English Version

### What You Need

- **ESP32-C3 SuperMini** board
- **USB-C cable** (with data lines)
- Computer with USB port
- **2.4 GHz only** WiFi network
- Ping endpoint URL (optional, for status reporting)

![ESP32-C3 Super Mini](../img/ESP32-C3_super_mini.jpg)

### Step 1: Flash Firmware

#### Option A: Web Flasher (Easiest)

1. Open [Web Flasher](https://smscat.github.io/svitlobot/) in **Chrome** or **Edge**
2. Connect ESP32-C3 via USB-C
3. Click **"Connect"** → select device port
4. Click **"Flash Svitlobot"** → wait for completion
5. Device reboots automatically

#### Option B: PlatformIO

```bash
# Clone repo
git clone https://github.com/smscat/svitlobot.git
cd svitlobot/firmware

# Build & flash
pio run -e esp32c3-supermini -t upload
```

#### Option C: esptool.py

```bash
# Download latest firmware.bin from Releases
esptool.py --chip esp32c3 --port /dev/ttyACM0 --baud 921600 \
  write_flash 0x10000 firmware.bin
```

> **Bootloader mode:** If flash fails, hold **BOOT**, press and release **RST**, release **BOOT**, then retry.

### Step 2: Initial Configuration

1. **Power on** the device (USB-C)
2. **Wait 5–10 seconds** — blue LED turns **ON solid**

![Powered device ready to configure](../hardware/photos/powered_ready_to_config.jpg)

3. **Open WiFi settings** on phone/laptop
4. **Connect to** `"Svitlobot detector"` (open network, no password)
5. **Open browser** → go to `http://192.168.4.1`
6. **Fill in the form**:
   - **WiFi SSID** — your 2.4 GHz network name
   - **WiFi Password** — your network password
   - **Ping URL** — your API endpoint (e.g., `https://api.svitlobot.in.ua/channelPing?channel_key=YourKey`)
   - **Send status every 60 seconds** — enable/disable pings
7. Click **"Зберегти та перезавантажити"** (Save and reboot)

![Configuration page](../img/config-page.png)

### Step 3: Verify Operation

1. Device reboots, blue LED turns **OFF**
2. Check serial monitor (115200 baud) for:
   ```
   [INFO] [timestamp] WiFi connected, IP=192.168.1.42
   [INFO] [timestamp] Status reporting enabled
   [INFO] [timestamp] Sending HTTP GET ping to https://...
   [INFO] [timestamp] HTTP ping returned status 200
   ```
3. **Access config later** at device's LAN IP: `http://192.168.1.42/`

### Step 4: Configure Ping Endpoint (Optional)

Your ping endpoint receives HTTP GET requests every 60 seconds.

**Expected URL format:** `https://your-api.com/endpoint?param=value`

**Headers sent:**
```
User-Agent: Svitlobot/1.0
```

**Response handling:**
- 2xx/3xx → Success (logged)
- 4xx/5xx → Warning logged, retry next minute
- Timeout (10s) → Error logged, retry next minute

### Troubleshooting First Boot

| Symptom | Fix |
|---------|-----|
| No "Svitlobot detector" WiFi | Hold BOOT >5s to force config mode |
| Can't reach 192.168.4.1 | Try `http://192.168.4.1/` (with trailing slash) |
| WiFi won't connect | Check: 2.4 GHz only, correct password, no captive portal |
| Blue LED blinking | No valid config — go to Step 2 |
| Serial shows garbage | Ensure 115200 baud, correct port |

### Next Steps

- [Configuration Guide](configuration.md) — All settings explained
- [Flashing Methods](flashing.md) — Alternative flashing tools
- [Troubleshooting](troubleshooting.md) — Common issues