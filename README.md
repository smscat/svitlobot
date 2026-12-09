# Svitlobot ESP32-C3

[![License: GPL-3.0](https://img.shields.io/badge/License-GPL%203.0-blue.svg)](https://opensource.org/licenses/GPL-3.0)
[![Platform: ESP32-C3](https://img.shields.io/badge/Platform-ESP32--C3-green.svg)](https://www.espressif.com/en/products/socs/esp32-c3)

[**🇬🇧 English version**](#english-version)

---

## 🇺🇦 Українська версія

### Що таке Svitlobot?

**Svitlobot** — це найдешевший прилад для моніторингу наявності електроенергії, який працює з централізованим сервісом [https://svitlobot.in.ua/](https://svitlobot.in.ua/). Прилад надсилає дані про стан живлення на сервер кожні 60 секунд, дозволяючи відстежувати вимкнення світла в реальному часі.

![ESP32-C3 Super Mini](img/ESP32-C3_super_mini.jpg)

### Що потрібно для збірки?

1. **Модуль ESP32-C3 Super Mini** — плата розробника з USB-C (коштує ~$3–5)
2. **Слабкий старий зарядний кабель USB-C** — будь-який кабель для зарядки телефону (лише для живлення, дані не потрібні)
3. **Паяльник НЕ ПОТРІБЕН** — все підключається без паяння

### Як прошити прошивку?

1. Підключіть модуль до комп'ютера через USB-C
2. Активуйте режим прошивки:
   - Затисніть і тримайте кнопку **BOOT** (на платі)
   - Натисніть і відпустіть кнопку **RST** (або просто вимкніть/уввімкніть живлення)
   - Відпустіть **BOOT** — синій LED має погаснути
3. Відкрийте [Web Flasher](https://smscat.github.io/svitlobot/) в **Chrome** або **Edge**
4. Натисніть «Підключитися» → оберіть порт → «Прошити Svitlobot»
5. Чекайте завершення — пристрій сам перезавантажиться

### Корпус для 3D-друку

Можна надрукувати корпус з трьох STL-файлів у папці [`hardware/stl/`](hardware/stl/):
- `Body.stl` — основа
- `Cover.stl` — кришка
- `Button.stl` — накладка на кнопку BOOT

![3D модель пристрою](img/model.png)

**Налаштування друку:** PLA/PETG/ABS, сопло 0.4 мм, висота шару 0.10–0.16 мм, інфіл 20–30%, **підтримки не потрібні**.

![Усі деталі корпусу та плата](hardware/photos/all_parts.jpg)
![Плата в корпусі з кришкою](hardware/photos/in_box_with_cover.jpg)
![Закриття кришки](hardware/photos/cover_closing.jpg)

### Як налаштувати WiFi та ключ?

1. Підключіть пристрій до живлення (USB-C зарядка)
2. Якщо синій LED **не горіть** — затисніть кнопку **BOOT** (або кнопку на корпусі) і тримайте **5 секунд**, поки синій LED не загоріться **постійно**

![Пристрій під живленням, готовий до налаштування](hardware/photos/powered_ready_to_config.jpg)

3. На смартфоні/ноутбуці знайдіть відкриту WiFi-мережу **«Svitlobot detector»** і підключіться до неї
4. Відкрийте браузер → за адресою `http://192.168.4.1`
5. Заповніть форму:
   - **WiFi SSID** — назва вашої 2.4 GHz мережі
   - **WiFi Password** — пароль від мережі
   - **URL пінгу** — ваш персональний ключ з сайту [svitlobot.in.ua](https://svitlobot.in.ua/) (формат: `https://api.svitlobot.in.ua/channelPing?channel_key=ВашКлюч`)
   - **Відправляти статус кожні 60 секунд** — залиште увімкненим
6. Натисніть **«Зберегти та перезавантажити»**

![Сторінка конфігурації](img/config-page.png)

Пристрій перезавантажиться, підключиться до вашого WiFi і почне надсилати дані на svitlobot.in.ua.

---

## 📚 Документація

| Посібник | Опис |
|----------|------|
| [Перші кроки](docs/getting-started.md) | Крок-за-кроком перший запуск |
| [Конфігурація](docs/configuration.md) | Всі налаштування детально |
| [Способи прошивки](docs/flashing.md) | Web flasher, PlatformIO, esptool |
| [Вирішення проблем](docs/troubleshooting.md) | Поширені питання та виправлення |
| [Залізо](hardware/README.md) | Пін-аут, BOM, де купувати |
| [Гід по друку STL](hardware/stl/README.md) | Детальні налаштування 3D-друку |
| [Розробка / Збірка](ADVANCED.md) | Технічні деталі, збірка з джерел |

---

## 🔗 Посилання

- **Сервіс:** [https://svitlobot.in.ua/](https://svitlobot.in.ua/)
- **Web Flasher:** [https://smscat.github.io/svitlobot/](https://smscat.github.io/svitlobot/)
- **GitHub:** [https://github.com/smscat/svitlobot](https://github.com/smscat/svitlobot)
- **Релизи:** [Остання прошивка](https://github.com/smscat/svitlobot/releases)

---

## ⚖️ Ліцензія

GPL-3.0 — дивіться [LICENSE](LICENSE) для деталей.

---

<a id="english-version"></a>

## 🇬🇧 English Version

### What is Svitlobot?

**Svitlobot** is the cheapest hardware device for electricity availability monitoring that works with the centralized service [https://svitlobot.in.ua/](https://svitlobot.in.ua/). The device sends power status data to the server every 60 seconds, allowing real-time tracking of power outages.

![ESP32-C3 Super Mini](img/ESP32-C3_super_mini.jpg)

### What do you need to build it?

1. **ESP32-C3 Super Mini module** — development board with USB-C (costs ~$3–5)
2. **Old weak USB-C charging cable** — any phone charging cable (power only, data not required)
3. **NO SOLDERING NEEDED** — everything connects without soldering

### How to flash the firmware?

1. Connect the module to your computer via USB-C
2. Enter flash mode:
   - Press and hold **BOOT** button (on the board)
   - Press and release **RST** button (or just unplug/plug power)
   - Release **BOOT** — blue LED should turn OFF
3. Open [Web Flasher](https://smscat.github.io/svitlobot/) in **Chrome** or **Edge**
4. Click "Connect" → select port → "Flash Svitlobot"
5. Wait for completion — device reboots automatically

### 3D Printable Case

Print the case from 3 STL files in [`hardware/stl/`](hardware/stl/):
- `Body.stl` — main body
- `Cover.stl` — top cover
- `Button.stl` — BOOT button extender

![3D model of device](img/model.png)

**Print settings:** PLA/PETG/ABS, 0.4mm nozzle, 0.10–0.16mm layer height, 20–30% infill, **no supports needed**.

![All case parts and board](hardware/photos/all_parts.jpg)
![Board in case with cover](hardware/photos/in_box_with_cover.jpg)
![Closing the cover](hardware/photos/cover_closing.jpg)

### How to configure WiFi and API key?

1. Power on the device (USB-C charger)
2. If blue LED is **OFF** — press and hold **BOOT** button (or button on case) for **5 seconds** until blue LED turns **ON solid**

![Powered device ready to configure](hardware/photos/powered_ready_to_config.jpg)

3. On your phone/laptop find open WiFi network **«Svitlobot detector»** and connect
4. Open browser → go to `http://192.168.4.1`
5. Fill in the form:
   - **WiFi SSID** — your 2.4 GHz network name
   - **WiFi Password** — your network password
   - **Ping URL** — your personal key from [svitlobot.in.ua](https://svitlobot.in.ua/) (format: `https://api.svitlobot.in.ua/channelPing?channel_key=YourKey`)
   - **Send status every 60 seconds** — keep enabled
6. Click **«Зберегти та перезавантажити»** (Save and reboot)

![Configuration page](img/config-page.png)

Device will reboot, connect to your WiFi, and start sending data to svitlobot.in.ua.

---

## 📚 Documentation

| Guide | Description |
|-------|-------------|
| [Getting Started](docs/getting-started.md) | Step-by-step first setup |
| [Configuration](docs/configuration.md) | All settings explained |
| [Flashing Methods](docs/flashing.md) | Web flasher, PlatformIO, esptool |
| [Troubleshooting](docs/troubleshooting.md) | Common issues & fixes |
| [Hardware Info](hardware/README.md) | Pinout, BOM, purchase links |
| [STL Print Guide](hardware/stl/README.md) | Detailed 3D print settings |
| [Advanced / Building](ADVANCED.md) | Technical details, building from source |

---

## 🔗 Links

- **Service:** [https://svitlobot.in.ua/](https://svitlobot.in.ua/)
- **Web Flasher:** [https://smscat.github.io/svitlobot/](https://smscat.github.io/svitlobot/)
- **GitHub:** [https://github.com/smscat/svitlobot](https://github.com/smscat/svitlobot)
- **Releases:** [Latest firmware](https://github.com/smscat/svitlobot/releases)

---

## ⚖️ License

GPL-3.0 — see [LICENSE](LICENSE) for details.