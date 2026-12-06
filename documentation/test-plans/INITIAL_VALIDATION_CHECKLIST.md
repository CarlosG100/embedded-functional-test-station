# Bench test procedure

Record the date, board, firmware revision and analyzer settings for each run. Use the [bench wiring](../../hardware/README.md) for channel assignments.

## UART

1. Open the UUT serial port at 115200 baud, 8N1. Select LF as the line ending.
2. Send `PING` and check for `PONG`.
3. Compare the serial reply with the decoded TX channel. Inspect the start bit of P on RX. The nominal bit period is 8.68 µs.

## I²C

1. Confirm the INA219 is configured for `0x40` and no other device uses `0x41`.
2. Run a probe at `0x40` and check for an ACK and `INA219 DETECTED`. The fixture sketch currently targets `0x41`, so the positive case requires a separate build.
3. Repeat at `0x41`. Check for a NACK and status 2. Save the serial output and the full transaction from START to STOP for both cases.
