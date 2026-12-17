# ESP32 C4–A4 Music Keyboard

An interactive 6-key musical button keyboard built on an **ESP32 DevKit V1** with a **16x2 LCD** display, **LED** indicator, and **buzzer** to play notes from **C4 to A4**, simulated in Wokwi.

**Wokwi Simulation:** [https://wokwi.com/projects/483638509034578945](https://wokwi.com/projects/483638509034578945)

---

## Features
* Plays six musical notes on button press: **C4 (262 Hz)**, **D4 (294 Hz)**, **E4 (330 Hz)**, **F4 (349 Hz)**, **G4 (392 Hz)**, and **A4 (440 Hz)**.
* Displays the active note name and frequency in Hz on the **16x2 LCD**, and logs playback details over Serial (`115200` baud).
* Lights up a status LED while a note is held.
* Uses internal pull-up resistors (`INPUT_PULLUP`) on the note button GPIOs.

---

## Components
* **1x** ESP32 DevKit V1 (`wokwi-esp32-devkit-v1`)
* **6x** Pushbuttons (`wokwi-pushbutton`) for `C4`, `D4`, `E4`, `F4`, `G4`, and `A4`
* **1x** 16x2 LCD Display (`wokwi-lcd1602`)
* **1x** Potentiometer (`wokwi-potentiometer`) for LCD contrast (`V0`)
* **1x** Buzzer (`wokwi-buzzer`)
* **1x** LED (`wokwi-led`)
* **2x** 220 Ω Resistors (`wokwi-resistor`)

---

## Pin Mapping

### Note Buttons (Active LOW with `INPUT_PULLUP`)
| Note | Frequency | Pushbutton ID | ESP32 Pin |
| :--- | :--- | :--- | :--- |
| **C4** | 262 Hz | `btn_c4` | `D13` (GPIO 13) |
| **D4** | 294 Hz | `btn_d4` | `D12` (GPIO 12) |
| **E4** | 330 Hz | `btn_e4` | `D14` (GPIO 14) |
| **F4** | 349 Hz | `btn_f4` | `D27` (GPIO 27) |
| **G4** | 392 Hz | `btn_g4` | `D26` (GPIO 26) |
| **A4** | 440 Hz | `btn_a4` | `D25` (GPIO 25) |

### LCD, Buzzer & LED
| Signal / Function | Component Pin | ESP32 Pin | Notes |
| :--- | :--- | :--- | :--- |
| LCD Register Select | `lcd1:RS` | `D18` (GPIO 18) | |
| LCD Enable | `lcd1:E` | `D5` (GPIO 5) | |
| LCD Data 4 | `lcd1:D4` | `D23` (GPIO 23) | 4-bit mode |
| LCD Data 5 | `lcd1:D5` | `D22` (GPIO 22) | 4-bit mode |
| LCD Data 6 | `lcd1:D6` | `D21` (GPIO 21) | 4-bit mode |
| LCD Data 7 | `lcd1:D7` | `D19` (GPIO 19) | 4-bit mode |
| Buzzer Signal | `buzzer1:1` | `D16` (GPIO 16) | `buzzer1:2` to `GND` |
| Note Indicator LED | `led_note:A` | `D17` (GPIO 17) | Via 220 Ω resistor to `GND` |

---

## How to Run in Wokwi
1. Open the project in Wokwi: [https://wokwi.com/projects/483638509034578945](https://wokwi.com/projects/483638509034578945).
2. Make sure `diagram.json` and `sketch.ino` are in place.
3. Click **Start Simulation** and click inside the canvas if browser audio needs activation.
4. Press and hold any note button (`C4`–`A4`) to hear the tone and see the readout on the LCD and Serial Monitor.

---

## Author
**PRANESH Mugkundhan**
