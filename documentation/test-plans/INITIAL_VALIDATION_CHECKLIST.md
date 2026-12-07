# Bench test procedure

Record the date, board, firmware revision and analyzer settings for each run. Use the [bench wiring](../../hardware/README.md) for channel assignments.

## UART

1. Open the UUT serial port at 115200 baud, 8N1. Select LF as the line ending.
2. Send `PING` and check for `PONG`.
3. Compare the serial reply with the decoded TX channel. Inspect the start bit of P on RX. The nominal bit period is 8.68 µs.

## I2C-04 — INA219 configuration read

1. Use the [register reader](../../firmware/Fixture/Fixture.ino) with the INA219 at its reset defaults. Open Serial Monitor at 115200 baud.
2. Decode SDA on CH2 and SCL on CH3 at 100 kHz. Verify ACKs after the `0x40` write address, pointer `0x00` and `0x40` read address. Check for a repeated START between the pointer and read address.
3. Verify `0x39` ACK, `0x9F` NACK and STOP. Compare several serial output groups against `39`, `9F`, `399F`, `1`, `3` in order. Record any mismatch or `Register read failed` message.

## I²C scanner

Use the [fixture scanner](https://github.com/CarlosG100/embedded-functional-test-station/blob/646c806a2bdd18a4622678ed42d2cb970db815ff/firmware/Fixture/Fixture.ino) at 100 kHz with the INA219 as the only peripheral. Open the Serial Monitor at 115200 baud.

1. **I2C-03** — Check that successive scans print `Device Found At: 40` and `Total devices found: 1`. In PulseView, compare the NACK at `0x3F` with the ACK at `0x40`.
2. **I2C-03B** — Disconnect the INA219 SDA lead. Verify that complete scans report zero devices.
3. Reconnect SDA and verify that the fixture detects the device again. Record recovery separately from the disconnected result.

## Earlier fixed-address test

1. Confirm the INA219 is configured for `0x40` and no other device uses `0x41`.
2. Using the fixed-address sketch from commit `f88beeb`, set the target to `0x40` and check for an ACK and `INA219 DETECTED`.
3. Repeat at `0x41`. Check for a NACK and status 2. Save the serial output and the full transaction from START to STOP for both cases.
