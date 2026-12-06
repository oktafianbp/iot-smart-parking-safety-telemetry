<picture>
  <source media="(prefers-color-scheme: dark)" srcset="assets/header-dark.svg">
  <source media="(prefers-color-scheme: light)" srcset="assets/header-light.svg">
  <img alt="Dual-Controller Smart Parking & Thermal Safety Telemetry" src="assets/header-light.svg" width="880">
</picture>

# Dual-Controller IoT Smart Parking Occupancy & Thermal Safety Telemetry

[![Smart Parking Telemetry CI](https://github.com/oktafianbp/iot-smart-parking-safety-telemetry/actions/workflows/ci.yml/badge.svg)](https://github.com/oktafianbp/iot-smart-parking-safety-telemetry/actions/workflows/ci.yml)
[![Interactive Portfolio](https://img.shields.io/badge/Portfolio_Case_Study-oktafianbp.github.io-047857)](https://oktafianbp.github.io/#work-embedded)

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

* **Oktafian Bayu Prakosa, S.T.** ([Live Portfolio](https://oktafianbp.github.io/#work) · [Zero-Login Colab Lab 09 Report](https://oktafianbp.github.io/labs/09-smart-parking-safety-telemetry/) · [Open in Google Colab](https://colab.research.google.com/github/oktafianbp/iot-smart-parking-safety-telemetry/blob/main/notebooks/09_smart_parking_uart_multiplex_and_safety.ipynb) · [LinkedIn](https://www.linkedin.com/in/oktafianbp/))

---

## Architecture Overview

```mermaid
flowchart LR
  UNO["Arduino Uno<br/>TCRT5000 + LDR + SW-420 + DHT22"] -->|"Local Actuation"| LED["Lighting Relay + Thermal/Shock Alarm"]
  UNO -->|"9600bps UART Multiplex"| ESP["ESP8266 Gateway -> Blynk App"]
```

## Governance, Decisions & Dual-Forge Mirror

* **Architecture Decision Record:** [ADR 0001](docs/adr/0001-architecture.md)
* **Security & Changelog:** [SECURITY.md](SECURITY.md) | [CHANGELOG.md](CHANGELOG.md)
* **GitLab Dual-Forge Profile:** [gitlab.com/oktafianbp](https://gitlab.com/oktafianbp) (automated push sync via `.github/workflows/mirror-gitlab.yml`)

<!-- DIATAXIS_V7_START -->
---

## 1. Tutorial (Quickstart)

1. Inspect calibrated IR TCRT5000 (`1000` free vs `550` occupied) & DHT22 (`>= 32 C`) thresholds.
2. Run `python -m unittest discover -s tests -v` locally.
## 2. How-To Guides

- Copy `secrets.h.example` for ESP8266 UART gateway credentials.
- Verify UART baud synchronization between Arduino Uno sensor collector and ESP8266 MQTT uploader.

## 3. Reference

- `tests/` automated baseline verifier
- `secrets.h.example` placeholder header
## 4. Explanation

Offloading noisy analog/IR sensor polling to the Arduino Uno 5V ADC while reserving ESP8266 purely for Wi-Fi transmission prevents brownout resets on dual-MCU bench rigs.
<!-- DIATAXIS_V7_END -->
