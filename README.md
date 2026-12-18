# Smart Classroom – ESP32 People Counter and Noise Monitor

UFAR · Project S1 – Digital Manufacturing · 2026–2027

An ESP32-based prototype that counts people entering and leaving a classroom with two laser beams, shows the count on a 16×2 I2C LCD, and warns about noise with a microphone, LEDs and a buzzer.

## Team

| Member | Area |
| --- | --- |
| Aziz Sergey | Microcontroller and system setup |
| Susanna Hakobyan | People-counting system |
| Anna Goqoryan | Noise detection system |
| Hasmik Ananyan | Visual indicators and output (LCD, LEDs) |
| Mariam Arabachyan | Circuit assembly and integration |

## Hardware

- ESP32 development board (ESP32-WROOM-32, USB-C)
- 2 × KY-008 laser module (650 nm) and 2 × laser receiver module
- MAX4466 electret microphone amplifier
- 16×2 LCD with PCF8574 I2C adapter (address 0x27)
- Green LED, red LED, active buzzer, breadboard, jumper wires

## Pin map

| Device | ESP32 pin |
| --- | --- |
| Laser receiver S1 | GPIO 16 |
| Laser receiver S2 | GPIO 17 |
| LCD SDA / SCL | GPIO 18 / GPIO 19 |
| Microphone OUT | GPIO 34 |
| Red LED | GPIO 25 |
| Green LED | GPIO 26 |
| Buzzer | GPIO 23 |

## Code

- `people_counter/people_counter.ino` – counts entries and exits by the order in which the two beams are interrupted and shows the number on the LCD.
- `noise_monitor/noise_monitor.ino` – reads the microphone through the ADC, prints values to the Serial Monitor (115200 baud), and drives the green/red LEDs and the buzzer.

## How to run

1. Install the Arduino IDE and add the ESP32 board package (Boards Manager → "esp32" by Espressif Systems).
2. Install the `LiquidCrystal_I2C` library (Library Manager).
3. Open one of the `.ino` files, select the ESP32 Dev Module board and the correct port.
4. Click Upload. For the noise monitor, open the Serial Monitor at 115200 baud.
