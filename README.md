# Automated Embedded Functional Test Station

I used two ESP32 boards for these bench tests. The unit under test (UUT) responds to serial commands. The fixture reads the INA219 configuration register over I²C.

## UART command test

The [UUT](firmware/UUT/UUT.ino) listens at 115200 baud, 8N1. Set the serial monitor to **Newline**. The parser keeps every character before LF, so sending CRLF leaves a carriage return in the command and causes a mismatch.

| Send | Reply defined in firmware |
| --- | --- |
| `PING` | `PONG` |
| `VERSION?` | `1.0` |
| Unknown command | `Error` |

![PulseView shows PING on RX followed by PONG on TX](evidence/uart/ping-pong-115200.png)

The upper trace shows the request arriving on GPIO3. The lower trace shows the reply on GPIO1.

## I²C address test

I first probed the INA219 at `0x40`, then changed the target to the unused address `0x41`. The first probe returned an ACK and the second returned a NACK.

The fixture uses GPIO21 for SDA and GPIO22 for SCL at 100 kHz. VIN+ and VIN− were disconnected during the address test.

![PulseView shows a write to I²C address 0x40 followed by an ACK](evidence/i2c/I2C_04_INA219_ACK_Decoded.png)

The INA219 pulled SDA low during the ninth clock pulse to acknowledge the write address. PulseView marks this as **ACK**.

## I²C discovery and fault injection

I replaced the fixed probe with a [scanner](https://github.com/CarlosG100/embedded-functional-test-station/blob/646c806a2bdd18a4622678ed42d2cb970db815ff/firmware/Fixture/Fixture.ino) that checks all 112 addresses from `0x08` through `0x77`. It prints each responding address in hexadecimal, reports the count and waits one second before starting the next scan.

![PulseView shows a NACK at 0x3F followed by an ACK at 0x40](evidence/i2c/I2C_06A_Bus_Scan_Decoded.png)

With the INA219 connected, each scan found one device at `0x40`. I disconnected SDA and the count dropped to zero. Reconnecting SDA restored detection. The count alone cannot distinguish a broken SDA connection from other causes of a missing response.

## INA219 configuration register

I used Arduino Wire in the [fixture sketch](firmware/Fixture/Fixture.ino) to select register `0x00` at address `0x40`. A repeated START switches the transaction from a write to a two-byte read.

![PulseView shows the register pointer, repeated START, 39 and 9F, then NACK and STOP](evidence/i2c/I2C_07A_INA219_Register_Read_Decoded.png)

The fixture acknowledges `0x39` and sends a NACK after `0x9F` to end the read. I shifted the first byte left eight bits and combined it with the second using bitwise OR. Each read returned `0x399F`, the reset value in the [TI datasheet](https://www.ti.com/lit/ds/symlink/ina219.pdf).

Bit 13 (`BRNG = 1`) selects the 32 V bus range. Bits 12–11 (`PG = 3`) select the ±320 mV shunt range. These fields describe the configuration. The INA219 bus input is rated for up to 26 V.

[View the bench photos and decoded waveforms](EVIDENCE_INDEX.md) · [Bench test procedure](documentation/test-plans/INITIAL_VALIDATION_CHECKLIST.md)
