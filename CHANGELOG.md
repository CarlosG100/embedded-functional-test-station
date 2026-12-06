# Changelog

## 2026-12-06

Documented the first bench configuration and collected the UART and I²C captures.

- The UUT accepts newline-terminated commands at 115200 baud. The bidirectional capture shows the exchange from `PING` to `PONG`.
- The fixture probes the INA219 bus at 100 kHz. The two address tests compare an ACK at `0x40` with a NACK at `0x41`.
- The fixture sketch remains set to `0x41` so the missing-device case can be repeated.

### Bench captures

Paired the decoded ACK and NACK transactions with the corresponding serial output. Added photographs of both assemblies and a UART start-bit capture.
