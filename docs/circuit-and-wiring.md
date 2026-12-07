# Circuit and Wiring Notes

## Sensors

### Ultrasonic Sensor 1 (hand detection)
- VCC → 5 V
- GND → common GND
- TRIG → ESP32 GPIO5
- ECHO → 1 kΩ resistor → GPIO4 junction
- GPIO4 junction → 2 kΩ resistor → GND

### Ultrasonic Sensor 2 (fill monitoring)
- VCC → 5 V
- GND → common GND
- TRIG → ESP32 GPIO19
- ECHO → 1 kΩ resistor → GPIO18 junction
- GPIO18 junction → 2 kΩ resistor → GND

## Servo
- Signal → GPIO23
- V+ → external regulated 5 V
- GND → common GND shared with ESP32

## LEDs
Each LED is connected from its assigned GPIO through its own current-limiting resistor to LED anode; LED cathode goes to GND:
- GPIO27 → 220 Ω → Green LED 1 → GND
- GPIO25 → 330 Ω → Green LED 2 → GND
- GPIO26 → 220 Ω → Red LED 1 → GND
- GPIO33 → 330 Ω → Red LED 2 → GND

## Common ground
Join ESP32 GND, both sensor GND pins, and external servo-supply GND.

**Never connect HC-SR04 ECHO directly to an ESP32 input.** Use the voltage dividers.
