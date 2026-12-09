# STL Files — Print Guide / STL файли — Гід по друку

[**🇬🇧 English version**](#english-version)

---

## 🇺🇦 Українська версія

### Файли

| Файл | Опис | К-сть |
|------|------|-------|
| `Body.stl` | Основний корпус з витином під USB-C | 1 |
| `Cover.stl` | Кришка, snap-fit засувка | 1 |
| `Button.stl` | Накладка на кнопку BOOT | 1 |

![3D модель корпусу](../../img/model.png)
![Надруковані деталі корпусу та плата](../photos/all_parts.jpg)

### Рекомендовані налаштування друку

| Параметр | Значення |
|----------|----------|
| **Матеріал** | PLA, PETG, або ABS |
| **Сопло** | 0.4 мм |
| **Висота шару** | 0.10 – 0.16 мм |
| **Інфіл** | 20–30% (gyroid або cubic) |
| **Кількість периметрів** | 3–4 |
| **Верх/Низ шари** | 4–6 |
| **Підтримки** | **Не потрібні** |
| **Приліплення до столу** | Brim (5–10 мм) для Body |
| **Швидкість друку** | 40–60 мм/с |
| **Температура (PLA)** | 200–210°C сопло, 60°C стіл |
| **Температура (PETG)** | 230–240°C сопло, 70–80°C стіл |
| **Температура (ABS)** | 240–250°C сопло, 90–100°C стіл (рекомендовано обгороджений друкар) |

### Орієнтація

Усі частини розроблені для друку **плоско на столі** як орієнтовані в STL.

- **Body.stl**: Велика грань вниз (витин USB-C вгору)
- **Cover.stl**: Велика грань вниз (внутрішня сторона вгору)
- **Button.stl**: Плоска сторона вниз

### Пост-обробка

1. **Зніміть brim** з Body
2. **Перевірте засіл** Cover на Body — має щелкати надійно
3. **Перевірте Button** — насадка на BOOT кнопку, має натискатися плавно
4. **Опціонально:** Легке шкуркування snap-fit засувок якщо занадто туго

![Примірка плати в корпус](../photos/in_box_with_cover.jpg)
![Закриття кришки](../photos/cover_closing.jpg)

### Розміри (приблизно)

| Частина | Д × Ш × В |
|---------|-----------|
| Body | 42 × 28 × 18 мм |
| Cover | 42 × 28 × 4 мм |
| Button | 12 × 8 × 6 мм |

### Проєктні особливості

- **Підтримки не потрібні** — всі нависи ≤45°
- **Толеранти snap-fit** налаштовані для 0.4мм сопла
- **Витин USB-C** підходить для стандартної SuperMini плати
- **Накладка на кнопку** додає 4мм висоти для легшого натискання
- **Вентиляційні щілини** в Body для тепловідведення

### Вирішення проблем

| Проблема | Вирішення |
|----------|-----------|
| Кришка занадто вільна | Збільште horizontal expansion +0.1мм, або додайте 1 периметр |
| Кришка занадто туга | Зменште horizontal expansion -0.1мм, шкуркуйте snap засувки |
| Кнопка не натискається | Перевірте вирівнювання BOOT кнопки, шкуркуйте низ Button накладки |
| Вигин (ABS) | Використовуйте обгороджений друкар, збільште температуру столу, додайте brim |
| Погане злиплення шарів (PETG) | Збільште температуру сопла +5°C, зменште швидкість друку |

### Джерельні файли

Оригінальні CAD файли (якщо є) можна додати тут:
- `Body.step` / `Body.f3d`
- `Cover.step` / `Cover.f3d`
- `Button.step` / `Button.f3d`

### Ліцензія

Та сама що й прошивка: **GPL-3.0** — дивіться кореневий [LICENSE](../LICENSE).

---

<a id="english-version"></a>

## 🇬🇧 English Version

### Files

| File | Description | Qty |
|------|-------------|-----|
| `Body.stl` | Main enclosure with USB-C cutout | 1 |
| `Cover.stl` | Top cover, snap-fit | 1 |
| `Button.stl` | BOOT button extender | 1 |

![3D model of case](../../img/model.png)
![Printed case parts and board](../photos/all_parts.jpg)

### Recommended Print Settings

| Parameter | Value |
|-----------|-------|
| **Material** | PLA, PETG, or ABS |
| **Nozzle** | 0.4 mm |
| **Layer Height** | 0.10 – 0.16 mm |
| **Infill** | 20–30% (gyroid or cubic) |
| **Wall Loops** | 3–4 |
| **Top/Bottom Layers** | 4–6 |
| **Supports** | **None required** |
| **Build Plate Adhesion** | Brim (5–10 mm) for Body |
| **Print Speed** | 40–60 mm/s |
| **Temperature (PLA)** | 200–210°C nozzle, 60°C bed |
| **Temperature (PETG)** | 230–240°C nozzle, 70–80°C bed |
| **Temperature (ABS)** | 240–250°C nozzle, 90–100°C bed (enclosure recommended) |

### Orientation

All parts designed to print **flat on build plate** as-oriented in STL.

- **Body.stl**: Large face down (USB-C cutout facing up)
- **Cover.stl**: Large face down (inner side up)
- **Button.stl**: Flat side down

### Post-Processing

1. **Remove brim** from Body
2. **Test fit** Cover onto Body — should snap securely
3. **Test Button** — press fit over BOOT button, should actuate smoothly
4. **Optional**: Light sanding on snap-fit tabs if too tight

![Test fitting board in case](../photos/in_box_with_cover.jpg)
![Closing the cover](../photos/cover_closing.jpg)

### Dimensions (approx)

| Part | L × W × H |
|------|-----------|
| Body | 42 × 28 × 18 mm |
| Cover | 42 × 28 × 4 mm |
| Button | 12 × 8 × 6 mm |

### Design Notes

- **No supports needed** — all overhangs ≤45°
- **Snap-fit tolerances** tuned for 0.4mm nozzle
- **USB-C cutout** fits standard SuperMini board
- **Button extender** adds 4mm height for easier press
- **Ventilation slots** in Body for heat dissipation

### Troubleshooting

| Issue | Fix |
|-------|-----|
| Cover too loose | Increase horizontal expansion +0.1mm, or add 1 more wall loop |
| Cover too tight | Decrease horizontal expansion -0.1mm, sand snap tabs |
| Button doesn't press | Check BOOT button alignment, sand Button extender bottom |
| Warping (ABS) | Use enclosure, increase bed temp, add brim |
| Layer adhesion (PETG) | Increase nozzle temp +5°C, slow down print speed |

### Source Files

Original CAD files (if available) can be added here:
- `Body.step` / `Body.f3d`
- `Cover.step` / `Cover.f3d`
- `Button.step` / `Button.f3d`

### License

Same as firmware: **GPL-3.0** — see root [LICENSE](../LICENSE).