# Bench wiring

| Board | Signal | ESP32 pin | Analyzer |
| --- | --- | --- | --- |
| UUT | UART RX | GPIO3 | CH0 |
| UUT | UART TX | GPIO1 | CH1 |
| Fixture | INA219 SDA | GPIO21 | CH2 |
| Fixture | INA219 SCL | GPIO22 | CH3 |

The fixture supplies 3.3 V to the FeatherWing’s 3VO pin and shares ground with the sensor. VIN+ and VIN− were left open for the address probe.

## Hardware inventory — December 7, 2026

| Item | Bench status |
| --- | --- |
| ESP32 boards (2) | One runs the UART command parser. The other reads the INA219 over I²C. |
| INA219 FeatherWing | Responded at `0x40` and returned `0x399F` from register `0x00` with the same wiring used for discovery. |
| Logic analyzer | Captured UART and I²C transactions for decoding in PulseView. |
| LIS3DH modules | Received and headers soldered. Electrical and communication checks remain open. |
