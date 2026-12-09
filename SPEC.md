# Svitlobot ESP32-C3 - Light Version Specification / Специфікація

[**🇬🇧 English version**](#english-version)

---

## 🇺🇦 Українська версія

### Огляд
Мінімальна прошивка для ESP32-C3 SuperMini, яка періодично надсилає HTTPS GET запити ("пінги") на налаштований API endpoint. Включає captive portal для WiFi/API конфігурації коли немає валідної конфігурації або примусово через кнопку BOOT.

---

### Вимоги до заліза

| Компонент | Специфікація |
|-----------|--------------|
| **MCU** | ESP32-C3 SuperMini (4MB Flash) |
| **LED** | Onboard синій LED (GPIO 8) — **ON** коли Config AP активний, **OFF** інакше |
| **Кнопка** | BOOT кнопка (GPIO 9) — Утримуйте >5с для примусового Config AP режиму |
| **Живлення** | USB-C (5V) або 3.3V напряму — **Без батареї, без зарядника, без ділювачів напруги** |

#### Призначення пінів
| Функція | GPIO | Примітки |
|---------|------|----------|
| Синій LED | GPIO 8 | Active LOW (типово для SuperMini) |
| BOOT Кнопка | GPIO 9 | Active LOW, внутрішній pull-up |
| USB Serial | GPIO 20/21 | UART0 для debug логування (115200 baud) |

---

### Функціональні вимоги

#### 1. Нормальна робота (STA Mode)
- При завантаженні: Завантажити конфігурацію з NVS
- Підключитися до налаштованого WiFi (STA режим)
- Якщо **прапорець "Report status" = ON** і WiFi підключено:
  - Надсилати HTTPS GET запит на налаштований URL **кожні 60 секунд**
  - Продовжувати невизначено поки є живлення
- Якщо **прапорець "Report status" = OFF**: Залишатися підключеним до WiFi але не надсилати запити
- Синій LED: **OFF**

#### 2. Config AP Mode (Fallback / Примусовий)
Спрацьовує коли:
- **Порожній WiFi пароль в NVS** (порожні облікові дані), **АБО**
- Користувач утримує BOOT кнопку >5 секунд під час роботи (або при старті)

Поведінка:
- Відключити WiFi (якщо підключено)
- Запустити SoftAP: **SSID = "Svitlobot detector"**, **Відкритий (без пароля)**, Канал 1
- Запустити captive portal веб-сервер (HTTP, порт 80) з DNS перенаправленням
- Синій LED: **ON solid**
- Віддавати сторінку конфігурації за `http://<AP_IP>/` (типово `192.168.4.1`)
- Обробити відправку форми → зберегти в NVS → **ребут** → спроба STA підключення

**Примітка:** Помилки WiFi підключення (роутер вниз, невірний пароль) **НЕ** спрацьовують Config AP режим. Замість цього пристрій тримає спробувати невизначено з увімкненим auto-reconnect.

#### 3. Веб-сторінка конфігурації (Доступна в обох AP і STA режимах)
Єдина сторінка за `/` з полями форми (українська мова, сучасна неонова тема):

| Поле | Тип | Обов'язкове | NVS Ключ |
|------|-----|-------------|----------|
| WiFi SSID | text | Так | `wifi_ssid` |
| WiFi Password | password | Ні | `wifi_pass` |
| Ping URL | url | Так | `ping_url` |
| Report Status | checkbox | Ні (за замовчуванням ON) | `report_enabled` |

- **Відправка:** POST на `/save` → валідація → збереження в NVS → показати "Перезавантаження..." → `ESP.restart()`
- **Скидання:** POST на `/reset` → очистити WiFi облікові дані, встановити ping URL на плейсхолдер, вимкнути репортинг → зберегти в NVS → показати підтвердження → `ESP.restart()`
- **Валідація:** URL має починатися з `http://` або `https://`, SSID не порожнє
- **Плейсхолдер для Ping URL:** `http://api.svitlobot.in.ua/channelPing?channel_key=Ваш ключ`
- **Немає mDNS** — доступ тільки через IP (`192.168.4.1` в AP режимі, LAN IP пристрою в STA режимі)
- **Дизайн:** Підтримка темної/світлої теми, неоновий акцент (#00ffc8), анімований градієнт заголовка, індикатори стану WiFi та репортингу
- **Мова:** Українська (всі мітки, повідомлення, сторінки помилок)
- **Єдина неонова тема** на всіх сторінках: `/` (конфіг), `/save` (успіх), `/reset` (підтвердження), помилка валідації, помилка сховища

#### 4. Детекція довгого натискання BOOT кнопки
- Моніторити BOOT кнопку (GPIO 9) під час нормальної роботи
- Якщо натиснуто безперервно **>5 секунд**:
  - Відключити WiFi
  - Увійти в Config AP Mode (Розділ 2)
- Дебаунс: 50ms семплінг, вимагати 100 послідовних LOW зчитувань

#### 5. HTTP Ping запити
- **Метод:** GET
- **Інтервал:** Точно 60 секунд (drift-corrected через `millis()`)
- **Таймаут:** 10 секунд з'єднання + 10 секунд відповідь
- **Обробка помилок:** Лог помилки в серіал, продовжити до наступного інтервалу (без повторної спроби в тій же хвилині)
- **Заголовки:** `User-Agent: Svitlobot/1.0`
- **Follow Redirects:** Так (макс 5)
- **Валідація сертифікатів:** Приймати будь-які (для self-signed) або використовувати root CA якщо надано в конфігурації

---

### Нефункціональні вимоги

#### NVS Сховище
Namespace: `svitlobot`
Ключі:
```c
wifi_ssid      (string, max 32)
wifi_pass      (string, max 64)
ping_url       (string, max 256)
report_enabled (bool, default true)
```

#### WiFi Підключення
- **Макс спроба підключення:** 20 секунд
- **TX Power:** `WIFI_POWER_8_5dBm` (встановити ПІСЛЯ `WiFi.begin()` — критично для SuperMini)
- **Auto-reconnect:** Увімкнено (`WiFi.setAutoReconnect(true)`)
- **Hostname:** `svitlobot` (для DHCP)

#### SoftAP Конфігурація
```c
SSID: "Svitlobot detector"
Password: "" (відкритий)
Channel: 1
Hidden: false
Max connections: 4
Beacon interval: 100
TX Power: WIFI_POWER_8_5dBm (встановити ПІСЛЯ WiFi.softAP())
```

#### Поведінка LED
| Стан | LED (GPIO 8) |
|------|--------------|
| Config AP Активний | **ON** (LOW) |
| Підключення до WiFi | **OFF** (HIGH) |
| Підключено, Reporting ON | **OFF** |
| Підключено, Reporting OFF | **OFF** |
| Помилка (немає конфігу, немає AP) | **BLINK** (500ms) — *опціонально* |

#### Логування
- **Серіал:** UART0 (GPIO 20/21) на 115200 baud
- **Формат:** `[LEVEL] [timestamp] message`
- **Рівні:** ERROR, WARN, INFO, DEBUG
- **Ключові події:** Причина завантаження, WiFi connect/disconnect, AP start/stop, HTTP request/response, config save, button press

---

### Послідовність завантаження

```
POWER ON / RESET
       │
       ▼
Initialize Serial (115200)
       │
       ▼
Load config from NVS
       │
       ├─→ BOOT button held? ──YES──→ Start Config AP Mode (Розділ 2)
       │
       NO
       ▼
       ├─→ WiFi password empty? ──YES──→ Start Config AP Mode (Розділ 2)
       │
       NO
       ▼
Connect WiFi (невизначені спроби з auto-reconnect)
       │
       ▼
Set TX Power to 8.5 dBm
       │
       ▼
Start Web Server (port 80)
       │
       ▼
report_enabled?
       │
       ├─→ NO ──→ Idle loop (монітор кнопки + веб-сервер)
       │
       YES
       ▼
Main Loop:
  - Send HTTP GET every 60s
  - Monitor BOOT button (>5s = force AP)
  - Handle WiFi reconnect if lost
  - Serve config page at device IP
```

---

### Сценарії помилок та обробка

| Сценарій | Поведінка |
|----------|-----------|
| Невалідні WiFi облікові дані (невірний пароль) | Auto-reconnect спроби невизначено; без fallback до Config AP |
| WiFi роутер вниз | Auto-reconnect спроби; якщо "Report status" ON, лог HTTP помилок кожну хвилину |
| HTTP запит таймаут (10с) | Лог ERROR, чекати наступного інтервалу |
| HTTP 4xx/5xx відповідь | Лог WARN з кодом статусу, чекати наступного інтервалу |
| NVS пошкодження/відсутнє | Вважати як немає конфігу → Config AP Mode |
| Немає WiFi пароля | Config AP Mode негайно |
| Boot button held >5s (runtime) | Force Config AP Mode |
| Boot button stuck LOW at boot | Config AP Mode негайно |
| Power brownout | ESP32-C3 hardware brownout detector обробляє ресет |

---

### Розробка / Збірка

#### PlatformIO Конфігурація
```ini
[env:esp32c3-supermini]
platform = espressif32
board = lolin_c3_mini
framework = arduino
monitor_speed = 115200
upload_speed = 921600
build_flags = 
  -D CORE_DEBUG_LEVEL=3
  -D ARDUINO_USB_CDC_ON_BOOT=0
board_build.partitions = partitions.csv
lib_deps = 
  bblanchon/ArduinoJson@^7.0.0
```

#### Таблиця партицій (4MB)
```
# Name,   Type, SubType, Offset,  Size
nvs,      data, nvs,     0x9000,  0x4000,
otadata,  data, ota,     0xD000,  0x2000,
app0,     app,  ota_0,   0x10000, 0x1E0000,
app1,     app,  ota_1,   0x1F0000, 0x1E0000,
spiffs,   data, spiffs,  0x3D0000, 0x30000,
```

#### Бібліотеки (Arduino Library Manager)
- `WiFi` (built-in)
- `WebServer` (built-in)
- `DNSServer` (built-in)
- `HTTPClient` (built-in)
- `Preferences` (built-in, для NVS)
- `ArduinoJson` (для config JSON якщо потрібно)

---

### Чек-лист тестування

- [ ] Свіжий завантаження (немає NVS) → Config AP стартує, "Svitlobot detector" видимий
- [ ] Сторінка конфігу завантажується за 192.168.4.1, форма відправляється, пристрій ребутиться
- [ ] Сторінка конфігу українською з неоновою темою
- [ ] Плейсхолдер Ping URL показує `http://api.svitlobot.in.ua/channelPing?channel_key=Ваш ключ`
- [ ] **Reset кнопка** на сторінці конфігу → очищує WiFi, ставить плейсхолдер URL, вимикає репортинг, ребутиться в Config AP
- [ ] Валідна конфігу → підключається до WiFi, синій LED OFF
- [ ] Сторінка конфігу доступна за LAN IP пристрою в STA режимі
- [ ] Сторінка конфігу показує WiFi IP та індикатори статусу репортингу
- [ ] "Report status" ON → HTTP GET кожні 60с (перевірте серійні логи)
- [ ] "Report status" OFF → немає HTTP запитів, залишається підключеним
- [ ] Утримати BOOT >5с → відключає WiFi, стартує Config AP, синій LED ON
- [ ] WiFi роутер вимкнено → auto-reconnect коли назад, відновлює пінги (БЕЗ fallback до Config AP)
- [ ] Неправильний WiFi пароль → тримає повторювати невизначено (БЕЗ fallback до Config AP)
- [ ] HTTP endpoint повертає 500 → лог помилки, продовжує наступну хвилину
- [ ] Power cycle → відновлює конфігу, відновлює роботу
- [ ] TX power встановлено 8.5 dBm ПІСЛЯ WiFi.begin()/softAP() (перевірте в логах)
- [ ] Всі сторінки (конфіг, успіх збереження, скидання, помилка валідації, помилка сховища) використовують єдину неонову тему

---

### Майбутні розширення (Out of Scope для Light версії)
- OTA оновлення
- mDNS / hostname resolution
- Кілька ping endpoints
- Payload запиту / кастомні заголовки
- Моніторинг батареї
- Deep sleep між пінгами
- Telegram / MQTT сповіщення
- Синхронізація часу (NTP)

---

### Посилання
- Базується на: E-Monitor project (MEMORY.md) — ESP32-C3 SuperMini вивчення
- Ключове виправлення: TX power **має** бути встановлений ПІСЛЯ старту WiFi інтерфейсу
- SuperMini LED: GPIO 8, active LOW
- SuperMini BOOT: GPIO 9, active LOW

---

<a id="english-version"></a>

## 🇬🇧 English Version

### Overview
Minimal firmware for ESP32-C3 SuperMini that periodically sends HTTPS GET requests ("pings") to a configured API endpoint. Includes a captive portal for WiFi/API configuration when no valid configuration exists or when forced via boot button.

---

### Hardware Requirements

| Component | Specification |
|-----------|---------------|
| **MCU** | ESP32-C3 SuperMini (4MB Flash) |
| **LED** | Onboard blue LED (GPIO 8) — **ON** when config AP active, **OFF** otherwise |
| **Button** | BOOT button (GPIO 9) — Hold >5s to force config AP mode |
| **Power** | USB-C (5V) or 3.3V direct — **No battery, no charger, no voltage dividers** |

#### Pin Assignments
| Function | GPIO | Notes |
|----------|------|-------|
| Blue LED | GPIO 8 | Active LOW (typical for SuperMini) |
| BOOT Button | GPIO 9 | Active LOW, internal pull-up |
| USB Serial | GPIO 20/21 | UART0 for debug logging (115200 baud) |

---

### Functional Requirements

#### 1. Normal Operation (STA Mode)
- On boot: Load configuration from NVS
- Connect to configured WiFi (STA mode)
- If **"Report status" flag = ON** and WiFi connected:
  - Send HTTPS GET request to configured URL **every 60 seconds**
  - Continue indefinitely while powered
- If **"Report status" flag = OFF**: Stay connected to WiFi but do not send requests
- Blue LED: **OFF**

#### 2. Config AP Mode (Fallback / Forced)
Triggers when:
- **No WiFi password stored in NVS** (empty credentials), **OR**
- User holds BOOT button >5 seconds during operation (or at startup)

Behavior:
- Disconnect WiFi (if connected)
- Start SoftAP: **SSID = "Svitlobot detector"**, **Open (no password)**, Channel 1
- Start captive portal web server (HTTP, port 80) with DNS redirection
- Blue LED: **ON solid**
- Serve configuration page at `http://<AP_IP>/` (typically `192.168.4.1`)
- Handle form submission → save to NVS → **reboot** → attempt STA connection

**Note**: WiFi connection failures (router down, wrong password) no longer trigger Config AP mode. Instead, the device keeps retrying indefinitely with auto-reconnect enabled.

#### 3. Configuration Web Page (Accessible in Both AP and STA Modes)
Single page served at `/` with form fields (Ukrainian language, modern neon theme):

| Field | Type | Required | NVS Key |
|-------|------|----------|---------|
| WiFi SSID | text | Yes | `wifi_ssid` |
| WiFi Password | password | No | `wifi_pass` |
| Ping URL | url | Yes | `ping_url` |
| Report Status | checkbox | No (default ON) | `report_enabled` |

- **Submit**: POST to `/save` → validate → save to NVS → show "Перезавантаження..." → `ESP.restart()`
- **Reset**: POST to `/reset` → clear WiFi credentials, set ping URL to placeholder, disable reporting → save to NVS → show confirmation → `ESP.restart()`
- **Validation**: URL must start with `http://` or `https://`, SSID non-empty
- **Placeholder for Ping URL**: `http://api.svitlobot.in.ua/channelPing?channel_key=Ваш ключ`
- **No mDNS** - access via IP only (`192.168.4.1` in AP mode, device's LAN IP in STA mode)
- **Design**: Dark/light mode support, neon accent color (#00ffc8), animated gradient header, status indicators for WiFi and reporting state
- **Language**: Ukrainian (all labels, messages, and error pages)
- **Consistent neon theme** across all pages: `/` (config), `/save` (success), `/reset` (confirmation), validation error, storage error

#### 4. Boot Button Long Press Detection
- Monitor BOOT button (GPIO 9) during normal operation
- If pressed continuously for **>5 seconds**:
  - Disconnect WiFi
  - Enter Config AP Mode (Section 2)
- Debounce: 50ms sampling, require 100 consecutive LOW readings

#### 5. HTTP Ping Requests
- **Method**: GET
- **Interval**: Exactly 60 seconds (drift-corrected using `millis()`)
- **Timeout**: 10 seconds connect + 10 seconds response
- **Error Handling**: Log error to serial, continue to next interval (no retry within same minute)
- **Headers**: `User-Agent: Svitlobot/1.0`
- **Follow Redirects**: Yes (max 5)
- **Certificate Validation**: Accept any (for self-signed certs) or use root CA if provided in config

---

### Non-Functional Requirements

#### NVS Storage
Namespace: `svitlobot`
Keys:
```c
wifi_ssid      (string, max 32)
wifi_pass      (string, max 64)
ping_url       (string, max 256)
report_enabled (bool, default true)
```

#### WiFi Connection
- **Max connection attempt**: 20 seconds
- **TX Power**: `WIFI_POWER_8_5dBm` (set AFTER `WiFi.begin()` - critical for SuperMini)
- **Auto-reconnect**: Enabled (`WiFi.setAutoReconnect(true)`)
- **Hostname**: `svitlobot` (for DHCP)

#### SoftAP Configuration
```c
SSID: "Svitlobot detector"
Password: "" (open)
Channel: 1
Hidden: false
Max connections: 4
Beacon interval: 100
TX Power: WIFI_POWER_8_5dBm (set AFTER WiFi.softAP())
```

#### LED Behavior
| State | LED (GPIO 8) |
|-------|--------------|
| Config AP Active | **ON** (LOW) |
| Connecting to WiFi | **OFF** (HIGH) |
| Connected, Reporting ON | **OFF** |
| Connected, Reporting OFF | **OFF** |
| Error (no config, no AP) | **BLINK** (500ms) - *optional* |

#### Logging
- **Serial**: UART0 (GPIO 20/21) at 115200 baud
- **Format**: `[LEVEL] [timestamp] message`
- **Levels**: ERROR, WARN, INFO, DEBUG
- **Key events**: Boot reason, WiFi connect/disconnect, AP start/stop, HTTP request/response, config save, button press

---

### Boot Sequence

```
POWER ON / RESET
       │
       ▼
Initialize Serial (115200)
       │
       ▼
Load config from NVS
       │
       ├─→ BOOT button held? ──YES──→ Start Config AP Mode (Section 2)
       │
       NO
       ▼
       ├─→ WiFi password empty? ──YES──→ Start Config AP Mode (Section 2)
       │
       NO
       ▼
Connect WiFi (indefinite retry with auto-reconnect)
       │
       ▼
Set TX Power to 8.5 dBm
       │
       ▼
Start Web Server (port 80)
       │
       ▼
report_enabled?
       │
       ├─→ NO ──→ Idle loop (monitor button + web server)
       │
       YES
       ▼
Main Loop:
  - Send HTTP GET every 60s
  - Monitor BOOT button (>5s = force AP)
  - Handle WiFi reconnect if lost
  - Serve config page at device IP
```

---

### Error Scenarios & Handling

| Scenario | Behavior |
|----------|----------|
| WiFi credentials invalid (wrong password) | Auto-reconnect attempts indefinitely; no fallback to Config AP |
| WiFi router down | Auto-reconnect attempts; if "Report status" ON, log HTTP failures each minute |
| HTTP request timeout (10s) | Log ERROR, wait for next interval |
| HTTP 4xx/5xx response | Log WARN with status code, wait for next interval |
| NVS corruption/missing | Treat as no config → Config AP Mode |
| No WiFi password stored | Config AP Mode immediately |
| Boot button held >5s (runtime) | Force Config AP Mode |
| Boot button stuck LOW at boot | Config AP Mode immediately |
| Power brownout | ESP32-C3 hardware brownout detector handles reset |

---

### Development / Build

#### PlatformIO Configuration
```ini
[env:esp32c3-supermini]
platform = espressif32
board = lolin_c3_mini
framework = arduino
monitor_speed = 115200
upload_speed = 921600
build_flags = 
  -D CORE_DEBUG_LEVEL=3
  -D ARDUINO_USB_CDC_ON_BOOT=0
board_build.partitions = partitions.csv
lib_deps = 
  bblanchon/ArduinoJson@^7.0.0
```

#### Partition Table (4MB)
```
# Name,   Type, SubType, Offset,  Size
nvs,      data, nvs,     0x9000,  0x4000,
otadata,  data, ota,     0xD000,  0x2000,
app0,     app,  ota_0,   0x10000, 0x1E0000,
app1,     app,  ota_1,   0x1F0000, 0x1E0000,
spiffs,   data, spiffs,  0x3D0000, 0x30000,
```

#### Libraries (Arduino Library Manager)
- `WiFi` (built-in)
- `WebServer` (built-in)
- `DNSServer` (built-in)
- `HTTPClient` (built-in)
- `Preferences` (built-in, for NVS)
- `ArduinoJson` (for config JSON if needed)

---

### Testing Checklist

- [ ] Fresh boot (no NVS) → Config AP starts, "Svitlobot detector" visible
- [ ] Config page loads at 192.168.4.1, form submits, device reboots
- [ ] Config page in Ukrainian with neon theme
- [ ] Ping URL placeholder shows `http://api.svitlobot.in.ua/channelPing?channel_key=Ваш ключ`
- [ ] **Reset button** on config page → clears WiFi, sets placeholder URL, disables reporting, reboots to Config AP
- [ ] Valid config → connects to WiFi, blue LED OFF
- [ ] Config page accessible at device LAN IP in STA mode
- [ ] Config page shows WiFi IP and reporting status indicators
- [ ] "Report status" ON → HTTP GET every 60s (check serial logs)
- [ ] "Report status" OFF → no HTTP requests, stays connected
- [ ] Hold BOOT >5s → disconnects WiFi, starts Config AP, blue LED ON
- [ ] WiFi router off → auto-reconnect when back, resume pings (NO fallback to Config AP)
- [ ] Wrong WiFi password → keeps retrying indefinitely (NO fallback to Config AP)
- [ ] HTTP endpoint returns 500 → logs error, continues next minute
- [ ] Power cycle → restores config, resumes operation
- [ ] TX power set to 8.5 dBm AFTER WiFi.begin()/softAP() (verify in logs)
- [ ] All pages (config, save success, reset, validation error, storage error) use consistent neon theme

---

### Future Extensions (Out of Scope for Light Version)
- OTA updates

---

### References
- Based on: E-Monitor project (MEMORY.md) - ESP32-C3 SuperMini learnings
- Key fix: TX power **must** be set AFTER WiFi interface starts
- SuperMini LED: GPIO 8, active LOW
- SuperMini BOOT: GPIO 9, active LOW
