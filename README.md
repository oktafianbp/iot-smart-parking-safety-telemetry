# Dual-Controller IoT Smart Parking Occupancy & Thermal Safety Telemetry

Embedded parking-bay automation and safety monitoring system built with a **dual-controller architecture**: an **Arduino Uno** dedicated to deterministic real-time sensor polling and actuator control, paired with an **ESP8266** Wi-Fi gateway for mobile telemetry and emergency alerts.

## Why Dual-Controller Decoupling?

Separating deterministic sensor/actuator polling (Arduino Uno) from asynchronous Wi-Fi network handshakes (ESP8266) prevents network latency or reconnect stalls from delaying local gate, lighting, or hazard responses.

## Subsystem Matrix

| Subsystem | Hardware Sensor / Actuator | Operational Function |
| :--- | :--- | :--- |
| **Bay Occupancy Sensing** | `TCRT5000` reflective infrared sensors | Real-time parking slot occupancy detection |
| **Adaptive Dark-Zone Lighting** | `LDR` photoresistor + lighting relay | Automatic energy-saving illumination during low ambient light |
| **Impact & Thermal Safety** | `SW-420` vibration/impact sensor + thermal/fire sensor | Detects structural impact or thermal hazard inside enclosed parking bays |
| **Telemetry Gateway** | `ESP8266` Wi-Fi bridge (UART link from Arduino Uno) | Real-time bay status sync and mobile safety notifications |

## Repository Layout

```text
iot-smart-parking-safety-telemetry/
├── smart-parking-arduino-uno.ino  # Deterministic sensor acquisition and local safety logic
├── smart-parking-esp8266.ino      # Serial bridge and Wi-Fi mobile telemetry uplink
├── .gitignore
├── LICENSE
└── README.md
```

## Setup & Verification

1. Wire the UART TX/RX bridge (with voltage divider on the ESP8266 RX line for 5 V to 3.3 V level shifting) and common ground between the Arduino Uno and ESP8266.
2. Flash `smart-parking-arduino-uno.ino` to the Arduino Uno.
3. Configure Wi-Fi and telemetry tokens inside `smart-parking-esp8266.ino` (locally only; never commit live tokens) and flash to the ESP8266.
4. Verify occupancy state updates, dark-zone lighting actuation, and impact/thermal alert delivery.

## Author & Portfolio

- **Author:** Oktafian Bayu Prakosa, S.T. (Electrical & Industrial Automation Engineer)
- **Interactive Portfolio:** https://bit.ly/oktafianbp-portfolio
- **LinkedIn:** https://www.linkedin.com/in/oktafianbp/
- **GitHub:** https://github.com/oktafianbp
