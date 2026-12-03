# Dual-Controller IoT Smart Parking Occupancy & Thermal Safety Telemetry

[![Smart Parking Telemetry CI](https://github.com/oktafianbp/iot-smart-parking-safety-telemetry/actions/workflows/ci.yml/badge.svg)](https://github.com/oktafianbp/iot-smart-parking-safety-telemetry/actions/workflows/ci.yml)
[![Interactive Portfolio](https://img.shields.io/badge/Portfolio_Case_Study-oktafianbp.github.io-9A3412)](https://oktafianbp.github.io/#work-embedded)

Embedded parking-bay automation and safety monitoring system built with a **dual-controller architecture**: an **Arduino Uno** dedicated to deterministic real-time sensor polling and actuator control, paired over 9600 bps UART with an **ESP8266** Wi-Fi gateway publishing Blynk telemetry.

![Dual-Controller Smart Parking Architecture](docs/dual_controller_architecture.svg)

## Calibrated Bench Baselines & UART Channel Mapping

| Subsystem | Bench-Tested Baseline | Threshold / UART Multiplex Offset |
| :--- | :--- | :--- |
| **Slot Occupancy (`TCRT5000`)** | Empty `1000` vs. Occupied `550` | Occupied trigger `<= 850` (`val + 2000 -> V1`) |
| **Dark-Zone Lighting (`LDR`)** | Bright `418` vs. Dark `863` | Lighting relay ON `>= 600` (`val + 1000 -> V0`) |
| **Thermal Safety (`DHT22`)** | Ambient `26 C`, Fire alert `>= 32 C` | Thermal LED trigger `>= 32 C` (`val + 200 -> V2`) |
| **Impact / Vibration (`SW-420`)** | Idle `0` vs. Shock `1` | Local buzzer + LED alert (`val + 300 -> V3`) |

```bash
python -m unittest discover -s tests -v
```

## Author & Portfolio

* **Oktafian Bayu Prakosa, S.T.** ([Live Portfolio](https://oktafianbp.github.io/#work-embedded) · [LinkedIn](https://www.linkedin.com/in/oktafianbp/))
