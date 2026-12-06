# Bench captures

## UART

| Capture | What to look for |
| --- | --- |
| [Hello](evidence/uart/hello.png) | The decoded text ends with carriage return and line feed. |
| [PING and PONG](evidence/uart/ping-pong-115200.png) | CH0 shows the request. CH1 shows the reply after the request ends. |
| [Serial Monitor](evidence/uart/UART_06_Serial_Commands.png) | The UUT starts with firmware 1.0 and returns PONG. The version shown comes from the startup banner. |
| [Start bit of P](evidence/uart/UART_07_Bit_Time_Measurement.png) | The cursors span the decoded start bit. Their rounded labels differ by about 9 microseconds. |

At 115200 baud the nominal bit period is 8.68 microseconds. RX stays low across the start bit and the first four data bits of P. The second cursor marks a decoder boundary, so the trace gives no independent edge-to-edge measurement of a single bit.

## INA219 address probe

Both captures show a START, a seven-bit address, a write bit, the acknowledgment clock and a STOP. The fixture clock was set to 100 kHz.

| Address | PulseView | Arduino Serial Monitor | Result |
| --- | --- | --- | --- |
| `0x40` | [ACK](evidence/i2c/I2C_04_INA219_ACK_Decoded.png) | [INA219 DETECTED](evidence/i2c/I2C_02_INA219_Serial_Success.png) | Pass. The success branch runs when the return code is zero. |
| `0x41` | [NACK](evidence/i2c/I2C_05_INA219_NACK_Decoded.png) | [INA219 NOT DETECTED and code 2](evidence/i2c/I2C_03_INA219_Serial_Error.png) | Pass. The fixture reported the missing acknowledgment at the unused address. |

Compare SDA on the ninth clock in the [raw ACK](evidence/i2c/ina219-0x40-ack.png) and [raw NACK](evidence/i2c/I2C_03_Invalid_Address_0x41_NACK.png) traces. SDA is low for ACK and high for NACK. These checks establish address response only.

## Bench setup

[UUT and logic analyzer](evidence/assembly/Assembly_01_Initial__UUT_Bench_Setup.jpg) | [Fixture and INA219](evidence/assembly/fixture-bench.jpg)
