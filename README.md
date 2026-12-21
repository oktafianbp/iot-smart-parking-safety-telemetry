<picture>
  <source media="(prefers-color-scheme: dark)" srcset="assets/header-dark.svg">
  <source media="(prefers-color-scheme: light)" srcset="assets/header-light.svg">
  <img alt="Dual-Controller Smart Parking & Thermal Safety Telemetry" src="assets/header-light.svg" width="880">
</picture>

# Dual-Controller IoT Smart Parking Occupancy & Thermal Safety Telemetry

[![Smart Parking Telemetry CI](https://github.com/oktafianbp/iot-smart-parking-safety-telemetry/actions/workflows/ci.yml/badge.svg)](https://github.com/oktafianbp/iot-smart-parking-safety-telemetry/actions/workflows/ci.yml)
[![Interactive Portfolio](https://img.shields.io/badge/Portfolio_Case_Study-oktafianbp.github.io-0B5D4E)](https://oktafianbp.github.io/projects/smart-parking-telemetry/)

## 10-Second Executive Summary

Embedded parking-bay automation and safety monitoring system built with a **dual-controller architecture**: an **Arduino Uno** dedicated to deterministic real-time `5 V` sensor polling and local actuator control, paired over `9,600 bps` integer-offset UART with an **ESP8266** Wi-Fi gateway publishing Blynk telemetry streams (`V0..V3`).

* **Live Case Study & Lab:** [Project Case Study](https://oktafianbp.github.io/projects/smart-parking-telemetry/) · [Zero-Login Colab Lab 09 Report](https://oktafianbp.github.io/labs/09-smart-parking-safety-telemetry/) · [Open in Google Colab](https://colab.research.google.com/github/oktafianbp/iot-smart-parking-safety-telemetry/blob/main/notebooks/09_smart_parking_uart_multiplex_and_safety.ipynb)

![Dual-Controller Smart Parking Architecture](docs/dual_controller_architecture.svg)

---

## 1. Architecture, Calibrated Bench Baselines & Verified Test Results

| Subsystem | Bench-Tested Baseline | Threshold / UART Multiplex Offset |
| :--- | :--- | :--- |
| **Slot Occupancy (`TCRT5000`)** | Empty `1000` vs. Occupied `550` | Occupied trigger `<= 850` (`val + 2000 -> V1`) |
| **Dark-Zone Lighting (`LDR`)** | Bright `418` vs. Dark `863` | Lighting relay ON `>= 600` (`val + 1000 -> V0`) |
| **Thermal Safety (`DHT22`)** | Ambient `26 °C`, Fire alert `>= 32 °C` | Thermal LED trigger `>= 32 °C` (`val + 200 -> V2`) |
| **Impact / Vibration (`SW-420`)** | Idle `0` vs. Shock `1` | Local buzzer + LED alert (`val + 300 -> V3`) |

### Engineering Decisions & Trade-Offs

* **Dual-MCU Split vs Single ESP8266:** Offloading multi-channel analog/IR polling (`TCRT5000`, `LDR`, `SW-420`, `DHT22`) to the Arduino Uno `5 V` ADC avoids ESP8266 single-ADC multiplexing limits and prevents Wi-Fi reconnection stalls from delaying local safety alarms.
* **Integer-Offset `9,600 bps` UART Framing:** Fixed channel offsets (`+200`, `+300`, `+1000`, `+2000`) allow deterministic 4-channel burst transmission (`25.0 ms` per 240-bit frame) with zero JSON parser heap overhead.

```bash
python -m unittest discover -s tests -v
```

## Author & Portfolio

* **Oktafian Bayu Prakosa, S.T.** ([Project Case Study](https://oktafianbp.github.io/projects/smart-parking-telemetry/) · [Zero-Login Colab Lab 09 Report](https://oktafianbp.github.io/labs/09-smart-parking-safety-telemetry/) · [LinkedIn](https://www.linkedin.com/in/oktafianbp/))

---

## Architecture Overview

```mermaid
flowchart LR
  UNO["Arduino Uno<br/>TCRT5000 + LDR + SW-420 + DHT22"] -->|"Local Actuation"| LED["Lighting Relay + Thermal/Shock Alarm"]
  UNO -->|"9,600 bps UART Multiplex"| ESP["ESP8266 Gateway -> Blynk App"]
```

## Governance, Decisions & Dual-Forge Mirror

* **Architecture Decision Record:** [ADR 0001](docs/adr/0001-architecture.md)
* **Security & Changelog:** [SECURITY.md](SECURITY.md) | [CHANGELOG.md](CHANGELOG.md)
* **GitLab Dual-Forge Profile:** [gitlab.com/oktafianbp](https://gitlab.com/oktafianbp) (automated push sync via `.github/workflows/mirror-gitlab.yml`)

<!-- DIATAXIS_V7_START -->
---

## 2. Documentation Map (Diataxis)

### Tutorial (Quickstart)

1. Inspect calibrated IR `TCRT5000` (`1000` free vs `550` occupied) & `DHT22` (`>= 32 °C`) thresholds.
2. Run `python -m unittest discover -s tests -v` locally.

### How-To Guides

- Copy `secrets.h.example` for ESP8266 UART gateway credentials.
- Verify `9,600 bps` UART baud synchronization between the Arduino Uno sensor collector and ESP8266 gateway.

### Reference

- `tests/test_parking_telemetry.py` automated baseline verifier
- `secrets.h.example` placeholder header

### Explanation

Offloading noisy analog/IR sensor polling to the Arduino Uno `5 V` ADC while reserving ESP8266 purely for Wi-Fi transmission prevents brownout resets on dual-MCU bench rigs.
<!-- DIATAXIS_V7_END -->
