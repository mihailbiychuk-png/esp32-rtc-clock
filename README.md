# ESP32 RTC Clock

Simple digital clock based on ESP32, DS1302 RTC and LCD1602 (HD44780 + PCF8574).

![Prototype](docs/images/prototype.jpg)

---

## Features

- Real-time clock using DS1302
- Time displayed on LCD1602
- Four buttons for setting hours and minutes
- Custom LCD driver built on top of `esp-idf-lib`
- FreeRTOS tasks
- Component-based project structure

---

## Hardware

- ESP32 DevKit V1
- DS1302 RTC module
- LCD1602 + PCF8574 (I2C)
- 4 push buttons
- Breadboard

---

## Project structure

```
components/
│
├── lcd/
│   ├── lcd.c
│   └── lcd.h
│
├── clock/
│   ├── clock.c
│   └── clock.h
│
├── buttons/
│   ├── buttons.c
│   └── buttons.h

main/
```

---

## Wiring

| ESP32 | Module |
|--------|--------|
| GPIO21 | LCD SDA |
| GPIO22 | LCD SCL |
| GPIO18 | DS1302 CE |
| GPIO19 | DS1302 IO |
| GPIO23 | DS1302 CLK |
| GPIO13 | Minute + |
| GPIO33 | Minute - |
| GPIO32 | Hour + |
| GPIO34 | Hour - |

---

## Unique Schematics

<p align="center">
  <a href="docs/esp32-wroom-rtc-clock.pdf">
    <img src="docs/images/schematics.svg" width="650" alt="Принципиальная схема">
  </a>
  <br>
  <em>Link For full-fledged PDF</em>
</p>

---

## Photos

### Prototype

![Prototype](docs/images/prototype.jpg)

### RTC module

![RTC](docs/images/rtc.jpg)

---

## Software

- ESP-IDF v5.5
- FreeRTOS
- esp-idf-lib
    - hd44780
    - pcf8574
    - ds1302

---

## Lessons learned

During development I learned how to:

- build custom ESP-IDF components;
- work with callback-based drivers;
- communicate over I2C;
- interface with RTC chips;
- debug hardware wiring issues;
- structure an embedded project into reusable modules.

---

## Custom LCD Driver

Instead of using a ready-to-use LCD library, this project implements a custom LCD driver.

The driver:

- initializes the PCF8574 I/O expander;
- implements the `write_cb` callback required by the `hd44780` driver;
- maps HD44780 control/data pins to PCF8574 outputs;
- provides a simple API (`lcd_init()`, `lcd_print()`, `lcd_clear()`, `lcd_display()`) for the application layer.

This creates a clean hardware abstraction layer between the application and the LCD controller.

---

## Future improvements

- Alarm support
- PCB version