# Working principle

This document describes the behavior implemented in [Sketch.ino](Sketch.ino).

## Startup

The sketch configures the LEDs and buzzer as outputs, configures both buttons with `INPUT_PULLUP`, initializes the LCD, and displays `Traffic System` / `Starting...` for two seconds.

## Normal cycle

The normal sequence is:

1. Green for 8 seconds (`GREEN_TIME`)
2. Yellow for 3 seconds (`YELLOW_TIME`)
3. Red for 5 seconds (`RED_TIME`)

The LCD displays `GREEN` / `Vehicles Go`, `YELLOW` / `Slow Down`, and `RED` / `Vehicles Stop` for the respective phases.

## Requests and priority

The sketch polls PC13 and PC14 only during the normal green phase.

- Pressing PC13 stores a pedestrian request. Green continues until its 8-second period ends.
- Pressing PC14 stores an emergency request and ends the green wait early.
- If both requests are stored, emergency mode executes first, followed by pedestrian mode.
- Presses during startup, normal yellow/red, pedestrian mode, emergency mode, and status-message delays are not sampled by the current implementation.

## Pedestrian mode

After a stored pedestrian request, the sketch runs the normal 3-second yellow phase, changes to red, and displays `PEDESTRIAN` / `Walk`. The piezo buzzer alternates 200 ms on and 300 ms off for approximately 8 seconds. It then displays `Cross End` for 1.5 seconds and returns to green.

## Emergency mode

After a stored emergency request, the sketch runs yellow for 2 seconds, sets red, and displays `EMERGENCY` / `Priority`. The piezo buzzer sounds continuously at 1500 Hz for 6 seconds. It then displays `Emergency` / `Cleared` for 1.5 seconds and returns to green.

## Outputs

| Output | Function |
|---|---|
| Green LED | Vehicles may proceed. |
| Yellow LED | Vehicles should slow down. |
| Red LED | Vehicles must stop. |
| 16×2 I²C LCD | Shows the current state. |
| Piezo buzzer | Beeps in pedestrian mode and sounds continuously in emergency mode. |
