# Hardware / Залізо

[**🇬🇧 English version**](#english-version)

---

## 🇺🇦 Українська версія

### Необхідні компоненти

| Компонент | Опис | Купівля |
|-----------|------|---------|
| **ESP32-C3 SuperMini** | 4MB Flash, GPIO 8 LED, GPIO 9 BOOT | [Arduino.ua](https://arduino.ua/prod6618-esp32-c3-mini-type-c-wifi-2-4-ggc-802-11bgn-bluetooth-5) • [AliExpress](https://www.aliexpress.com/w/wholesale-esp32-c3-super-mini.html) |
| **USB-C Кабель** | Для живлення та прошивки | Будь-який USB-C кабель з даними |

> **Примітка:** "SuperMini" та "C3 Mini" — однакова форма-фактор. WEMOS LOLIN C3 Mini (у PlatformIO як `lolin_c3_mini`) пінізом сумісний.

![ESP32-C3 Super Mini](../img/ESP32-C3_super_mini.jpg)

### 3D друкований корпус

STL файли в [`stl/`](../hardware/stl/):
- **Body.stl** — Основний корпус
- **Cover.stl** — Кришка
- **Button.stl** — Накладка на кнопку BOOT

![3D модель корпусу](../img/model.png)

Дивіться [STL Print Guide](stl/README.md) для детальних налаштувань.

### Пін-аут

```
ESP32-C3 SuperMini
┌─────────────────────────────────────┐
│  USB-C                              │
│     │                               │
│  ┌──┴──┐                            │
│  │     │ GPIO 20 (TX)  ──► USB-Serial│
│  │ MCU │ GPIO 21 (RX)  ◄── USB-Serial│
│  │     │                            │
│  │  █  │ GPIO 8  ──► Синій LED (LOW) │
│  │  █  │ GPIO 9  ◄── BOOT Кнопка    │
│  └─────┘                            │
└─────────────────────────────────────┘
```

| GPIO | Функція | Примітки |
|------|---------|----------|
| 8 | Синій LED | Active LOW (ON = LOW) |
| 9 | BOOT Кнопка | Active LOW, внутрішній pull-up |
| 20 | USB-Serial TX | UART0, 115200 baud |
| 21 | USB-Serial RX | UART0, 115200 baud |

### Збирання

1. Надрукуйте всі 3 STL частини (Body, Cover, Button)
2. Вставте ESP32-C3 SuperMini в Body (USB-C порт до витину)
3. Надійте Button накладку на BOOT кнопку
4. Присніміть Cover на Body
5. Підключіть USB-C для живлення/прошивки

**Паяння НЕ потрібне!**

### Фото

Фото збірки у [`photos/`](photos/):

**Усі деталі (Body, Cover, Button, ESP32-C3):**

![Усі деталі](photos/all_parts.jpg)

**Плата в корпусі:**

![Плата в корпусі](photos/in_box_with_cover.jpg)

**Закриття кришки:**

![Закриття кришки](photos/cover_closing.jpg)

**Зібраний пристрій під живленням:**

![Зібраний пристрій під живленням](photos/powered_ready_to_config.jpg)

### Специфікація матеріалів (BOM)

| К-сть | Деталь | Примітки |
|-------|--------|----------|
| 1 | ESP32-C3 SuperMini | 4MB Flash |
| 1 | USB-C Кабель | Дані + живлення |
| 1 | 3D Body | PLA/PETG/ABS |
| 1 | 3D Cover | PLA/PETG/ABS |
| 1 | 3D Button | PLA/PETG/ABS |

### Споживання струму

| Режим | Стій (приблизно) |
|-------|------------------|
| Config AP + Web Server | ~80–100 mA |
| WiFi Connected (idle) | ~40–60 mA |
| WiFi + HTTPS Ping | ~120–180 mA (пік) |
| Deep Sleep (не реалізовано) | — |

Живлення через USB-C (5V) або 3.3V пін безпосередньо.

---

<a id="english-version"></a>

## 🇬🇧 English Version

### Required Components

| Component | Description | Purchase |
|-----------|-------------|----------|
| **ESP32-C3 SuperMini** | 4MB Flash, GPIO 8 LED, GPIO 9 BOOT | [Arduino.ua](https://arduino.ua/prod6618-esp32-c3-mini-type-c-wifi-2-4-ggc-802-11bgn-bluetooth-5) • [AliExpress](https://www.aliexpress.com/w/wholesale-esp32-c3-super-mini.html) |
| **USB-C Cable** | For power and programming | Any USB-C cable with data |

> **Note:** "SuperMini" and "C3 Mini" are the same form factor. The WEMOS LOLIN C3 Mini (used in PlatformIO as `lolin_c3_mini`) is pin-compatible.

![ESP32-C3 Super Mini](../img/ESP32-C3_super_mini.jpg)

### 3D Printable Case

STL files in [`stl/`](../hardware/stl/):
- **Body.stl** — Main enclosure
- **Cover.stl** — Top cover
- **Button.stl** — BOOT button extender

![3D model of case](../img/model.png)

See [STL Print Guide](stl/README.md) for detailed settings.

### Pinout

```
ESP32-C3 SuperMini
┌─────────────────────────────────────┐
│  USB-C                              │
│     │                               │
│  ┌──┴──┐                            │
│  │     │ GPIO 20 (TX)  ──► USB-Serial│
│  │ MCU │ GPIO 21 (RX)  ◄── USB-Serial│
│  │     │                            │
│  │  █  │ GPIO 8  ──► Blue LED (LOW)  │
│  │  █  │ GPIO 9  ◄── BOOT Button    │
│  └─────┘                            │
└─────────────────────────────────────┘
```

| GPIO | Function | Notes |
|------|----------|-------|
| 8 | Blue LED | Active LOW (ON = LOW) |
| 9 | BOOT Button | Active LOW, internal pull-up |
| 20 | USB-Serial TX | UART0, 115200 baud |
| 21 | USB-Serial RX | UART0, 115200 baud |

### Assembly

1. Print all 3 STL parts (Body, Cover, Button)
2. Insert ESP32-C3 SuperMini into Body (USB-C port facing cutout)
3. Place Button extender over BOOT button
4. Snap Cover onto Body
5. Connect USB-C for power/programming

**No soldering required!**

### Photos

Assembly photos in [`photos/`](photos/):

**All parts (Body, Cover, Button, ESP32-C3):**

![All parts](photos/all_parts.jpg)

**Board inside case:**

![Board inside case](photos/in_box_with_cover.jpg)

**Closing the cover:**

![Closing the cover](photos/cover_closing.jpg)

**Assembled & powered device:**

![Assembled and powered device](photos/powered_ready_to_config.jpg)

### Bill of Materials (BOM)

| Qty | Part | Notes |
|-----|------|-------|
| 1 | ESP32-C3 SuperMini | 4MB Flash |
| 1 | USB-C Cable | Data + power |
| 1 | 3D Printed Body | PLA/PETG/ABS |
| 1 | 3D Printed Cover | PLA/PETG/ABS |
| 1 | 3D Printed Button | PLA/PETG/ABS |

### Power Consumption

| Mode | Current (approx) |
|------|------------------|
| Config AP + Web Server | ~80–100 mA |
| WiFi Connected (idle) | ~40–60 mA |
| WiFi + HTTPS Ping | ~120–180 mA (peak) |
| Deep Sleep (not implemented) | — |

Power via USB-C (5V) or 3.3V pin directly.