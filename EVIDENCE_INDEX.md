# Bench captures

## UART

| Capture | What to look for |
| --- | --- |
| [Hello](evidence/uart/hello.png) | The decoded text ends with carriage return and line feed. |
| [PING and PONG](evidence/uart/ping-pong-115200.png) | CH0 shows the request. CH1 shows the reply after the request ends. |
| [Serial Monitor](evidence/uart/UART_06_Serial_Commands.png) | The UUT starts with firmware 1.0 and returns PONG. The version shown comes from the startup banner. |
| [Start bit of P](evidence/uart/UART_07_Bit_Time_Measurement.png) | The cursors span the decoded start bit. Their rounded labels differ by about 9 microseconds. |

At 115200 baud the nominal bit period is 8.68 microseconds. RX stays low across the start bit and the first four data bits of P. The second cursor marks a decoder boundary, so the trace gives no independent edge-to-edge measurement of a single bit.

## I2C-04 · INA219 configuration read · December 7, 2026

| Capture | Expected | Observed |
| --- | --- | --- |
| [Serial Monitor](evidence/i2c/I2C_07_INA219_Register_Read.png) | High byte `0x39`, low byte `0x9F` | Repeated pairs of `39` and `9F` in that order. |
| [PulseView](evidence/i2c/I2C_07A_INA219_Register_Read_Decoded.png) | Pointer write followed by a repeated START and two-byte read | `0x40` write, `0x00`, repeated START, `0x40` read, `0x39` ACK, `0x9F` NACK, STOP. |
| [Register reconstruction](evidence/i2c/I2C_07B_INA219_Register_Reconstruction.png) | Reset value `0x399F` | `399F` follows each byte pair. |
| [Configuration fields](evidence/i2c/I2C_07C_INA219_Configuration_Bitmask.png) | BRNG = 1, PG = 3 | Each `399F` is followed by `1` and `3`. |

**Pass.** The fixture ends the read with a NACK on the last byte. The earlier unused-address test produced a NACK during the address phase.

## I²C peripheral discovery · December 7, 2026

| Test | Expected | Observed | Result |
| --- | --- | --- | --- |
| I2C-03 · Normal scan | One device at `0x40` | [Serial Monitor](evidence/i2c/I2C_06_Bus_Scan.png) repeatedly shows hexadecimal `40` and a count of 1. | Pass |
| I2C-03 · Address sequence | No response at `0x3F`, acknowledgment at `0x40` | [PulseView](evidence/i2c/I2C_06A_Bus_Scan_Decoded.png) shows the two consecutive write probes, first NACK and then ACK. | Pass |
| I2C-03B · SDA disconnected | Zero devices | [Serial Monitor](evidence/i2c/I2C_06C_Bus_Scan_Missing_Device.png) shows repeated counts of 0. | Pass |
| I2C-03B · SDA reconnected | Detection resumes | Confirmed at the bench after reconnection. No separate recovery capture was saved. | Pass |

The [scan loop](https://github.com/CarlosG100/embedded-functional-test-station/blob/646c806a2bdd18a4622678ed42d2cb970db815ff/firmware/Fixture/Fixture.ino) covers `0x08` through `0x77` inclusive. The analyzer image shows two neighboring addresses from that range. A zero count means no probe succeeded. The controlled wiring change identifies which fault was introduced.

## INA219 fixed-address probe · December 6, 2026

Both captures show a START, a seven-bit address, a write bit, the acknowledgment clock and a STOP. The fixture clock was set to 100 kHz.

| Address | PulseView | Arduino Serial Monitor | Result |
| --- | --- | --- | --- |
| `0x40` | [ACK](evidence/i2c/I2C_04_INA219_ACK_Decoded.png) | [INA219 DETECTED](evidence/i2c/I2C_02_INA219_Serial_Success.png) | Pass. The success branch runs when the return code is zero. |
| `0x41` | [NACK](evidence/i2c/I2C_05_INA219_NACK_Decoded.png) | [INA219 NOT DETECTED and code 2](evidence/i2c/I2C_03_INA219_Serial_Error.png) | Pass. The fixture reported the missing acknowledgment at the unused address. |

Compare SDA on the ninth clock in the [raw ACK](evidence/i2c/ina219-0x40-ack.png) and [raw NACK](evidence/i2c/I2C_03_Invalid_Address_0x41_NACK.png) traces. SDA is low for ACK and high for NACK. These checks establish address response only.

## Bench setup

[UUT and logic analyzer](evidence/assembly/Assembly_01_Initial__UUT_Bench_Setup.jpg) | [Fixture and INA219](evidence/assembly/fixture-bench.jpg)
