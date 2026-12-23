# ADR-0001: Deterministic Arduino Sensor Scanning Decoupled From ESP8266 Wi-Fi I/O (Retrospective ADR)

- **Status:** Accepted with Rev B Hardware Roadmap (Retrospective ADR, updated 2026-12-22)
- **Owner:** Oktafian Bayu Prakosa, S.T.

## Context & Decision

Run real-time IR occupancy (`TCRT5000` analog `A1`, occupied `<= 850`), `LDR` lighting relay (`A0`/`14`, dark `>= 600`), `SW-420` shock (`D7`), and `DHT22` thermal fire checks (`>= 32 C`) on an **Arduino Uno** (`5 V` ADC), and multiplex compact integer telemetry offsets (`+200`, `+300`, `+1000`, `+2000`) over `9,600 bps` SoftwareSerial UART to an **ESP8266 NodeMCU** Wi-Fi gateway.

## Simulation Evidence & Rev B Hardware Mitigations

- **IR Bay Separation (Simulation):** The `100.00%` IR bay separation metric in Lab 09 is a **10,000-trial Monte Carlo simulation** around the bench-measured empty (`1000`) vs occupied (`550`) ADC baseline (`threshold = 850`).
- **Rev B 5 V -> 3.3 V UART Level Shifting:** Arduino Uno `TX` (`D2`, `5 V` logic) feeding ESP8266 NodeMCU `RX` (`GPIO 14`, `3.3 V` logic) requires a `1k / 2k` voltage divider or bidirectional logic level shifter in **Rev B** to protect the ESP8266 RX input.
- **Rev B Digital Pin Isolation:** In the as-built Uno sketch (`smart-parking-arduino-uno.ino`), `DHTPIN` and `pinIRd` both reference digital pin `6` (only `pinIRa = A1` is read in `loop()`). **Rev B** moves `pinIRd` to a dedicated unused digital pin (`D5`).

## Consequences

Keeps local parking lighting and `>= 32 C` thermal alarms deterministic regardless of Wi-Fi latency while clearly documenting Rev B electrical and pin-allocation fixes.
