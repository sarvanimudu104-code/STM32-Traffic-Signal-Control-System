# Smart Traffic Signal Control System using STM32 Blue Pill

An STM32 Blue Pill traffic-light controller simulated in Wokwi. It drives red, yellow, and green LEDs, displays status on a 16×2 I²C LCD, and accepts pedestrian and emergency requests during the normal green phase.

## Features

- Normal green → yellow → red traffic-light cycle
- Pedestrian request queued during green
- Emergency request takes priority over a queued pedestrian request
- LCD status messages and piezo-buzzer alerts
- Wokwi circuit configuration included

## Hardware

| Component | Quantity |
|---|---:|
| STM32 Blue Pill (STM32F103C8T6) | 1 |
| Red, yellow, and green LEDs | 3 |
| 220 Ω resistors | 3 |
| Push buttons | 2 |
| Piezo buzzer | 1 |
| 16×2 I²C LCD | 1 |

See [the full component list](Components_list.md) and [wiring table](wiring_table.md).

## Pin mapping

| STM32 pin | Connection |
|---|---|
| PA0 | Red LED |
| PA1 | Yellow LED |
| PA2 | Green LED |
| PA3 | Piezo buzzer (+) |
| PC13 | Pedestrian button |
| PC14 | Emergency button |
| PB6 | LCD SCL |
| PB7 | LCD SDA |

The buttons use `INPUT_PULLUP`: pressing a button connects its input to GND. PC13 is also the Blue Pill's onboard LED pin, so the onboard LED may change state when the pedestrian button is pressed.

## Current behavior

The implementation uses blocking delays. It samples both buttons only while the normal green phase is active:

- A pedestrian request is stored and is served after green completes.
- An emergency request ends the green wait early, then runs a two-second yellow transition followed by emergency mode.
- If both requests are detected during green, emergency mode runs first and the queued pedestrian crossing follows.
- Inputs are not sampled during normal yellow/red, pedestrian mode, emergency mode, startup, or completion-message delays.

The normal timings are green: 8 s, yellow: 3 s, and red: 5 s. Pedestrian mode beeps for 8 s. Emergency mode uses a 2 s yellow transition and a 6 s buzzer period.

See [Working_Principle.md](Working_Principle.md) for the full sequence.

## Run the simulation

1. Open the project in Wokwi and use [diagram.json](diagram.json) as the circuit configuration.
2. Ensure the Wokwi library list includes `LiquidCrystal_I2C` from [libraries.txt](libraries.txt).
3. Run [Sketch.ino](Sketch.ino) for an STM32 Blue Pill.
4. During green, press PC13 for a pedestrian request or PC14 for an emergency request.

The LCD is configured at I²C address `0x27`. Serial communication is not used; the diagram contains no Serial Monitor wiring.

## Project files

```text
STM32-traffic-light-system/
├── README.md
├── Sketch.ino
├── diagram.json
├── libraries.txt
├── Components_list.md
├── wiring_table.md
├── Working_Principle.md
├── STM32 Smart Traffic Signal Project Report.pdf
├── circuit_diagram/
│   ├── Circuit.png
│   └── Schematic_diagram.png
└── Results/
    ├── Emergency_end.png
    ├── Green_LED.png
    ├── Pedestrian_end.png
    ├── pushbutton_1.png
    ├── Pushbutton_2.png
    ├── Red_LED.png
    └── Yellow_LED.png
```

## Circuit and results

![Circuit diagram](circuit_diagram/Circuit.png)

![Green phase result](Results/Green_LED.png)

Additional screenshots are in [Results](Results), and the design summary is available in the [project report](STM32%20Smart%20Traffic%20Signal%20Project%20Report.pdf).

## Tools used

- STM32 Blue Pill
- Arduino framework / Embedded C++
- Wokwi simulator
- `LiquidCrystal_I2C` library

## License

No license has been selected for this repository.
