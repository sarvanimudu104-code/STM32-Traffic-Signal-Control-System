# Wiring table

| STM32 Blue Pill pin | Connected component | Notes |
|---|---|---|
| PA0 | Red LED anode | LED cathode connects to GND through a 220 Ω resistor. |
| PA1 | Yellow LED anode | LED cathode connects to GND through a 220 Ω resistor. |
| PA2 | Green LED anode | LED cathode connects to GND through a 220 Ω resistor. |
| PA3 | Piezo buzzer positive pin | The buzzer negative pin connects to GND. |
| PC13 | Pedestrian button | Active LOW; the other button contact connects to GND. Also shared with the onboard LED. |
| PC14 | Emergency button | Active LOW; the other button contact connects to GND. |
| PB6 | LCD SCL | I²C clock. |
| PB7 | LCD SDA | I²C data. |
| 5V | LCD VCC | LCD power. |
| GND | LCD GND, buzzer negative, button contacts, LED resistor network | Common ground. |

## LCD configuration

The code creates the LCD as `LiquidCrystal_I2C lcd(0x27, 16, 2)`: address `0x27`, 16 columns, and 2 rows.

## Notes

- The buttons use `INPUT_PULLUP`; a press reads as `LOW`.
- The Wokwi piezo buzzer uses pin 1 as negative and pin 2 as positive. The diagram connects pin 1 to GND and pin 2 to PA3.
- The simulation uses no serial communication.
