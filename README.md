# Smart Waste Bin & Auto Fill-Level Monitoring

**An ESP32-based smart waste bin prototype** with automatic lid control, ultrasonic fill-level estimation, LED status indication, and a local Wi-Fi web dashboard.

![Build](https://img.shields.io/badge/firmware-ESP32-blue)
![Dashboard](https://img.shields.io/badge/dashboard-local%20Wi--Fi-green)
![License](https://img.shields.io/badge/license-MIT-lightgrey)

## Project highlights

- Automatic lid opening when a hand approaches the bin.
- Automatic lid closing after a configurable interval.
- Fill-level estimate from a second ultrasonic sensor.
- Two green LEDs for normal status and two red LEDs for almost-full status.
- Responsive dashboard hosted by the ESP32 itself.
- Live fill percentage, sensor distances, lid state, and LED state.
- Manual lid controls from the dashboard.
- GitHub Actions workflow to compile-check the ESP32 firmware.

## System wiring overview

![Smart Waste Bin system wiring overview](docs/circuit-overview.svg)

See [detailed wiring notes](docs/circuit-and-wiring.md) and [system architecture](docs/system-architecture.md).

## Hardware

| Component | Quantity | Notes |
|---|---:|---|
| ESP32 DevKit | 1 | Main controller |
| HC-SR04 ultrasonic sensor | 2 | Hand detection and fill measurement |
| SG90 servo motor | 1 | Prototype lid actuator |
| Green LED | 2 | Normal fill status |
| Red LED | 2 | Almost-full status |
| 1 kΩ resistor | 2 | Upper ECHO divider resistors |
| 2 kΩ resistor | 2 | Lower ECHO divider resistors |
| 220 Ω resistor | 2 | LED current limiting |
| 330 Ω resistor | 2 | LED current limiting |
| Regulated 5 V supply | 1 | Sensor supply; separate servo supply recommended |
| Jumper wires / breadboard | As needed | Prototyping |

### Resistor count clarification

The reference image heading says “10 resistors,” but the visible detailed inventory lists R1–R8 only: **8 specified resistors**. This implementation uses those eight specified resistors. Two additional resistor values and purposes are not defined in the reference, so they have not been invented.

## Pin mapping used by this firmware

| Function | ESP32 GPIO |
|---|---:|
| Hand sensor TRIG | 5 |
| Hand sensor ECHO (through divider) | 4 |
| Fill sensor TRIG | 19 |
| Fill sensor ECHO (through divider) | 18 |
| Servo signal | 23 |
| Green LED 1 | 27 |
| Green LED 2 | 25 |
| Red LED 1 | 26 |
| Red LED 2 | 33 |

**Pin conflict correction:** The source diagram's lower detail panel assigns GPIO23 to both the servo and Red LED 2. GPIO23 remains assigned to the servo; Red LED 2 is assigned to GPIO33, consistent with the main diagram.

The TRIG GPIO choices (5 and 19) are firmware design choices because the reference image does not clearly label those two GPIO numbers. Verify them against your actual wiring before powering the circuit.

## Critical electrical safety

- **Never connect an HC-SR04 ECHO pin directly to an ESP32 GPIO.** HC-SR04 ECHO is typically 5 V logic. Use a separate 1 kΩ / 2 kΩ divider for each ECHO line; connect the divider midpoint to the ESP32 input and the 2 kΩ resistor from that midpoint to GND.
- Power the SG90 from a suitable regulated 5 V supply. Do not power the servo from the ESP32 3.3 V pin.
- Join the grounds of the ESP32, sensors, and external servo supply.
- Check polarity and use current-limiting resistors for every LED.
- Test the servo linkage without a heavy lid first. Keep fingers clear of moving parts and confirm the mechanism cannot jam.

Read the full [circuit and wiring guide](docs/circuit-and-wiring.md) before assembly.

## Software requirements

- Arduino IDE 2.x or Arduino CLI
- ESP32 Arduino core
- **ESP32Servo** library
- ESP32 Dev Module (or the matching FQBN for your board)

### Arduino IDE setup

1. Install Arduino IDE.
2. Install ESP32 board support using Espressif's official Arduino-ESP32 setup instructions.
3. In Library Manager, install **ESP32Servo**.
4. Copy `src/secrets.example.h` to `src/secrets.h` and change the Wi-Fi credentials.
5. Open `src/smart_waste_bin.ino`.
6. Select the correct ESP32 board and serial port.
7. Compile, then upload.

### Arduino CLI build

```bash
arduino-cli core update-index
arduino-cli core install esp32:esp32
arduino-cli lib install ESP32Servo
cp src/secrets.example.h src/secrets.h
# Edit src/secrets.h and set your own Wi-Fi credentials before uploading.
arduino-cli compile --fqbn esp32:esp32:esp32 src/smart_waste_bin.ino
```

GitHub Actions runs the same compile check for pushes and pull requests to `main`.

## Wi-Fi dashboard

After uploading and powering the ESP32:

| Setting | Value |
|---|---|
| Wi-Fi SSID | Set in your local `src/secrets.h` |
| Wi-Fi password | Set in your local `src/secrets.h` |
| Dashboard | `http://192.168.4.1` |

1. Copy `src/secrets.example.h` to a new file named `src/secrets.h`.
2. Edit `src/secrets.h` and set a unique Wi-Fi name and strong password (at least 8 characters).
3. Compile and upload the firmware.
4. Connect your phone or laptop to the Wi-Fi name you configured.
5. If the device warns that the network has no internet, stay connected.
6. Open `http://192.168.4.1` in a browser.

The dashboard is hosted locally by the ESP32. It does not need internet or a cloud account. Anyone who knows the Wi-Fi password can join the local network and use its manual lid controls. The real `src/secrets.h` file is ignored by Git and must never be committed.

## Calibration

Update these constants near the top of the sketch to match the physical bin:

```cpp
const float BIN_HEIGHT_CM = 35.0;
const float HAND_OPEN_DISTANCE_CM = 20.0;
const float FULL_THRESHOLD_PERCENT = 80.0;
```

Measure the distance from the fill sensor face to the inside floor of the empty bin and use that value for `BIN_HEIGHT_CM`.

Fill percentage is estimated as:

```text
((bin height - measured distance) / bin height) × 100
```

The value is constrained to 0–100%. This is an estimate; irregular waste surfaces and sensor reflections can affect accuracy.

## Repository layout

```text
Smart-Waste-Bin-ESP32/
├── .github/
│   ├── ISSUE_TEMPLATE/
│   │   └── bug_report.md
│   └── workflows/
│       └── arduino-ci.yml
├── docs/
│   ├── circuit-and-wiring.md
│   ├── circuit-overview.svg
│   ├── project-description.md
│   ├── system-architecture.md
│   └── test-plan.md
├── src/
│   ├── secrets.example.h
│   └── smart_waste_bin.ino
├── .gitignore
├── CHANGELOG.md
├── CONTRIBUTING.md
├── LICENSE
└── README.md
```

## Verification status

- [x] Repository and source files published.
- [x] Firmware logic reviewed and improved for invalid fill-sensor readings.
- [x] GPIO23 servo / GPIO33 Red LED 2 conflict documented and resolved in firmware.
- [x] Automated compile workflow added.
- [ ] GitHub Actions compile result — pending first workflow run.
- [ ] Physical sensor, servo, LED, and dashboard tests — pending hardware test.

Use the [hardware verification checklist](docs/test-plan.md) and record actual results before presenting the project as fully tested.

## Documentation

- [Circuit and wiring](docs/circuit-and-wiring.md)
- [System architecture and API](docs/system-architecture.md)
- [Project description](docs/project-description.md)
- [Hardware test plan](docs/test-plan.md)

## License

Released under the [MIT License](LICENSE).
