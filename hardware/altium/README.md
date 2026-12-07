# Smart Waste Bin — ESP32-WROOM-32 Bare-Module Design

## Design basis
This revision replaces the earlier DevKit V1 assumption with the **ESP32-WROOM-32 bare module**. The design is based on the 38 castellated edge pins plus the central GND pad (pad 39). Use the exact Espressif footprint and land pattern for the purchased module variant.

Official reference: [ESP32-WROOM-32 Datasheet](https://documentation.espressif.com/esp32-wroom-32_datasheet_en.pdf). The original ESP32-WROOM-32 is marked NRND by Espressif; verify that this is the exact module you have before committing the PCB.

## Included design references
- `schematic.svg` — updated bare-module system schematic reference.
- `pcb-placement.svg` — conceptual two-layer placement plan with antenna keepout.
- `connection-list.csv` — module pin numbers, GPIO mapping, and peripheral wiring.
- `bom.csv` — preliminary parts list.
- `design-notes.md` — power, boot, programming, layout, and verification notes.

## Bare-module support circuitry
The PCB design must include:
- Stable regulated 3.3 V rail capable of at least 1 A peak capability for the ESP32 module.
- EN pull-up and reset pushbutton.
- GPIO0 pull-up and BOOT pushbutton.
- UART0 programming header (3V3, GND, TX0, RX0); an external 3.3 V USB-to-UART adapter is used for programming.
- Local decoupling close to the module 3V3 pin.
- Ground plane and correct antenna keepout.
- External regulated 5 V input for the sensors and a separately routed 5 V servo supply input. Grounds are common.

## Altium handoff status
The files in this folder are engineering references and a placement concept. They are **not native Altium project documents**. In Altium, create a PCB project and reproduce the schematic using the pin map and SVG, then assign verified manufacturer/library symbols and footprints. Do not treat the conceptual placement drawing as a fabrication-ready PCB.

## Mandatory pre-fabrication checks
1. Confirm module suffix and footprint against the physical part and Espressif datasheet.
2. Keep copper, components, vias, and ground pours out of the antenna keepout region as specified by Espressif.
3. Check all GPIO pin numbers against the module pin table.
4. Verify 3.3 V regulator design and thermal/current capability.
5. Verify external supply polarity, servo current rating, connector pin order, ERC, DRC, and 3D clearances.
6. Prototype and bench-test before connecting the servo and sensors.
