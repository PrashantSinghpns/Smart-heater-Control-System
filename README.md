# ESP32 thermostat simulation

[![Firmware checks](https://github.com/PrashantSinghpns/Smart-heater-Control-System/actions/workflows/ci.yml/badge.svg?branch=main)](https://github.com/PrashantSinghpns/Smart-heater-Control-System/actions/workflows/ci.yml)

![DHT22 temperature input, ESP32 controller and simulated relay with demand bar](docs/system.png)

*AI-generated concept illustration. Use the project pin map for connections.*

A DHT22 feeds a FreeRTOS queue. The ESP32 switches a simulated relay, displays the temperature on a 16×2 LCD and signals sensor faults or overheating with a red LED and buzzer. A ten-segment bar represents heat demand.

**Simulation only.** The relay switches the bar graph. This project has no independent thermal protection and is unsuitable for controlling a real heater.

## Try it

1. Create an ESP32 project in Wokwi. Copy [sketch.ino](sketch.ino), [thermostat.h](thermostat.h), [diagram.json](diagram.json) and [libraries.txt](libraries.txt) into it. The [original simulation](https://wokwi.com/projects/437554051715852289) may use older firmware.
2. Start the simulation and click the DHT22. Hold each reading for at least three seconds.
3. Follow this sequence and compare the LCD with the 115200 baud serial log.

| Reading | Expected state | Relay |
|---|---|---|
| 35.8 °C at startup | IDLE | Off |
| 22 °C | HEATING, six bars | On |
| 27.5 °C while warming | HEATING | On |
| 28 °C | IDLE | Off |
| 27.5 °C while cooling | IDLE | Off |
| 27 °C | HEATING | On |
| 45 °C, then 22 °C | OVERHEAT until reset | Off |

The [control policy](thermostat.h) uses a 1 °C hysteresis band. The sensor task samples every 2.2 seconds. Only the Arduino loop owns the outputs. A missing sample for five seconds, NaN or a reading outside −40 to 80 °C triggers SENSOR FAULT. Valid readings allow recovery unless an overheat trip is latched. The timeout depends on the loop continuing to run.

## Simulator pin map

| Function | ESP32 GPIO |
|---|---|
| DHT22 data | 18 |
| LCD at 0x27, SDA / SCL | 21 / 22 |
| [Relay](https://docs.wokwi.com/parts/wokwi-relay-module#operation) IN, COM to NO assumed LOW | 26 |
| Alarm LED / normal LED / buzzer | 13 / 25 / 27 |
| Bar A1 through A10 | 2, 4, 5, 12, 14, 15, 16, 17, 19, 23 |

Build locally with PlatformIO Core using `pio run`. The host tests exercise the control policy independently of Wokwi. Verify relay contact polarity and display behaviour in the simulator separately.

The Wokwi layout credits Naitik Pahwa in [diagram.json](diagram.json).

## Run the host tests

From the repository root with GCC installed

```sh
g++ -std=c++11 -Wall -Wextra -Werror tests/test.cpp -o check.out
./check.out
```
