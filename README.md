<picture>
  <source media="(prefers-color-scheme: dark)" srcset="assets/header-dark.svg">
  <source media="(prefers-color-scheme: light)" srcset="assets/header-light.svg">
  <img alt="Dual-Controller Smart Parking and Thermal Safety Telemetry" src="assets/header-light.svg" width="880">
</picture>

# Dual-Controller IoT Smart Parking Occupancy & Thermal Safety Telemetry

[![Smart Parking Telemetry CI](https://github.com/oktafianbp/iot-smart-parking-safety-telemetry/actions/workflows/ci.yml/badge.svg)](https://github.com/oktafianbp/iot-smart-parking-safety-telemetry/actions/workflows/ci.yml)
[![Interactive Portfolio](https://img.shields.io/badge/Portfolio_Case_Study-oktafianbp.github.io-0B5D4E)](https://oktafianbp.github.io/projects/smart-parking-telemetry/)

**Arduino Uno Real-Time Sensor Controller + ESP8266 NodeMCU UART Telemetry Gateway**
Author: **Oktafian Bayu Prakosa, S.T.** ([Case Study (/projects/smart-parking-telemetry/)](https://oktafianbp.github.io/projects/smart-parking-telemetry/) · [Lab 09 Report](https://oktafianbp.github.io/labs/09-smart-parking-safety-telemetry/) · [Retrospective ADR](docs/adr/0001-architecture.md) · [LinkedIn](https://linkedin.com/in/oktafianbp))

![Dual-Controller Smart Parking Architecture](docs/dual_controller_architecture.svg)

---

## 1. Executive Overview

Covered parking bays require continuous vehicle occupancy sensing, dark-zone lighting automation, impact/collision alerting, and thermal fire warning. Running multi-channel analog polling and Wi-Fi telemetry on a single ESP8266 hits single-ADC limits and risks Wi-Fi reconnect stalls delaying local alarms.

This bench system splits responsibilities across two microcontrollers: an **Arduino Uno** polls all `5 V` sensors and drives local safety LEDs/buzzer deterministically, while streaming integer-offset telemetry frames (`+200`, `+300`, `+1000`, `+2000`) at `9,600 bps` over SoftwareSerial UART to an **ESP8266 NodeMCU** gateway publishing to Blynk (`V0..V3`).

---

## 2. Evidence-Tier Verification Matrix

| Verification Scope | Evidence Tier | Verified Value & Boundary |
| :--- | :---: | :--- |
| **Calibrated Bench Sensor Baselines** | **Bench** | `TCRT5000` IR: empty `1000` vs occupied `550` (trigger `<= 850`); `LDR`: bright `418` vs dark `863` (relay `>= 600`); `DHT22`: ambient `26 C`, fire alert `>= 32 C`; `SW-420`: idle `0` vs shock `1` |
| **IR Bay Separation (`100.00%`)** | **Simulation** | `100.00%` (`0` FP, `0` FN at threshold `850`) modeled in **10,000-trial Monte Carlo simulation** (`notebooks/09_smart_parking_uart_multiplex_and_safety.ipynb`) |
| **UART Channel Protocol & Firmware Build** | **Automated CI** | `unittest` verifies integer-offset UART channel separation and thresholds; `arduino-cli` compiles both `smart-parking-arduino-uno.ino` (`arduino:avr:uno`) and `smart-parking-esp8266.ino` (`esp8266:esp8266:nodemcuv2`) |

---

## 3. Arc42 / C4 Architecture & Hardware Pinout

```mermaid
flowchart LR
  UNO["Arduino Uno (5 V ADC)<br/>TCRT5000 + LDR + SW-420 + DHT22"] -->|"Local Actuation"| LED["Bay LEDs + Thermal/Shock Buzzer"]
  UNO -->|"9,600 bps UART Offset Multiplex"| ESP["ESP8266 NodeMCU Gateway -> Blynk V0..V3"]
```

### Pinout & UART Multiplex Schedule

Annotated pinout reference (`pinout_09_smart_parking.svg`, also archived at `docs/pinout_09_smart_parking.svg`) is published on the [Smart Parking Telemetry Case Study page](https://oktafianbp.github.io/projects/smart-parking-telemetry/?view=pinout).

| Subsystem | Controller & Pin | Threshold / UART Multiplex Channel |
| :--- | :--- | :--- |
| **Slot Occupancy (`TCRT5000` AO)** | Arduino Uno `A1` (`pinIRa`) | Occupied `<= 850` -> `led` (`D10`); UART `val + 2000` -> Blynk `V1` |
| **Dark-Zone Lighting (`LDR`)** | Arduino Uno `A0` (`14`) | Dark `>= 600` -> `led2` (`D9`); UART `val + 1000` -> Blynk `V0` |
| **Thermal Safety (`DHT22`)** | Arduino Uno `D6` (`DHTPIN`) | Thermal alert `>= 32 C` -> `led3` (`D8`); UART `val + 200` -> Blynk `V2` |
| **Shock / Impact (`SW-420`)** | Arduino Uno `D7` (`getar`) | Shock `== 1` -> `ledgetar` (`D11`) + `buzer` (`D12`); UART `val + 300` -> Blynk `V3` |
| **Inter-MCU UART Bridge** | Uno `SoftwareSerial(RX=D3, TX=D2)` -> ESP8266 `SoftwareSerial(RX=GPIO 14, TX=GPIO 12)` | `9,600 bps` newline-terminated integer frames (`~25.0 ms` per 4-channel burst) |

---

## 4. Retrospective Architecture Decision Record (MADR v4.0)

* [ADR-0001 (Retrospective)](docs/adr/0001-architecture.md): Dual-MCU separation, `10,000`-trial Monte Carlo simulation boundary, Rev B `5 V -> 3.3 V` UART level shifting, and digital pin cleanup.

---

## 5. Known Limitations & Rev B Engineering Roadmap

1. **Rev B 5 V -> 3.3 V UART Level Shifter (Uno `D2` -> ESP8266 `GPIO 14`):** Arduino Uno outputs `5 V` UART logic directly into ESP8266 `GPIO 14` (`3.3 V` rated). **Rev B** adds a `1k / 2k` voltage divider or bidirectional logic level shifter on the Uno-to-ESP8266 TX/RX link.
2. **As-Built Pin-6 Alias Cleanup (`DHTPIN 6` / `pinIRd 6`):** In `smart-parking-arduino-uno.ino`, both `DHTPIN` and `pinIRd` reference digital pin `6` (only `pinIRa = A1` is sampled in `loop()`). **Rev B** moves `pinIRd` to an unused pin (`D5`) or removes the unused digital declaration.
3. **Framing Robustness:** Integer-offset ASCII frames lack CRC checksums and can collide if sensor readings exceed expected ranges. **Rev B** adopts a CRC-8 framed binary or delimited packet format.

---

## 6. Documentation Map (Diataxis) & Local Verification

### Tutorial (Quickstart)

1. Run the UART channel & threshold verification suite locally:
   ```bash
   python -m unittest discover -s tests -v
   ```
2. Open [Colab Lab 09](https://colab.research.google.com/github/oktafianbp/iot-smart-parking-safety-telemetry/blob/main/notebooks/09_smart_parking_uart_multiplex_and_safety.ipynb) to inspect the `10,000`-trial IR separation Monte Carlo **Simulation**.

### How-To Guides

* Copy `secrets.h.example` locally before configuring Wi-Fi and Blynk tokens on the ESP8266 gateway.
* CI compiles both `smart-parking-arduino-uno.ino` (`arduino:avr:uno`) and `smart-parking-esp8266.ino` (`esp8266:esp8266:nodemcuv2`) via `arduino-cli`.

### Reference

* [`tests/test_parking_telemetry.py`](tests/test_parking_telemetry.py) · [`docs/colab_09_smart_parking_uart.svg`](docs/colab_09_smart_parking_uart.svg) · [`docs/colab_09_summary.json`](docs/colab_09_summary.json) · [`secrets.h.example`](secrets.h.example)
* [SECURITY.md](SECURITY.md) · [CHANGELOG.md](CHANGELOG.md) · [GitLab Mirror](https://gitlab.com/oktafianbp)

### Explanation

Decoupling `5 V` multi-sensor polling on an Arduino Uno from Wi-Fi networking on an ESP8266 keeps local parking lighting and thermal fire alarms responsive even during Wi-Fi dropouts.

## License

Released under the [MIT License](LICENSE). Copyright (c) 2026 Oktafian Bayu Prakosa, S.T.
