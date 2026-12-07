# Design Notes — ESP32-WROOM-32 Bare Module

## 1. Controller and footprint
- Controller: ESP32-WROOM-32 (bare module, 38 castellated edge pins + central GND pad 39).
- Module body: approximately 18.00 mm × 25.50 mm per the datasheet; use the official land pattern, not a generic DevKit footprint.
- Place the antenna end at a PCB edge. Follow the datasheet antenna keepout; no copper, traces, components, vias, or ground pour in the keepout area. Do not place metal or the enclosure close to the antenna.
- Espressif labels ESP32-WROOM-32 NRND. Confirm exact module suffix/variant before layout.

## 2. Power architecture
- Main input: regulated 5 V DC, sized for sensors and logic regulator.
- 3.3 V rail: use a 5 V-to-3.3 V buck regulator module/subassembly rated for at least 1 A output peak. The reference package uses a 4-pin regulator-module connector: VIN_5V, GND, VOUT_3V3, GND. Select a module with documented pinout and electrical specifications; do not assume generic module pin order.
- ESP32 3V3 pin is supplied from the regulated 3.3 V rail. Add 10 µF bulk and 100 nF ceramic decoupling close to the module supply pin.
- HC-SR04 sensors use 5 V.
- SG90 servo uses a separate regulated 5 V supply input and a dedicated power route. Size the servo supply for its peak current; do not power the servo from the ESP32 3.3 V rail or USB-UART adapter.
- Join all grounds (logic, sensors, servo, regulator) at the PCB ground system.
- Add reverse-polarity protection and input protection appropriate to the chosen supply connector before production.

## 3. ESP32 boot/reset/programming support
- EN: 10 kΩ pull-up to 3V3; RESET pushbutton pulls EN to GND.
- GPIO0: 10 kΩ pull-up to 3V3; BOOT pushbutton pulls GPIO0 to GND.
- UART0 header: 3V3, GND, U0TXD (module pin 35 / GPIO1), U0RXD (module pin 34 / GPIO3).
- Use a 3.3 V logic-level USB-to-UART adapter. Do not connect a 5 V UART logic signal to ESP32 pins.
- Auto-reset transistor circuitry may be added later; the first revision uses manual BOOT/RESET buttons to keep the design straightforward.

## 4. GPIO mapping from existing firmware
| Function | GPIO | ESP32-WROOM-32 module pin |
|---|---:|---:|
| Hand sensor TRIG | GPIO5 | 29 |
| Hand sensor ECHO divider output | GPIO4 | 26 |
| Fill sensor TRIG | GPIO19 | 31 |
| Fill sensor ECHO divider output | GPIO18 | 30 |
| Servo signal | GPIO23 | 37 |
| Green LED 1 | GPIO27 | 12 |
| Green LED 2 | GPIO25 | 10 |
| Red LED 1 | GPIO26 | 11 |
| Red LED 2 | GPIO33 | 9 |

## 5. Sensor ECHO dividers
Each HC-SR04 ECHO output is 5 V logic. Reduce it before the ESP32 input:
- Sensor ECHO -> 1 kΩ series resistor -> GPIO input node.
- 2 kΩ resistor from GPIO input node to GND.
- Repeat independently for hand and fill sensors.
- Never connect HC-SR04 ECHO directly to an ESP32 GPIO.

## 6. LED outputs
Each GPIO output drives an individual series resistor and LED to GND:
- GPIO27 -> 220 Ω -> Green LED 1 -> GND
- GPIO25 -> 330 Ω -> Green LED 2 -> GND
- GPIO26 -> 220 Ω -> Red LED 1 -> GND
- GPIO33 -> 330 Ω -> Red LED 2 -> GND

## 7. PCB layout
- Two-layer PCB with a continuous bottom ground plane where compatible with antenna keepout.
- Keep the antenna end at the board edge with the complete datasheet keepout clear on all copper layers.
- Keep the ESP32 3V3 decoupling capacitor close to the module 3V3/GND pins.
- Keep switching regulator/module power path away from the antenna and sensor input routes.
- Route servo supply separately from logic 3V3; use trace widths appropriate to expected peak current.
- Place HC-SR04 connectors at accessible board edges; label HAND and FILL.
- Place servo connector near the dedicated servo 5 V input.
- Label all connectors with pin order and voltage.
- Add mounting holes only after enclosure dimensions are confirmed.

## 8. Required validation
- ERC and DRC pass with no unexplained errors.
- Check antenna keepout on every copper layer.
- Check module land pattern against the exact module datasheet and physical part.
- Verify 3.3 V regulator output before inserting the ESP32 module.
- Verify supply polarity and connector pinout.
- Bench-test the module boot/programming path before attaching sensors/servo.
- Test sensor ECHO divider output voltage before connecting to GPIO.
- Do not order fabrication until the exact module variant, regulator subassembly, connectors, and enclosure dimensions are confirmed.
