# Changelog

## 2026-12-07

- Replaced the fixed I²C probe with a scan of 112 addresses. The fixture prints responding addresses in hexadecimal and resets the count for each scan.
- Verified a NACK at `0x3F` followed by an ACK at `0x40` in PulseView.
- Confirmed that disconnecting SDA dropped the count from one to zero and reconnecting it restored detection.
- Replaced the scan loop with a two-byte INA219 configuration read using Arduino Wire. The fixture reports a failed read if the receive buffer holds fewer or more than two bytes.
- Verified the repeated START and final NACK in PulseView. Repeated reads returned `0x399F` with BRNG = 1 and PG = 3 (I2C-04, pass).

## 2026-12-06

Documented the first bench configuration and collected the UART and I²C captures.

- The UUT accepts newline-terminated commands at 115200 baud. The bidirectional capture shows the exchange from `PING` to `PONG`.
- The fixture probes the INA219 bus at 100 kHz. The two address tests compare an ACK at `0x40` with a NACK at `0x41`.
- The fixture sketch remains set to `0x41` so the missing-device case can be repeated.

### Bench captures

Paired the decoded ACK and NACK transactions with the corresponding serial output. Added photographs of both assemblies and a UART start-bit capture.
