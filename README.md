# Automated Embedded Functional Test Station

I used two ESP32 boards for these bench tests. The unit under test (UUT) responds to serial commands. The fixture probes an INA219 and reports whether the device acknowledges its address.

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

The INA219 responded at `0x40`. I changed only the address to `0x41` to see how the fixture handled a missing acknowledgment. The [fixture sketch](firmware/Fixture/Fixture.ino) still runs that test once per second, so **INA219 NOT DETECTED** is the expected output on this bench.

The fixture uses GPIO21 for SDA and GPIO22 for SCL at 100 kHz. VIN+ and VIN− were disconnected during the address test.

![PulseView shows a write to I²C address 0x40 followed by an ACK](evidence/i2c/I2C_04_INA219_ACK_Decoded.png)

The INA219 pulled SDA low during the ninth clock pulse to acknowledge the write address. PulseView marks this as **ACK**.

[View the bench photos and decoded waveforms](EVIDENCE_INDEX.md) · [Bench test procedure](documentation/test-plans/INITIAL_VALIDATION_CHECKLIST.md)
