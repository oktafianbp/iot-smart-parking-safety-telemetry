import unittest


def encode_uart_channels(ldr_adc: int, temp_c: float, impact: int, ir_adc: int) -> tuple[int, int, int, int]:
    """Mirror Arduino Uno offset multiplexing protocol."""
    return (ldr_adc + 1000, int(temp_c) + 200, int(impact) + 300, ir_adc + 2000)


def decode_esp8266_packet(raw: int) -> tuple[str, int]:
    """Mirror ESP8266 UART packet demultiplexing."""
    if 200 <= raw <= 299:
        return ("temp_c", raw - 200)
    if 300 <= raw <= 399:
        return ("impact", raw - 300)
    if 1000 <= raw <= 1999:
        return ("ldr_adc", raw - 1000)
    if raw >= 2000:
        return ("ir_adc", raw - 2000)
    raise ValueError(f"Unknown frame {raw}")


class SmartParkingProtocolTests(unittest.TestCase):
    def test_uart_channel_round_trip_and_bench_baselines(self):
        # Verified bench readings: LDR dark 863, Temp 32 C fire warning, Impact 1, IR occupied 550
        packets = encode_uart_channels(ldr_adc=863, temp_c=32.0, impact=1, ir_adc=550)
        decoded = dict(decode_esp8266_packet(p) for p in packets)
        self.assertEqual(decoded, {"ldr_adc": 863, "temp_c": 32, "impact": 1, "ir_adc": 550})
        self.assertTrue(decoded["ldr_adc"] >= 600)
        self.assertTrue(decoded["temp_c"] >= 32)
        self.assertTrue(decoded["ir_adc"] <= 850)


if __name__ == "__main__":
    unittest.main()
