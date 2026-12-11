# Automated Embedded Functional Test Station

I used two ESP32 boards for these bench tests. The unit under test (UUT) runs separate sketches for UART commands, I²C discovery, accelerometer identification and half-duplex RS-485. The fixture reads the INA219 and calculates current from the shunt voltage.

The PC now checks a firmware identifier and a live analog input over Modbus RTU. I set the supply manually. Python evaluates both checks and appends the results to a CSV file. The [firmware inventory](firmware/README.md) maps each sketch to its board and evidence.

## How the tests fit together

| Test path | What I verified |
| --- | --- |
| PC → USB/RS-485 → ESP32 UUT | Python reads Modbus registers, checks firmware and input voltage, then logs the result by serial number. |
| CSV → [Python analysis](documentation/MANUFACTURING_ANALYSIS.md) | Two nominal runs passed. The two deliberate voltage faults account for one failure each. |
| ESP32 → relay → ESP32 | A [contact feedback check](documentation/RELAY_FEEDBACK.md) caught a poor COM connection even though the relay clicked. Both states passed after repair. |
| YABE → RS-485 → [ECB-VAV](documentation/BACNET_MSTP.md) | I read UI1 over BACnet MS/TP and watched resistance drop from about 10.99 kΩ to 7.60 kΩ as I warmed an NTC probe. |

The relay sketch runs independently. The BACnet check uses a separate controller.

## Analog functional test

![ESP32 bench with the divider, RS-485 interface and supply set to 2.50 V](evidence/assembly/ATE_03_Integrated_Analog_Functional_Test_Setup.jpg)

I varied the supply while leaving the software limits fixed. Two equal resistors halve the supply voltage at GPIO35. The [Python client](test-executive/modbus_adc_read.py) requires firmware ID 100 and a measured input from 1.200 through 1.300 V. Both checks must pass.

| Run | Input condition | ADC voltage | Firmware | Overall |
| --- | --- | ---: | --- | --- |
| EFTS-001 | Nominal | 1.271 V | PASS | PASS |
| EFTS-002 | Undervoltage | 1.026 V | PASS | FAIL |
| EFTS-003 | Overvoltage | 1.542 V | PASS | FAIL |
| EFTS-004 | Nominal restored | 1.276 V | PASS | PASS |

All four decisions matched expectations. The two deliberate faults failed only the voltage check. I used four simulated serial numbers on one board to exercise logging and recovery. These runs cannot establish production yield.

![Failure Pareto with one undervoltage, one overvoltage and zero firmware failures](results/failure_pareto.png)

[Original CSV](results/functional_test_results.csv) · [Test procedure](documentation/test-plans/INITIAL_VALIDATION_CHECKLIST.md) · [Register map](documentation/MODBUS_RTU.md) · [Bench captures](EVIDENCE_INDEX.md)

## Analog output and sensor faults

I checked five [DAC output levels](documentation/DAC_VOLTAGE_OUTPUT.md) with a multimeter. Output rose from 63.1 mV to 3.140 V across the five codes. The endpoint differences illustrate why an 8-bit code alone cannot establish voltage accuracy.

In a separate [thermistor test](documentation/THERMISTOR_INPUT_AND_DIAGNOSTICS.md), a grounded input initially produced a temperature estimate of 134.85 °C. I added a raw ADC boundary check and repeated the fault. The firmware then reported a short and skipped temperature conversion. [Troubleshooting and retest evidence](documentation/THERMISTOR_TROUBLESHOOTING.md)

Both checks use standalone sketches and are independent of the Python sequence.

## Modbus RTU register check

I set holding register 40001 to 100 on the ESP32. A [Python client](test-executive/modbus_register_read.py) read offset 0 using Function 03 and printed `Test passed` when the value matched. I then changed one request field at a time. Device 2 never replied. Device 1 replied to an undefined offset with Illegal Data Address. That distinction tells me whether to check communication first or review the register map.

![PulseView shows the request on RX, the reply on TX and EN high during the reply](evidence/modbus/MODBUS_02_Function03_Request_Response_Decoded.png)

[Frame analysis and dependencies](documentation/MODBUS_RTU.md) · [Bench results](results/MODBUS_RTU_Validation.csv) · [Test procedure](documentation/test-plans/INITIAL_VALIDATION_CHECKLIST.md)

## RS-485 request and response

I connected the ESP32 to a PC through a MAX3485 module and a USB-to-RS-485 adapter. I kept USB debugging on UART0 at 115200 baud and used UART2 at 9600 baud, 8N1, for the link. GPIO27 switches the transceiver between receive and transmit.

![ESP32 UUT, MAX3485 module, USB serial adapter and logic analyzer on the bench](evidence/assembly/RS485_05_Bench_Test_Setup.jpg)

With the adapter disconnected, I measured +1.3 V from A to B for logic 1 and −1.3 V for logic 0. That confirmed [polarity reversal](results/RS485_Electrical_Verification.csv) under the bench load.

The PC received `HELLO` and the ESP32 received `PING`. When I combined the two directions, the immediate reply arrived corrupted. Waiting 10 ms before enabling the driver produced a readable `PONG`. PulseView showed EN low during reception and high through the reply.

