# Design Notes — Smart Waste Bin Controller

## Controller assumption
ESP32 DevKit V1, 30-pin variant, on two 1x15 female headers. Board outline and header spacing must be measured from the exact purchased module before footprint finalization.

## Power
- Logic controller: ESP32 DevKit V1 powered through its documented USB/VIN input arrangement.
- HC-SR04 sensors: regulated 5 V.
- SG90 servo: separate regulated 5 V supply sized for servo peak current.
- Join external 5 V supply ground and ESP32 ground at the PCB ground system.
- Never connect 5 V HC-SR04 ECHO directly to an ESP32 GPIO.
- Do not route servo motor current through the ESP32 3.3 V output.

## ECHO level shifting
For each sensor:
- ECHO -> 1 kΩ series resistor -> ESP32 GPIO input node.
- 2 kΩ resistor from that GPIO node to GND.
- The divider gives approximately 3.33 V from a 5 V ECHO high level (nominal resistor values).

## GPIO allocation
- Hand sensor TRIG: GPIO5
- Hand sensor ECHO: GPIO4 (through divider)
- Fill sensor TRIG: GPIO19
- Fill sensor ECHO: GPIO18 (through divider)
- Servo signal: GPIO23
- Green LEDs: GPIO27 and GPIO25
- Red LEDs: GPIO26 and GPIO33

## PCB placement/routing recommendations
- Place the ESP32 headers so the USB connector remains accessible.
- Place sensor connectors near the board edge and label HAND and FILL clearly.
- Place the servo connector near the external 5 V input.
- Keep servo power traces physically separated from sensitive sensor signal routes where practical.
- Use a continuous ground plane; ensure the external servo supply ground is connected to logic ground.
- Add clear silkscreen labels: 5V, GND, HAND_TRIG, HAND_ECHO, FILL_TRIG, FILL_ECHO, SERVO, GREEN_1, GREEN_2, RED_1, RED_2.
- Add mounting holes only after enclosure dimensions are known.
- Confirm connector pin order and polarity against the actual modules before powering.

## Required design checks
- ERC: no unintended floating power pins or conflicting outputs.
- DRC: clearances, trace widths, drill sizes, board-edge clearance.
- 3D: verify ESP32 USB clearance and connector orientation.
- Bench validation: check 5 V and 3.3 V rails before inserting sensors/servo.
