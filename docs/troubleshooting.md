# Troubleshooting / Вирішення проблем

[**🇬🇧 English version**](#english-version)

---

## 🇺🇦 Українська версія

### Швидка діагностика

| Симптом | Причина | Швидка перевірка |
|---------|---------|------------------|
| Синій LED горіть постійно | Config AP режим активний | Підключіться до "Svitlobot detector" WiFi |
| Синій LED вимкнено | Нормально (підключено або намагається) | Перевірте серійний монітор |
| Синій LED мигає 500мс | Помилка (немає конфігу, AP failed) | Перевірте серіал: "Failed to start configuration AP" |
| Немає серійного виводу | Неправильний baud / порт / кабель | Спробуйте 115200, перевірте USB кабель має дані |

---

### Проблеми з WiFi

#### "Svitlobot detector" не видно
| Причина | Вирішення |
|---------|-----------|
| Пристрій не в AP режимі | Затисніть BOOT >5с, або увімкніть живлення з затиснутим BOOT |
| Проблема з WiFi залізом | Перевірте серіал: "Failed to start configuration AP" |
| Конфлікт каналів | Спробуйте інше місце, AP використовує канал 1 |

#### Не вдається підключитися до порталу конфігурації
| Причина | Вирішення |
|---------|-----------|
| Неправильний IP | Використовуйте `http://192.168.4.1/` (з слешем в кінці) |
| DNS не працює | Спробуйте IP безпосередньо, не hostname |
| Кеш браузера | Очистіть кеш, спробуйте інкогніто/приватний режим |
| Телефон на 5GHz | Телефон має використовувати 2.4GHz щоб бачити AP |

#### Не підключається до мого WiFi
| Причина | Вирішення |
|---------|-----------|
| 5GHz мережа | ESP32-C3 підтримує **тільки 2.4 GHz** |
| Неправильний пароль | Введіть знову в порталі, перевірте Caps Lock |
| Спецсимволи в паролі | Уникайте `"` `'` `\` `;` або використовуйте веб-UI (обробляє escaping) |
| MAC фільтрація | Додайте MAC пристрою в whitelist роутера |
| Прихований SSID | Розкрийте SSID або введіть вручну |
| Канал роутера 12-13 | Використовуйте канал 1–11 (регуляторні вимоги) |

#### постійно відключається
| Причина | Вирішення |
|---------|-----------|
| Слабкий сигнал | Пріблизьтеся, перевірте антену не закрита корпусом |
| Power save роутера | Вимкніть "WiFi power save" або "WMM" на роутері |
| IP конфлікт | Перезавантажте роутер, перевірте DHCP пул |
| Переваги каналу | Встановіть роутер на фіксований канал 1, 6, або 11 |

---

### Проблеми з порталом конфігурації

#### Сторінка не завантажується
| Причина | Вирішення |
|---------|-----------|
| Не підключено до AP | Перевірте WiFi "Svitlobot detector" підключено |
| IP змінився | Спробуйте `http://192.168.4.1/` або перевірте серіал для AP IP |
| Браузер блокує HTTP | Дозволте небезпечний localhost в налаштуваннях браузера |

#### Відправка форми не працює
| Помилка | Причина | Вирішення |
|---------|---------|-----------|
| "Помилка конфігурації" | Невалідний ввід | Перевірте: SSID 1-32 символи, URL починається з http:// або https:// |
| "Помилка збереження" | NVS write failed | Power cycle, спробуйте знову; NVS може бути пошкоджений |
| Перенаправляє на `/` | Успіх! | Пристрій перезавантажується, зачекайте 10с |

#### Налаштування не зберігаються після ребуту
| Причина | Вирішення |
|---------|-----------|
| NVS пошкодження | Використовуйте "Скинути налаштування" (Reset) потім знову налаштуйте |
| Знош флеші | Рідко; NVS сам керує wear leveling |
| Неправильна плата/партиції | Переконайтеся `lolin_c3_mini` board + `partitions.csv` |

---

### Проблеми з пінгами/репортингом

#### Пінги не надсилаються (Reporting УВІМКНЕНО)
| Причина | Вирішення |
|---------|-----------|
| WiFi не підключено | Перевірте серіал: "WiFi connected, IP=..." |
| URL невалідний | Перевірте в порталі конфігурації, має бути http:// або https:// |
| Endpoint блокує | Перевірте firewall, спробуйте `curl -v <URL>` з ПК |
| Помилка сертифіката | Використовує `setInsecure()` — приймає self-signed |

#### Пінги падають (Timeout/Error)
| Серійний лог | Причина | Вирішення |
|--------------|---------|-----------|
| `HTTP ping failed: -1` | Connection timeout | Перевірте URL доступний, firewall, DNS |
| `HTTP ping returned status 404` | Неправильний endpoint | Перевірте URL шлях |
| `HTTP ping returned status 500` | Помилка сервера | Перевірте логи сервера |
| `WiFi is disconnected` | WiFi відвалилося | Auto-reconnect увімкнено, зачекайте |

#### Пінги занадто часті / не 60с
- Drift-corrected через `millis()` — має бути точно 60с
- Якщо WiFi перепідключилося, наступний пінг вирівнюється до 60с межі
- Немає burst після довгого відключення

---

### Проблеми з прошивкою

#### "Could not open port" / "Port busy"
| Причина | Вирішення |
|---------|-----------|
| Серійний монітор відкритий | Закрийте PlatformIO monitor / PuTTY / screen |
| Інший процес використовує порт | `lsof /dev/ttyACM0` → kill процес |
| Permission denied | `sudo usermod -a -G dialout $USER` → перелогіньтеся |
| Неправильний порт | Перевірте `ls /dev/tty*` — спробуйте ACM0, ACM1, USB0 |

#### "Failed to connect to ESP32-C3"
| Причина | Вирішення |
|---------|-----------|
| Не в bootloader | Затисніть BOOT, натисніть RST, відпустіть BOOT |
| Неправильний baud | Використовуйте 921600 (або 115200 якщо нестабільно) |
| Поганий USB кабель | Використовуйте кабель **з даними** (не тільки зарядка) |
| Відсутній драйвер | Встановіть CP210x / CH340 / ESP32 USB-JTAG драйвери |

#### Прошивка завершилась але пристрій не завантажується
| Причина | Вирішення |
|---------|-----------|
| Неправильна адреса флешу | Використовуйте 0x10000 для firmware.bin |
| Відсутній bootloader | Прошейте всі 4 файли (bootloader, partitions, boot_app0, firmware) |
| Неправильний board config | Переконайтеся `board = lolin_c3_mini` в platformio.ini |

---

### Проблеми з серійним монітором

#### Сміття символів
| Причина | Вирішення |
|---------|-----------|
| Неправильний baud | Встановіть **115200** (не 9600, 74880, тощо) |
| Line ending | Встановіть **LF** або **CRLF** (не CR) |
| Кодування | UTF-8 в терміналі |

#### Жодного виводу
| Причина | Вирішення |
|---------|-----------|
| Пристрій не живлений | Перевірте USB кабель, спробуйте інший порт |
| Bootloader режим | Синій LED ВИМКНЕНИЙ, не мигає — нормально для bootloader |
| USB-JTAG vs UART | SuperMini використовує USB-Serial/JTAG — спробуйте обидва порти |

---

### Проблеми з залізом

#### Синій LED ніколи не світить
| Причина | Вирішення |
|---------|-----------|
| GPIO 8 інший | Деякі клони використовують інший пін LED — перевірте схему |
| LED дефектний | Виміряйте 3.3V на аноді LED коли ON |
| Active HIGH | Рідко — код припускає active LOW |

#### Кнопка BOOT не працює
| Причина | Вирішення |
|---------|-----------|
| GPIO 9 інший | Перевірте варіант плати |
| Кнопка застрягла | Прочистіть, перевірте на наявність замкнення |
| Немає pull-up | Код використовує `INPUT_PULLUP` — має працювати |

#### Пристрій гарячий
| Причина | Вирішення |
|---------|-----------|
| Коротке замикання | Перевірте на наявність замкнень, пошкоджених компонентів |
| Неправильна напруга | Тільки 5V (USB-C) або 3.3V — ніколи 12V! |
| TX power занадто високий | Код ставить 8.5 dBm — безпечно для SuperMini |

---

### Factory Reset

#### Через Web (якщо доступний)
1. Відкрийте сторінку конфігурації (`/` або `http://<IP>/`)
2. Натисніть **"Скинути налаштування"**
3. Підтвердьте **"Так, скинути"**
4. Пристрій перезавантажиться в Config AP

#### Через кнопку (якщо немає WiFi)
1. Вимкніть живлення
2. Затисніть кнопку BOOT
3. Увімкніть живлення (тримайте BOOT)
4. Відпустіть через 3 секунди
5. Пристрій входить в Config AP режим

#### Через esptool (повне стирання)
```bash
esptool.py --chip esp32c3 --port /dev/ttyACM0 erase_flash
# Потім знову прошейте всі 4 бінарники
```

---

### Довідка по логам

#### Нормальний запуск (налаштований)
```
[INFO] Booting Svitlobot/1.0
[INFO] Reset reason: 1 (POWERON)
[INFO] Connecting to WiFi SSID: MyNetwork
[INFO] WiFi connected, IP=192.168.1.42
[INFO] Station TX power set to 8.5 dBm
[INFO] Web server started in STA mode
[INFO] Status reporting enabled
[INFO] Sending HTTP GET ping to https://...
[INFO] HTTP ping returned status 200
```

#### Нормальний запуск (без конфігурації)
```
[INFO] Booting Svitlobot/1.0
[INFO] Reset reason: 1 (POWERON)
[INFO] NVS configuration is missing or unreadable; using defaults
[INFO] BOOT button is LOW at startup; forcing configuration AP
[INFO] Configuration AP started: SSID=Svitlobot detector, IP=192.168.4.1
```

#### Помилка: AP Failed
```
[ERROR] Failed to start configuration AP
[WARN] Retrying configuration AP startup
```

#### WiFi перепідключення
```
[WARN] WiFi disconnected; automatic reconnect is enabled
[INFO] WiFi connected, IP=192.168.1.42
[INFO] Status reporting enabled
```

---

### Отримання допомоги

1. **Перевірте серійні логи** на 115200 baud
2. **Запишіть:** стан LED, WiFi статус, точні повідомлення помилок
3. **Пошукайте** в [GitHub Issues](https://github.com/smscat/svitlobot/issues)
4. **Створіть новий issue** з:
   - Hardware: ESP32-C3 SuperMini / клон
   - Версія прошивки (з серійного boot логу)
   - Кроки для відтворення
   - Уривок серійного логу
   - Очікувана vs фактична поведінка

---

<a id="english-version"></a>

## 🇬🇧 English Version

### Quick Diagnostic

| Symptom | Likely Cause | Quick Test |
|---------|--------------|------------|
| Blue LED ON solid | Config AP mode active | Connect to "Svitlobot detector" WiFi |
| Blue LED OFF | Normal (connected or trying) | Check serial monitor |
| Blue LED Blinking 500ms | Error state (no config, AP failed) | Check serial for "Failed to start configuration AP" |
| No serial output | Wrong baud / port / cable | Try 115200, check USB cable has data lines |

---

### WiFi Issues

#### "Svitlobot detector" Not Visible
| Cause | Fix |
|-------|-----|
| Device not in AP mode | Hold BOOT >5s, or power cycle with BOOT held |
| WiFi hardware issue | Check serial: "Failed to start configuration AP" |
| Channel conflict | Try different location, AP uses channel 1 |

#### Can't Connect to Config Portal
| Cause | Fix |
|-------|-----|
| Wrong IP | Use `http://192.168.4.1/` (trailing slash) |
| DNS not working | Try IP directly, not hostname |
| Browser cache | Clear cache, try incognito/private mode |
| Phone uses 5GHz | Phone must use 2.4GHz to see AP |

#### Won't Connect to My WiFi
| Cause | Fix |
|-------|-----|
| 5GHz network | ESP32-C3 only supports **2.4 GHz** |
| Wrong password | Re-enter in config portal, check caps lock |
| Special chars in password | Avoid `"` `'` `\` `;` or use web UI (handles escaping) |
| MAC filtering | Add device MAC to router whitelist |
| Hidden SSID | Unhide SSID or enter manually |
| Router channel 12-13 | Use channel 1–11 (regulatory) |

#### Keeps Disconnecting
| Cause | Fix |
|-------|-----|
| Weak signal | Move closer, check antenna not blocked by case |
| Router power save | Disable "WiFi power save" or "WMM" on router |
| IP conflict | Restart router, check DHCP pool |
| Channel interference | Set router to fixed channel 1, 6, or 11 |

---

### Config Portal Issues

#### Page Won't Load
| Cause | Fix |
|-------|-----|
| Not connected to AP | Verify WiFi "Svitlobot detector" connected |
| IP changed | Try `http://192.168.4.1/` or check serial for AP IP |
| Browser blocks HTTP | Allow insecure localhost in browser settings |

#### Form Submission Fails
| Error | Cause | Fix |
|-------|-------|-----|
| "Помилка конфігурації" | Invalid input | Check: SSID 1-32 chars, URL starts with http:// or https:// |
| "Помилка збереження" | NVS write failed | Power cycle, try again; NVS may be corrupted |
| Page redirects to `/` | Success! | Device rebooting, wait 10s |

#### Settings Not Saved After Reboot
| Cause | Fix |
|-------|-----|
| NVS corruption | Use "Скинути налаштування" (Reset) then reconfigure |
| Flash wear | Rare; NVS handles wear leveling |
| Wrong board/partition | Ensure `lolin_c3_mini` board + `partitions.csv` |

---

### Ping/Reporting Issues

#### No Pings Sent (Reporting ON)
| Cause | Fix |
|-------|-----|
| WiFi not connected | Check serial: "WiFi connected, IP=..." |
| URL invalid | Verify in config portal, must be http:// or https:// |
| Endpoint blocks | Check firewall, try `curl -v <URL>` from PC |
| Certificate error | Uses `setInsecure()` — accepts self-signed |

#### Pings Fail (Timeout/Error)
| Serial Log | Cause | Fix |
|------------|-------|-----|
| `HTTP ping failed: -1` | Connection timeout | Check URL reachable, firewall, DNS |
| `HTTP ping returned status 404` | Wrong endpoint | Verify URL path |
| `HTTP ping returned status 500` | Server error | Check server logs |
| `WiFi is disconnected` | WiFi dropped | Auto-reconnect enabled, wait |

#### Pings Too Frequent / Not 60s
- Drift-corrected using `millis()` — should be exactly 60s
- If WiFi reconnects, next ping aligns to 60s boundary
- No burst after long disconnect

---

### Flashing Issues

#### "Could not open port" / "Port busy"
| Cause | Fix |
|-------|-----|
| Serial monitor open | Close PlatformIO monitor / PuTTY / screen |
| Another process using port | `lsof /dev/ttyACM0` → kill process |
| Permission denied | `sudo usermod -a -G dialout $USER` → relogin |
| Wrong port | Check `ls /dev/tty*` — try ACM0, ACM1, USB0 |

#### "Failed to connect to ESP32-C3"
| Cause | Fix |
|-------|-----|
| Not in bootloader | Hold BOOT, press RST, release BOOT |
| Wrong baud | Use 921600 (or 115200 if unstable) |
| Bad USB cable | Use cable with **data lines** (not charge-only) |
| Driver missing | Install CP210x / CH340 / ESP32 USB-JTAG drivers |

#### Flash Completes But Device Doesn't Boot
| Cause | Fix |
|-------|-----|
| Wrong flash address | Use 0x10000 for firmware.bin |
| Missing bootloader | Flash all 4 files (bootloader, partitions, boot_app0, firmware) |
| Wrong board config | Ensure `board = lolin_c3_mini` in platformio.ini |

---

### Serial Monitor Issues

#### Garbage Characters
| Cause | Fix |
|-------|-----|
| Wrong baud | Set **115200** (not 9600, 74880, etc.) |
| Line ending | Set to **LF** or **CRLF** (not CR) |
| Encoding | UTF-8 in terminal |

#### No Output At All
| Cause | Fix |
|-------|-----|
| Device not powered | Check USB cable, try different port |
| Bootloader mode | Blue LED OFF, not blinking — normal for bootloader |
| USB-JTAG vs UART | SuperMini uses USB-Serial/JTAG — try both ports |

---

### Hardware Issues

#### Blue LED Never Lights
| Cause | Fix |
|-------|-----|
| GPIO 8 different | Some clones use different LED pin — check schematic |
| LED defective | Measure 3.3V at LED anode when ON |
| Active HIGH | Rare — code assumes active LOW |

#### BOOT Button Doesn't Work
| Cause | Fix |
|-------|-----|
| GPIO 9 different | Check board variant |
| Button stuck | Clean, check for solder bridge |
| No pull-up | Code uses `INPUT_PULLUP` — should work |

#### Device Gets Hot
| Cause | Fix |
|-------|-----|
| Short circuit | Check for solder bridges, damaged components |
| Wrong voltage | Only 5V (USB-C) or 3.3V — never 12V! |
| TX power too high | Code sets 8.5 dBm — safe for SuperMini |

---

### Factory Reset

#### Via Web (if accessible)
1. Open config page (`/` or `http://<IP>/`)
2. Click **"Скинути налаштування"**
3. Confirm **"Так, скинути"**
4. Device reboots to Config AP

#### Via Button (if no WiFi)
1. Power off
2. Hold BOOT button
3. Power on (keep holding BOOT)
4. Release after 3 seconds
5. Device enters Config AP mode

#### Via esptool (complete erase)
```bash
esptool.py --chip esp32c3 --port /dev/ttyACM0 erase_flash
# Then re-flash all 4 binaries
```

---

### Log Reference

#### Normal Boot (Configured)
```
[INFO] Booting Svitlobot/1.0
[INFO] Reset reason: 1 (POWERON)
[INFO] Connecting to WiFi SSID: MyNetwork
[INFO] WiFi connected, IP=192.168.1.42
[INFO] Station TX power set to 8.5 dBm
[INFO] Web server started in STA mode
[INFO] Status reporting enabled
[INFO] Sending HTTP GET ping to https://...
[INFO] HTTP ping returned status 200
```

#### Normal Boot (No Config)
```
[INFO] Booting Svitlobot/1.0
[INFO] Reset reason: 1 (POWERIN)
[INFO] NVS configuration is missing or unreadable; using defaults
[INFO] BOOT button is LOW at startup; forcing configuration AP
[INFO] Configuration AP started: SSID=Svitlobot detector, IP=192.168.4.1
```

#### Error: AP Failed
```
[ERROR] Failed to start configuration AP
[WARN] Retrying configuration AP startup
```

#### WiFi Reconnect
```
[WARN] WiFi disconnected; automatic reconnect is enabled
[INFO] WiFi connected, IP=192.168.1.42
[INFO] Status reporting enabled
```

---

### Getting Help

1. **Check serial logs** at 115200 baud
2. **Note**: LED state, WiFi status, exact error messages
3. **Search** [GitHub Issues](https://github.com/smscat/svitlobot/issues)
4. **Open new issue** with:
   - Hardware: ESP32-C3 SuperMini / clone
   - Firmware version (from serial boot log)
   - Steps to reproduce
   - Serial log snippet
   - Expected vs actual behavior