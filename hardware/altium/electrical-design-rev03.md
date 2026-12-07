# Smart Waste Bin — Electrical Design Revision 0.3

Status: engineering connection definition for review; NOT a fabrication release and NOT an Altium-native project.

## Confirmed functional GPIO mapping

| Function | ESP32-WROOM-32 signal | Connection |
|---|---|---|
| Hand sensor TRIG | GPIO5 | Direct to hand HC-SR04 TRIG |
| Hand sensor ECHO | GPIO4 | Through its own 1k/2k divider |
| Fill sensor TRIG | GPIO19 | Direct to fill HC-SR04 TRIG |
| Fill sensor ECHO | GPIO18 | Through its own 1k/2k divider |
| Servo signal | GPIO23 | Signal only; separate regulated 5V servo supply |
| Green LED 1 | GPIO27 | 220R then LED to GND |
| Green LED 2 | GPIO25 | 330R then LED to GND |
| Red LED 1 | GPIO26 | 220R then LED to GND |
| Red LED 2 | GPIO33 | 330R then LED to GND |

## Divider topology

Each sensor gets its own divider: HC-SR04 ECHO -> 1k series resistor -> GPIO node; the GPIO node also connects through 2k to GND. Never connect the HC-SR04 5V ECHO output directly to an ESP32 GPIO.

## Bare-module support circuitry

- 3.3V regulator must be selected as an exact part/module and verified for pinout, stability, thermal behavior, and >=1A peak capability.
- Place 10uF and 100nF decoupling close to the module 3V3/GND pins.
- EN: 10k pull-up to 3V3 and momentary RESET switch to GND.
- GPIO0: 10k pull-up to 3V3 and momentary BOOT switch to GND.
- UART0 header: GND, 3V3 logic reference, ESP32 TX0 and RX0; use 3.3V UART logic.
- Common ground between ESP32, sensors, regulator, and servo supply.
- Servo gets a separate regulated 5V supply; do not power it from ESP32 3V3.

## Open items

1. The schematic imported into Altium is a text/block reference page, not a fully captured electrical schematic.
2. The imported PCB contains provisional footprints/placement and unrouted airwires; it is not ready for routing or fabrication.
3. Verify exact ESP32-WROOM-32 module land pattern and antenna keepout against the exact official datasheet revision.
4. Select exact 5V-to-3V3 regulator; do not invent its pinout or footprint.
5. Verify connector pin order/current ratings and chosen LED/resistor parts.
6. Run ERC/DRC and bench-check power, boot/programming, sensor divider voltage, and servo supply before use.

Next milestone: create symbol-based electrical schematic with explicit wires/nets, choose exact regulator and connector parts, then assign verified footprints and rebuild PCB from the validated netlist.
