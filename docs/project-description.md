# Project Description

## Title
Smart Waste Bin & Auto Fill-Level Monitoring System Using ESP32

## Objective
To build a waste bin that opens its lid automatically when a hand is detected and monitors the amount of waste inside using an ultrasonic sensor. A local Wi-Fi dashboard displays the measured fill percentage and system state.

## Working principle
1. Ultrasonic Sensor 1 measures the distance to a nearby hand.
2. If the measured distance is within the configured threshold, the ESP32 opens the lid using an SG90 servo.
3. The lid closes automatically after the configured open duration.
4. Ultrasonic Sensor 2 measures the distance from the top of the bin to the waste surface.
5. The ESP32 calculates an approximate fill percentage from the configured bin height.
6. Green LEDs indicate the normal state; red LEDs indicate the almost-full state.
7. The ESP32 hosts a local Wi-Fi web dashboard showing the live readings and lid state.

## Scope and limitations
- The dashboard is local to the ESP32 access point; no cloud service is included.
- Fill percentage depends on correct bin-height calibration and sensor placement.
- The supplied reference diagram lists only eight resistor references (R1–R8), although its heading claims ten.
- The reference's lower detail panel assigns GPIO23 to Red LED 2, conflicting with the servo's GPIO23. This implementation keeps the servo on GPIO23 and assigns Red LED 2 to GPIO33, as shown in the main circuit.
