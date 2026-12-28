# Parking Sensor (Sensor and Actuator)

An Arduino Uno reads an HC-SR04 ultrasonic sensor every 200 ms.
An LED and a buzzer respond to the measured distance.

| Distance | LED | Buzzer |
|---|---|---|
| Over 30 cm, or no echo | Off | Off |
| Over 10 cm, up to 30 cm | On | Short beeps |
| 10 cm or less | On | Continuous tone |

## Components
Arduino Uno, HC-SR04, red LED, 220 Ω resistor, buzzer

## Wiring diagram
![Wiring diagram](wiring.png)

| Part pin | Arduino pin |
|---|---|
| Sensor VCC / GND | 5V / GND |
| Sensor TRIG / ECHO | 9 / 10 |
| LED long leg (through 220 Ω) / short leg | 7 / GND |
| Buzzer + / - | 6 / GND |

## How to run
1. Create a new Arduino Uno project on wokwi.com.
2. Paste `sketch.ino` and `diagram.json` into the matching tabs.
3. Press Play.
4. Click the sensor and move the distance slider.
5. Watch the LED, buzzer and Serial Monitor.

## Decisions
- **200 ms interval:** responds quickly without reading nonstop.
- **millis() instead of delay():** the loop is not blocked between readings.
- **30 cm and 10 cm limits:** give separate warning and danger levels.
- **Simulator:** no physical hardware is needed.
