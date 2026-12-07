# Altium Designer Hardware Design Handoff

## Selected controller
This reference design assumes an **ESP32 DevKit V1, 30-pin variant**, mounted on two 1x15 female headers. This is a practical default because it is a common development-board format and keeps the ESP32 module replaceable.

> **Important before PCB fabrication:** DevKit V1 clones do not all share identical board outlines, header spacing, or USB connector positions. Treat the two-header footprint as provisional until the exact physical board is measured. Do not order a PCB from this reference alone.

## Included files
- `connection-list.csv` — signal-to-pin and wiring schedule.
- `bom.csv` — preliminary bill of materials.
- `schematic.svg` — visual wiring reference (not an editable Altium schematic).
- `design-notes.md` — power, layout, and Altium implementation notes.

## Electrical architecture
- ESP32 DevKit V1 handles sensing, servo control, LEDs, and the local dashboard.
- Both HC-SR04 modules are supplied from regulated 5 V.
- Each HC-SR04 ECHO signal is reduced to a 3.3 V-safe level using a 1 kΩ / 2 kΩ divider.
- SG90 servo uses a separate regulated 5 V supply. Its ground must be common with ESP32 ground.
- Four status LEDs use individual current-limiting resistors.

## Altium workflow
1. Create a new PCB project in Altium Designer.
2. Recreate/import the circuit using `connection-list.csv` and `schematic.svg` as the design references.
3. Assign verified schematic symbols and footprints from your installed libraries.
4. Use two 1x15 female-header footprints for the selected DevKit, but verify pitch, row spacing, and board outline against the actual board.
5. Keep servo 5 V current away from the ESP32 3.3 V rail. Use a wide 5 V power path and a common ground plane.
6. Run ERC/DRC, inspect the 3D view, and verify connector polarity before fabrication.

This handoff is a design reference package; it does **not** contain native Altium `.PrjPcb`, `.SchDoc`, or `.PcbDoc` files.
