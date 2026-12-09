# Changelog / Журнал змін

[**🇬🇧 English version**](#english-version)

---

## 🇺🇦 Українська версія

Усі суттєві зміни цього проекту будуть документовані в цьому форматі.

Формат базується на [Keep a Changelog](https://keepachangelog.com/uk/1.0.0/),
а проект дотримується [Semantic Versioning](https://semver.org/lang/uk/).

## [1.0.0] - 2026-11-29

### Додано
- Початковий реліз прошивки Svitlobot для ESP32-C3 SuperMini
- Періодичні HTTPS GET пінги кожні 60 секунд (конфігуровано)
- Captive portal конфігурація (AP режим: "Svitlobot detector")
- Веб-конфігурація доступна в обох AP і Station режимах
- Український інтерфейс з современною неоновою темою
- Підтримка темної/світлої теми через `prefers-color-scheme`
- BOOT кнопка >5с примусово вмикає Config AP режим
- NVS сховище для WiFi облікових даних, URL пінгу та прапорця репортингу
- Кнопка скидання конфігурації в веб-інтерфейсі
- Авто-перепідключення при відключенні WiFi
- TX power встановлено 8.5 dBm після старту WiFi інтерфейсу
- 3D друкований корпус STL файли (Body, Cover, Button)
- Веб-флешер сторінка з використанням ESP Web Tools
- Комплексна документація

### Підтримка заліза
- ESP32-C3 SuperMini (4MB Flash)
- Onboard синій LED (GPIO 8, active LOW)
- BOOT кнопка (GPIO 9, active LOW)
- USB-C живлення та програмування

### Опції конфігурації
- WiFi SSID (обов'язкове)
- WiFi Password
- Ping URL (обов'язкове, http:// або https://)
- Report Status прапорець (за замовчуванням ON)

### Безпека
- HTTPS з `setInsecure()` для self-signed сертифікатів
- NVS зашифроване сховище (коли увімкнено flash encryption)

## [Unreleased]

### Заплановано
- OTA оновлення
- mDNS hostname resolution
- Кілька ping endpoints
- Deep sleep між пінгами
- Моніторинг напруги батареї
- Синхронізація часу (NTP)

---

<a id="english-version"></a>

## 🇬🇧 English Version

All notable changes to this project will be documented in this format.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.0.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [1.0.0] - 2026-11-29

### Added
- Initial release of Svitlobot firmware for ESP32-C3 SuperMini
- Periodic HTTPS GET pings every 60 seconds (configurable)
- Captive portal configuration (AP mode: "Svitlobot detector")
- Web configuration accessible in both AP and Station modes
- Ukrainian language interface with modern neon theme
- Dark/light mode support via `prefers-color-scheme`
- BOOT button >5s forces configuration AP mode
- NVS storage for WiFi credentials, ping URL, and reporting flag
- Reset configuration button in web UI
- Auto-reconnect on WiFi disconnect
- TX power set to 8.5 dBm after WiFi interface starts
- 3D printable case STL files (Body, Cover, Button)
- Web flasher page using ESP Web Tools
- Comprehensive documentation

### Hardware Support
- ESP32-C3 SuperMini (4MB Flash)
- Onboard blue LED (GPIO 8, active LOW)
- BOOT button (GPIO 9, active LOW)
- USB-C power and programming

### Configuration Options
- WiFi SSID (required)
- WiFi Password
- Ping URL (required, http:// or https://)
- Report Status flag (default ON)

### Security
- HTTPS with `setInsecure()` for self-signed certificates
- NVS encrypted storage (when flash encryption enabled)

## [Unreleased]

### Planned
- OTA updates
- mDNS hostname resolution
- Multiple ping endpoints
- Deep sleep between pings
- Battery voltage monitoring
- Time synchronization (NTP)