[See the turnaround investigation and decoded waveform](documentation/RS485_TROUBLESHOOTING.md) · [View both terminals](evidence/rs485/RS485_04A_PING_PONG_Communication.png)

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

I used Arduino Wire in the [configuration sketch](https://github.com/CarlosG100/embedded-functional-test-station/blob/d253c8164aed9b584a2cf5044c6ad9f966584f17/firmware/Fixture/Fixture.ino) to select register `0x00` at address `0x40`. A repeated START switches the transaction from a write to a two-byte read.

![PulseView shows the register pointer, repeated START, 39 and 9F, then NACK and STOP](evidence/i2c/I2C_07A_INA219_Register_Read_Decoded.png)

The fixture acknowledges `0x39` and sends a NACK after `0x9F` to end the read. I shifted the first byte left eight bits and combined it with the second using bitwise OR. Each read returned `0x399F`, the reset value in the [TI datasheet](https://www.ti.com/lit/ds/symlink/ina219.pdf).

Bit 13 (`BRNG = 1`) selects the 32 V bus range. Bits 12–11 (`PG = 3`) select the ±320 mV shunt range. These fields describe the configuration. The INA219 bus input is rated for up to 26 V.

## INA219 bus voltage

I changed the Korad supply from 5.00 V to 2.50 V with no external load. The earlier fixture sketch read register `0x02` at address `0x40`. Shifting `0x272A` right three bits gave 1253 counts. At 4 mV per count, that works out to 5.012 V.

| Supply setting | DMM (bench notes) | INA219 | INA219 minus DMM |
| --- | --- | --- | --- |
| 5.00 V | 4.99 V | 5.012 V | +22 mV |
| 2.50 V | 2.49 V | 2.508 V | +18 mV |
| 2.50 V | 2.49 V | 2.512 V | +22 mV |

![Serial Monitor shows 627 and 628 counts at the same 2.50 V setting](evidence/i2c/I2C_08B_Bus_Voltage_Multi_Point.png)

The fixture followed the voltage change. At 2.50 V the two readings differed by one count (4 mV). The [meter photo](evidence/i2c/I2C_08A_Bus_Voltage_DMM_Comparison.jpg) shows 5.00 V. I used the 4.99 V reading recorded in my notes for the [comparison](results/I2C_08_Bus_Voltage_Validation.csv). Meter calibration and accuracy were unknown, so this test establishes functional response only.

## INA219 shunt voltage and current

I connected a nominal 1 kΩ load from VIN− to ground with the supply set to 5 V. That gives an expected current of about 5 mA. The [fixture sketch](firmware/Fixture/Fixture.ino) reads register `0x01` as a signed 16-bit value. Each count represents 10 µV across the nominal 0.1 Ω shunt.

The [saved capture](evidence/i2c/I2C_09_INA219_Shunt_Current.png) shows 50 counts, or 0.500 mV. Dividing by 0.1 Ω gives 5.00 mA. My bench notes also record 51 counts (5.10 mA). The [results](results/I2C_09_INA219_Shunt_Current.csv) compare both readings with the nominal load prediction. I did not measure current independently with the DMM.

## Identifying an unexpected I²C device

I expected a [LIS3DH](https://www.st.com/resource/en/datasheet/lis3dh.pdf) at `0x18` with SDO grounded. The [UUT scanner](firmware/UUT/UUT_I2C_Scan/UUT_I2C_Scan.ino) found one device at `0x1E`. I read `WHO_AM_I` at register `0x0F` to find out which device was responding.

![PulseView shows a pointer write to 0x0F and a read of 0x3F from address 0x1E](evidence/i2c/I2C_10B_LIS3DSH_WHO_AM_I_Decoded.png)

The address and reply match the [LIS3DSH datasheet](https://www.st.com/resource/en/datasheet/lis3dsh.pdf), tables 10 and 20. The LIS3DH would return `0x33`. The [identification sketch](firmware/UUT/UUT_LIS3DSH_I2C_Identification/UUT_LIS3DSH_I2C_Identification.ino) compares the byte with `0x3F` and [reported PASS](evidence/i2c/I2C_10A_LIS3DSH_WHO_AM_I.png). I did not inspect the package marking.

## SPI identification and troubleshooting

The accelerometer returned `0x3F` over I²C, but my first powered SPI read returned `0x00`. A second module behaved the same way. Reading `CTRL_REG4` returned the expected `0x07`, which showed that the bus could carry valid data.

I changed the [UUT sketch](firmware/UUT/UUT_LIS3DSH_SPI_Identification/UUT_LIS3DSH_SPI_Identification.ino) to send the command and dummy byte in one 16-bit transfer. The analyzer showed `8F FF` on MOSI and `FF 3F` on MISO. The sketch extracted the low byte and printed **PASS**.

![PulseView shows CS low across 16 clocks and the returned ID 3F](evidence/spi/SPI_04A_WHO_AM_I_16Bit_Transfer_Decoded.png)

[See the troubleshooting steps and compare the two clock patterns](documentation/SPI_TROUBLESHOOTING.md).

[View the bench photos and decoded waveforms](EVIDENCE_INDEX.md) · [Bench test procedure](documentation/test-plans/INITIAL_VALIDATION_CHECKLIST.md)
