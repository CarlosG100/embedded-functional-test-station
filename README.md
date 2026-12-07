# Automated Embedded Functional Test Station

I used two ESP32 boards for these bench tests. The unit under test (UUT) responds to serial commands. The fixture scans the I²C bus and reports which addresses respond.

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

I replaced the fixed probe with a [scanner](firmware/Fixture/Fixture.ino) that checks all 112 addresses from `0x08` through `0x77`. It prints each responding address in hexadecimal, reports the count and waits one second before starting the next scan.

![PulseView shows a NACK at 0x3F followed by an ACK at 0x40](evidence/i2c/I2C_06A_Bus_Scan_Decoded.png)

With the INA219 connected, each scan found one device at `0x40`. I disconnected SDA and the count dropped to zero. Reconnecting SDA restored detection. The count alone cannot distinguish a broken SDA connection from other causes of a missing response.

[View the bench photos and decoded waveforms](EVIDENCE_INDEX.md) · [Bench test procedure](documentation/test-plans/INITIAL_VALIDATION_CHECKLIST.md)
