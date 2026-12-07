# Smart Waste Bin & Auto Fill-Level Monitoring

An ESP32-based smart waste bin with automatic lid operation and a local Wi-Fi web dashboard for live waste fill-level monitoring.

## Features

- Automatic lid opening when a hand is detected by Ultrasonic Sensor 1
- Automatic lid closing after a configurable delay
- Waste fill-level percentage using Ultrasonic Sensor 2
- Two green LEDs for normal bin status and two red LEDs for almost-full status
- Local Wi-Fi access point and responsive web dashboard
- Dashboard shows fill percentage, sensor distances, lid state, and LED state
- Manual open/close controls on the dashboard
- Serial Monitor diagnostics

## Hardware

- ESP32 DevKit board
- 2 × HC-SR04 ultrasonic sensors
- 1 × SG90 servo motor
- 2 × green LEDs
- 2 × red LEDs
- 2 × 1 kΩ resistors
- 2 × 2 kΩ resistors
- 2 × 220 Ω resistors
- 2 × 330 Ω resistors
- External regulated 5 V supply for the servo (recommended)
- Breadboard and jumper wires

## Pin mapping

| Function | ESP32 GPIO |
|---|---:|
| Hand sensor TRIG | 5 |
| Hand sensor ECHO (via divider) | 4 |
| Fill sensor TRIG | 19 |
| Fill sensor ECHO (via divider) | 18 |
| Servo signal | 23 |
| Green LED 1 | 27 |
| Green LED 2 | 25 |
| Red LED 1 | 26 |
| Red LED 2 | 33 |

**Pin conflict resolved:** GPIO23 is reserved for the servo. Red LED 2 uses GPIO33, matching the main diagram.

## Important electrical safety

1. HC-SR04 modules are normally powered from 5 V. Their ECHO output can be 5 V, which is not safe for an ESP32 GPIO.
2. Build one voltage divider for each ECHO output: 1 kΩ from ECHO to the GPIO junction, and 2 kΩ from the junction to GND. This reduces 5 V to approximately 3.3 V.
3. Power the SG90 from a suitable external regulated 5 V supply. Connect the external supply GND to ESP32 GND. Do not rely on the ESP32 3.3 V pin to power the servo.
4. Use a common ground for ESP32, sensors, and servo supply.
5. Check the servo's mechanical travel and adjust `SERVO_OPEN_ANGLE` and `SERVO_CLOSED_ANGLE` before attaching the lid firmly.

## Resistor list

| Ref | Value | Qty | Purpose |
|---|---:|---:|---|
| R1 | 1 kΩ | 1 | Sensor 1 ECHO divider, upper resistor |
| R2 | 2 kΩ | 1 | Sensor 1 ECHO divider, lower resistor |
| R3 | 1 kΩ | 1 | Sensor 2 ECHO divider, upper resistor |
| R4 | 2 kΩ | 1 | Sensor 2 ECHO divider, lower resistor |
| R5 | 220 Ω | 1 | Green LED 1 current limiting |
| R6 | 220 Ω | 1 | Red LED 1 current limiting |
| R7 | 330 Ω | 1 | Green LED 2 current limiting |
| R8 | 330 Ω | 1 | Red LED 2 current limiting |

The supplied diagram labels the total as 10 resistors, but its detailed inventory contains only R1–R8 (8 resistors). The implementation uses those 8 listed resistors; two additional resistors are not specified in the source diagram.

## Arduino IDE setup

1. Install Arduino IDE.
2. Add ESP32 board support using Espressif's Arduino-ESP32 installation instructions.
3. In Library Manager, install **ESP32Servo**.
4. Open `src/smart_waste_bin.ino`.
5. Select your ESP32 board and COM/serial port.
6. Upload the sketch.

## Wi-Fi dashboard

1. Power the ESP32.
2. On a phone or computer, connect to:
   - **Wi-Fi name:** `SmartWasteBin`
   - **Password:** `WasteBin123`
3. Open `http://192.168.4.1` in a browser.
4. The dashboard refreshes sensor data every second.

This is a local access-point dashboard; it does not require internet or a cloud account.

## Calibration

At the top of the sketch, set:

```cpp
const float BIN_HEIGHT_CM = 35.0;
const float HAND_OPEN_DISTANCE_CM = 20.0;
const float FULL_THRESHOLD_PERCENT = 80.0;
```

Measure from the fill sensor's face to the bin floor with the bin empty, and use that as `BIN_HEIGHT_CM`. Sensor placement and the lid geometry affect readings. Test with the actual bin before relying on the percentage.

## How fill percentage is calculated

`fill percentage = ((bin height - measured distance) / bin height) × 100`

The result is constrained to 0–100%.

## Troubleshooting

- **Dashboard does not open:** ensure the phone is connected to `SmartWasteBin`; try `http://192.168.4.1`.
- **Sensor reads invalid:** check TRIG/ECHO wiring, common GND, and sensor power.
- **ESP32 resets when servo moves:** use a separate regulated 5 V servo supply and connect grounds together.
- **Fill percentage is inaccurate:** calibrate `BIN_HEIGHT_CM`, mount the sensor facing downward, and avoid obstructions.
- **Lid moves in the wrong direction:** adjust the servo angles and linkage.

## Project structure

```text
Smart-Waste-Bin-ESP32/
├── README.md
├── LICENSE
├── .gitignore
├── src/
│   └── smart_waste_bin.ino
├── docs/
│   ├── circuit-and-wiring.md
│   └── project-description.md
└── images/
    └── (add your project photos and circuit diagram here)
```

## License

MIT License. See [LICENSE](LICENSE).
