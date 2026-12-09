# Configuration Guide / Гід по конфігурації

[**🇬🇧 English version**](#english-version)

---

## 🇺🇦 Українська версія

### Веб-портал конфігурації

Пристрій хостить веб-сервер для налаштувань в двох режимах:

| Режим | URL доступу | Коли активний |
|-------|-------------|---------------|
| **Config AP** | `http://192.168.4.1/` | Немає WiFi даних, або BOOT >5с |
| **Station (STA)** | `http://<IP-пристрою>/` | Підключено до вашого WiFi |

![Веб-портал конфігурації](../img/config-page.png)

### Поля форми

#### WiFi SSID (обов'язкове)
- Назва вашої 2.4 GHz мережі
- Максимум 32 символи
- Чутливе до регістру

#### WiFi Password
- Пароль від вашої мережі
- Максимум 64 символи
- Залиште порожнім для відкритих мереж
- **Зберігається зашифровано в NVS**

#### URL пінгу (обов'язкове)
- HTTPS endpoint для статус-пінгів
- Має починатися з `http://` або `https://`
- Максимум 256 символів
- **Плейсхолдер:** `http://api.svitlobot.in.ua/channelPing?channel_key=Ваш ключ`

#### Відправляти статус кожні 60 секунд (чекбокс)
- **УВІМКНЕНО (за замовчуванням):** Надсилає HTTPS GET кожні 60с
- **ВИМКНЕНО:** Лише тримає WiFi з'єднання, пінги не надсилаються

### Індикатори статусу

Сторінка конфігурації показує статус в реальному часі:

| Індикатор | Зелений (Онлайн) | Червоний (Офлайн) |
|-----------|------------------|-------------------|
| **WiFi** | Підключено, показує IP | Відключено / AP режим |
| **Пінг** | Репортинг увімкнено | Репортинг вимкнено |

### Збереження конфігурації

Натисніть **"Зберегти та перезавантажити"**:
1. Валідація всіх полів
2. Збереження в NVS (неваріативна пам'ять)
3. Показує `"Конфігурацію збережено / Перезавантаження..."`
4. Перезавантажує пристрій
5. Спроба підключення до WiFi

### Скидання конфігурації

Натисніть **"Скинути налаштування"** внизу сторінки:
1. Відкривається сторінка підтвердження з деталями
2. Натисніть **"Так, скинути"** для підтвердження
3. Очищує WiFi облікові дані
4. Встановлює URL пінгу на плейсхолдер
5. Вимкає репортинг
6. Перезавантажується в Config AP режим

### Деталі NVS сховища

| Ключ | Тип | Опис |
|------|-----|------|
| `wifi_ssid` | string | Назва WiFi мережі |
| `wifi_pass` | string | Пароль WiFi |
| `ping_url` | string | URL endpoint для пінгу |
| `report_enabled` | bool | Прапорець увімкнення пінгу |

Namespace: `svitlobot`

### Правила валідації

| Поле | Правило |
|------|---------|
| SSID | 1–32 символи, не порожнє |
| Password | 0–64 символи |
| Ping URL | 1–256 символів, починається з `http://` або `https://` |
| Report | Boolean |

### Примітки безпеки

- Паролі зберігаються в ESP32 NVS (рекомендується увімкнути flash encryption для продакшену)
- HTTPS використовує `setInsecure()` — приймає self-signed сертифікати
- Немає автентифікації на порталі конфігурації (фізичний доступ = доступ до налаштувань)
- Розгляньте зміну дефолтного AP SSID для продакшен-деплойментів

### Приклад інтеграції API

Ваш endpoint отримує:
```
GET /channelPing?channel_key=YOUR_KEY HTTP/1.1
Host: api.example.com
User-Agent: Svitlobot/1.0
```

Відповідь 2xx протягом 10 секунд. Тіло ігнорується.

---

<a id="english-version"></a>

## 🇬🇧 English Version

### Web Configuration Portal

The device hosts a web server for configuration in two modes:

| Mode | Access URL | When Active |
|------|------------|-------------|
| **Config AP** | `http://192.168.4.1/` | No WiFi credentials, or BOOT >5s |
| **Station (STA)** | `http://<device-IP>/` | Connected to your WiFi |

![Web configuration portal](../img/config-page.png)

### Form Fields

#### WiFi SSID (required)
- Your 2.4 GHz network name
- Max 32 characters
- Case-sensitive

#### WiFi Password
- Your network password
- Max 64 characters
- Leave empty for open networks
- **Stored encrypted in NVS**

#### Ping URL (required)
- HTTPS endpoint for status pings
- Must start with `http://` or `https://`
- Max 256 characters
- **Placeholder:** `http://api.svitlobot.in.ua/channelPing?channel_key=Ваш ключ`

#### Send Status Every 60 Seconds (checkbox)
- **ON (default):** Sends HTTPS GET every 60s
- **OFF:** Stays connected to WiFi, no pings sent

### Status Indicators

The config page shows real-time status:

| Indicator | Green (Online) | Red (Offline) |
|-----------|----------------|---------------|
| **WiFi** | Connected, shows IP | Disconnected / AP mode |
| **Ping** | Reporting enabled | Reporting disabled |

### Saving Configuration

Click **"Зберегти та перезавантажити"** (Save and reboot):
1. Validates all fields
2. Saves to NVS (non-volatile storage)
3. Shows "Конфігурацію збережено / Перезавантаження..."
4. Reboots device
5. Attempts WiFi connection

### Resetting Configuration

Click **"Скинути налаштування"** (Reset settings) at bottom:
1. Shows confirmation page with details
2. Click **"Так, скинути"** to confirm
3. Clears WiFi credentials
4. Sets ping URL to placeholder
5. Disables reporting
6. Reboots into Config AP mode

### NVS Storage Details

| Key | Type | Description |
|-----|------|-------------|
| `wifi_ssid` | string | WiFi network name |
| `wifi_pass` | string | WiFi password |
| `ping_url` | string | Ping endpoint URL |
| `report_enabled` | bool | Ping enabled flag |

Namespace: `svitlobot`

### Validation Rules

| Field | Rule |
|-------|------|
| SSID | 1–32 chars, non-empty |
| Password | 0–64 chars |
| Ping URL | 1–256 chars, starts with `http://` or `https://` |
| Report | Boolean |

### Security Notes

- Passwords stored in ESP32 NVS (flash encryption recommended for production)
- HTTPS uses `setInsecure()` — accepts self-signed certs
- No authentication on config portal (physical access = config access)
- Consider: change default AP SSID for production deployments

### API Integration Example

Your ping endpoint receives:
```
GET /channelPing?channel_key=YOUR_KEY HTTP/1.1
Host: api.example.com
User-Agent: Svitlobot/1.0
```

Respond with 2xx within 10 seconds. Body ignored.