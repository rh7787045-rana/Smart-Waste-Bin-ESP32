# Verification and Test Plan

This checklist separates code review from tests that require the physical hardware. Do not mark hardware tests complete until they have been run on the assembled device.

## A. Pre-power inspection

- [ ] Confirm the ESP32 board variant and pin labels.
- [ ] Confirm all grounds are common.
- [ ] Confirm both HC-SR04 ECHO lines use their own 1 kΩ / 2 kΩ dividers.
- [ ] Confirm no 5 V signal reaches an ESP32 GPIO directly.
- [ ] Confirm the servo has a suitable external regulated 5 V supply.
- [ ] Confirm the servo supply ground is connected to ESP32 GND.
- [ ] Confirm each LED has its own current-limiting resistor.
- [ ] Check servo linkage travel by hand with power disconnected.

## B. Firmware and dashboard checks

- [ ] Compile using the Arduino CLI workflow in GitHub Actions.
- [ ] Upload to the selected ESP32 board.
- [ ] Open Serial Monitor at 115200 baud.
- [ ] Confirm the access point appears as `SmartWasteBin`.
- [ ] Connect to the access point and open `http://192.168.4.1`.
- [ ] Confirm the dashboard shows sensor readings and lid state.
- [ ] Confirm dashboard reconnect message appears if Wi-Fi is disconnected.

## C. Sensor checks

- [ ] Hand sensor distance changes when an object moves in front of it.
- [ ] Lid opens when an object is within the configured threshold.
- [ ] Lid does not repeatedly reopen until the object moves away and approaches again.
- [ ] Fill sensor distance changes as the bin is filled with a safe test object.
- [ ] Fill percentage is plausible after setting `BIN_HEIGHT_CM`.
- [ ] Disconnecting/obstructing the fill sensor does not falsely show a healthy green status.

## D. Output checks

- [ ] Servo opens and closes without binding or stalling.
- [ ] Green LEDs turn on below the configured full threshold.
- [ ] Red LEDs turn on at or above the configured full threshold.
- [ ] LEDs turn off if the fill sensor reading is invalid.

## E. Record results

| Test date | Firmware commit | Board | Result | Notes |
|---|---|---|---|---|
| Not tested yet | — | — | Pending | Fill this table after physical testing |

## Acceptance criteria

The project is ready for demonstration when the firmware compiles, the dashboard loads on the ESP32 access point, both sensor readings respond reliably, the lid completes repeated open/close cycles, and LED states match the configured fill threshold.
