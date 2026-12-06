# ADR 0001: Deterministic Arduino Sensor Scanning Decoupled From ESP8266 Wi-Fi I/O

* **Status:** Accepted (2026-12-06)
* **Owner:** Oktafian Bayu Prakosa, S.T.

## Context & Decision

Run real-time IR occupancy, LDR relay, collision, and thermal fire checks on an Arduino Uno and multiplex compact integer telemetry offsets over UART to the ESP8266 Wi-Fi bridge.

## Consequences

Keeps local parking lighting and >= 32 C fire alarms responsive regardless of Wi-Fi latency.
