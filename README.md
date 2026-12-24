# Dual-Controller Smart Parking Occupancy & Safety Monitor

[![Smart Parking Telemetry CI](https://github.com/oktafianbp/iot-smart-parking-safety-telemetry/actions/workflows/ci.yml/badge.svg)](https://github.com/oktafianbp/iot-smart-parking-safety-telemetry/actions/workflows/ci.yml)

Bench prototype splitting 5 V multi-sensor parking monitoring (Arduino Uno) from Wi-Fi dashboard uplink (ESP8266 NodeMCU) across a `9,600 bps` UART link.

* **Case Study & Pinout:** [oktafianbp.github.io/projects/smart-parking-telemetry/](https://oktafianbp.github.io/projects/smart-parking-telemetry/)
* **UART & IR Simulation Lab:** [Lab 09 Report](https://oktafianbp.github.io/labs/09-smart-parking-safety-telemetry/)

## Why Two Microcontrollers

An ESP8266 only provides one 10-bit ADC pin and can block local alarm loops while reconnecting to Wi-Fi. Offloading analog sensor polling and local LED/buzzer actuation onto an **Arduino Uno** keeps bay alerts responsive while streaming newline-delimited integer-offset frames (`+200`, `+300`, `+1000`, `+2000`) over `9,600 bps` SoftwareSerial to an **ESP8266 NodeMCU** forwarding to Blynk (`V0..V3`).

## Pinout, Bench Baselines & UART Channels

| Subsystem | Pin (Arduino Uno) | Bench Threshold | UART Offset -> Blynk |
| :--- | :--- | :--- | :--- |
| **Bay Occupancy (`TCRT5000` AO)** | `A1` (`pinIRa`) | Empty `1000`, occupied `550`; trigger `<= 850` -> `D10` LED | `val + 2000` -> `V1` |
| **Ambient Lighting (`LDR`)** | `A0` (`14`) | Bright `418`, dark `863`; trigger `>= 600` -> `D9` LED | `val + 1000` -> `V0` |
| **Thermal Safety (`DHT22`)** | `D6` (`DHTPIN`) | Ambient `26 °C`; alert `>= 32 °C` -> `D8` LED | `val + 200` -> `V2` |
| **Impact / Shock (`SW-420`)** | `D7` (`getar`) | Idle `0`, shock `1` -> `D11` LED + `D12` buzzer | `val + 300` -> `V3` |
| **UART Bridge** | Uno `RX=D3, TX=D2` -> ESP8266 `RX=GPIO 14, TX=GPIO 12` | `9,600 bps` 8N1 (`~25.0 ms` per 4-channel burst) | 4 channels (`V0..V3`) |

Annotated wiring diagram: [`docs/pinout_09_smart_parking.svg`](docs/pinout_09_smart_parking.svg).

## Testing & Flashing

```bash
python -m unittest discover -s tests -v
```

* Unit tests in [`tests/test_parking_telemetry.py`](tests/test_parking_telemetry.py) check integer-offset UART channel encoding/decoding and alarm thresholds.
* Copy `secrets.h.example` locally before configuring Wi-Fi and Blynk tokens on [`smart-parking-esp8266.ino`](smart-parking-esp8266.ino).
* GitHub Actions compiles both [`smart-parking-arduino-uno.ino`](smart-parking-arduino-uno.ino) (`arduino:avr:uno`) and [`smart-parking-esp8266.ino`](smart-parking-esp8266.ino) (`esp8266:esp8266:nodemcuv2`) via `arduino-cli`.
* Companion [Colab Lab 09](https://colab.research.google.com/github/oktafianbp/iot-smart-parking-safety-telemetry/blob/main/notebooks/09_smart_parking_uart_multiplex_and_safety.ipynb) models `100.00%` IR bay separation across 10,000 synthetic trials (**Simulation**).

## Hardware Caveats (Next Revision)

1. **5 V -> 3.3 V UART Level Shifting:** Uno `D2` drives 5 V TX logic directly into ESP8266 `GPIO 14` (3.3 V rated). Add a `1 kOhm / 2 kOhm` divider or logic level shifter on the UART link.
2. **Unused Pin-6 Alias:** `smart-parking-arduino-uno.ino` declares both `DHTPIN 6` and an unused `pinIRd 6` (only `pinIRa = A1` is sampled). Remove `pinIRd` or reassign it to `D5`.
3. **Checksum Framing:** Integer-offset ASCII frames lack CRC protection; switch to delimited CRC-8 frames for noisy garage runs.

## License

Released under the [MIT License](LICENSE).
