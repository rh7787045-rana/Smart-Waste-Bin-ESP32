# ESP32-WROOM-32 Hardware Design Review

Revision: 0.1  
Scope: Smart Waste Bin firmware pin map and bare ESP32-WROOM-32 controller.

## Confirmed functional connections from the repository

| Function | ESP32 GPIO | External connection |
|---|---:|---|
| Hand sensor TRIG | GPIO5 | HC-SR04 hand TRIG |
| Hand sensor ECHO | GPIO4 | Through its own 1 kΩ / 2 kΩ divider |
| Fill sensor TRIG | GPIO19 | HC-SR04 fill TRIG |
| Fill sensor ECHO | GPIO18 | Through its own 1 kΩ / 2 kΩ divider |
| Servo signal | GPIO23 | SG90 signal |
| Green LED 1 | GPIO27 | 220 Ω series resistor, LED, GND |
| Green LED 2 | GPIO25 | 330 Ω series resistor, LED, GND |
| Red LED 1 | GPIO26 | 220 Ω series resistor, LED, GND |
| Red LED 2 | GPIO33 | 330 Ω series resistor, LED, GND |

## Bare-module support circuitry required

- Regulated 3.3 V supply for the ESP32 module; the design notes specify a regulator module capable of at least 1 A peak.
- Local 10 µF and 100 nF decoupling at the module supply.
- EN pull-up (10 kΩ) and RESET pushbutton to GND.
- GPIO0 pull-up (10 kΩ) and BOOT pushbutton to GND.
- UART0 programming header: 3V3, GND, U0TXD, U0RXD. Use 3.3 V UART logic.
- Exposed/central module ground pad connected to GND.
- Antenna-end keepout must follow the exact Espressif module variant's datasheet and land pattern.

## Power domains

- 5V_MAIN: board input and 3.3 V regulator input.
- 5V_SENSOR: HC-SR04 supply.
- 5V_SERVO: separate regulated supply for servo current.
- GND: common reference across ESP32, sensors, regulator, and servo supply.

Do not power the servo from the ESP32 3.3 V rail. Do not connect HC-SR04 ECHO directly to ESP32 GPIO; each ECHO needs its own divider.

## Repository inconsistencies to resolve before release

1. The README hardware table still says “ESP32 DevKit”, while the requested physical controller is a bare ESP32-WROOM-32 module. The bare-module design requires regulator, EN/BOOT, UART, decoupling, and antenna keepout circuitry absent from a DevKit-only design.
2. The README describes a generic regulated 5 V supply and recommends a separate servo supply; the hardware design notes define separate 5V_MAIN, 5V_SENSOR, and 5V_SERVO domains. Keep these domains explicit in the schematic and connector labels.
3. The exact WROOM-32 suffix/variant is not recorded. The module footprint, pad numbering, antenna keepout, and any variant-specific details must be checked against the exact manufacturer's datasheet before PCB release.
4. The 3.3 V regulator module pinout is intentionally not assumed. Select an actual regulator module and verify its VIN/GND/VOUT pin order before assigning its footprint.

## Release gates

- Confirm exact ESP32-WROOM-32 module variant and official land pattern.
- Select and document the actual 5 V-to-3.3 V regulator and its pinout.
- Confirm connector footprints, pin order, and current ratings.
- Complete electrical schematic and assign footprints.
- Run schematic ERC and PCB DRC; inspect antenna keepout on every copper layer.
- Bench-check 5 V, 3.3 V, UART boot/programming, sensor divider levels, and servo supply before attaching all loads.

This review records the existing repository design intent. It is not a native Altium schematic or a fabrication release.
