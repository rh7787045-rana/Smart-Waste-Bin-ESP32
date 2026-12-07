# System Architecture

## Overview

The ESP32 runs the sensor acquisition loop, lid state machine, LED status logic, and an HTTP server. The web dashboard is served directly from the ESP32 access point; no external cloud service is required.

## Data flow

1. HC-SR04 #1 measures hand distance.
2. The ESP32 compares the measurement with the lid-open threshold and controls the SG90 servo.
3. HC-SR04 #2 measures the distance from the top of the bin to the waste surface.
4. The ESP32 estimates fill percentage using the configured internal bin height.
5. The ESP32 updates the status LEDs and exposes current state through `/api/status`.
6. A phone or computer connected to the ESP32 Wi-Fi network polls the API and renders the dashboard.

## Network endpoints

| Method | Path | Purpose |
|---|---|---|
| GET | `/` | Serve the dashboard |
| GET | `/api/status` | Return current sensor, lid, and LED status as JSON |
| POST | `/api/lid?action=open` | Open lid manually |
| POST | `/api/lid?action=close` | Close lid manually |

## Operating assumptions

- The ESP32 creates a WPA2-protected local access point.
- The dashboard is reachable at `http://192.168.4.1` while connected to that access point.
- Sensor measurements are approximate and depend on mounting, reflections, bin geometry, and calibration.
- The lid is a prototype mechanism; verify servo torque, linkage, and pinch clearance before use.
- Manual dashboard control is available to any client that has joined the local Wi-Fi network. Use a unique Wi-Fi password and do not share it publicly.
