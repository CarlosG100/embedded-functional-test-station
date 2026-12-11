# Bench captures

## Relay, test analysis and BACnet — December 10, 2026

| Record | What the capture shows |
| --- | --- |
| [GPIO control](evidence/relay/RELAY_01A_GPIO_Control.png) | Alternating ON/OFF commands before contact feedback was added. |
| [Feedback](evidence/relay/RELAY_02A_Automated_Contact_Feedback.png) · [Mismatch](evidence/relay/RELAY_02B_Control_Fault_Injection.png) · [Recovery](evidence/relay/RELAY_02C_Fault_Recovery.png) | ON failed while OFF passed. Both passed after the COM repair. The fault was incidental despite the capture name. Meter checks were recorded by hand. |
| [Failure Pareto](results/failure_pareto.png) · [Analysis script](test-executive/analyze_test_results.py) | Four simulated IDs, two passes and one failure on each side of the voltage window. |
| [Discovery](evidence/bacnet/BACNET_02_MSTP_Device_Discovery.png) · [UI1](evidence/bacnet/BACNET_03_Analog_Input_Property_Read.png) | Device 364001, 177 objects and 55,000 Ω with the input open. |
| [Fixed resistor](evidence/bacnet/BACNET_04A_UI1_10K_Resistance_Test.png) · [Warmed probe](evidence/bacnet/BACNET_04C_UI1_Thermistor_Warmed.png) | 9,947.835 Ω and 7,597.298 Ω. The room reading comes from notes. No separate setup or room capture is indexed. |

## DAC and NTC checks · December 9, 2026

| Capture | Observation |
| --- | --- |
| [ANALOG_05A_DAC_Midscale_Output](evidence/analog/ANALOG_05A_DAC_Midscale_Output.png) | Initial code 128 |
| [ANALOG_05B_DAC_DMM_Measurement](evidence/analog/ANALOG_05B_DAC_DMM_Measurement.jpg) | Meter reads 1.608 V, code outside frame |
| [ANALOG_05C_DAC_Five_Point_Test](evidence/analog/ANALOG_05C_DAC_Five_Point_Test.png) | Five nominal voltages |
| [ANALOG_05C_DAC_Five_Point_Test_Simple](evidence/analog/ANALOG_05C_DAC_Five_Point_Test_Simple.jpg) | Five meter readings including 63.1 mV at zero |
| [ANALOG_06A_Thermistor_Room_Temperature](evidence/analog/ANALOG_06A_Thermistor_Room_Temperature.png) | Room, 22.17 °C |
| [ANALOG_06B_Thermistor_Warmed_Response](evidence/analog/ANALOG_06B_Thermistor_Warmed_Response.png) | Hand warmed, 30.58 °C |
| [ANALOG_06C_Thermistor_Open_Circuit](evidence/analog/ANALOG_06C_Thermistor_Open_Circuit.png) | Open detected, earlier short rule |
| [ANALOG_06D_Thermistor_Short_Circuit](evidence/analog/ANALOG_06D_Thermistor_Short_Circuit.png) | Revised short rule detects short |
| [ANALOG_06E_Thermistor_Recovery](evidence/analog/ANALOG_06E_Thermistor_Recovery.png) | Readings resumed, earlier short rule |

The initial missed short is recorded in the [case study](documentation/THERMISTOR_TROUBLESHOOTING.md) from bench notes. No separate failure capture was found.

## Analog functional test · December 9, 2026

| Capture | Visible evidence |
| --- | --- |
| [ANALOG 01A](evidence/analog/ANALOG_01A_ADC_2_5V_Measurement.png) | 5.00 V supply · visible readings include 2.536 and 2.543 V |
| [ANALOG 01B](evidence/analog/ANALOG_01B_ADC_1_25V_Measurement.png) | 2.50 V supply · visible readings include 1.274 and 1.280 V |
| [ANALOG 02](evidence/analog/ANALOG_02_Modbus_ADC_Read.png) | Three-register read · ID 100, 1372 counts, 1278 mV |
| [ANALOG 03A](evidence/analog/ANALOG_03A_Automated_Voltage_PASS.png) | Nominal · 1.275 V, both checks pass |
| [ANALOG 03B](evidence/analog/ANALOG_03B_Undervoltage_FAIL.png) | Undervoltage · 1.050 V, voltage fails |
| [ANALOG 03C](evidence/analog/ANALOG_03C_Overvoltage_FAIL.png) | Overvoltage · 1.528 V, voltage fails |
| [ANALOG 04A](evidence/analog/ANALOG_04A_Overall_Functional_Test_PASS.png) | Combined PASS · 1.280 V |
| [ANALOG 04B](evidence/analog/ANALOG_04B_Overall_Functional_Test_FAIL.png) | Combined FAIL · 1.027 V, firmware passes |
| [ATE 01](evidence/automation/ATE_01_Serial_Number_Traceability.png) | Earlier terminal session · entered IDs, conditions and timestamps |
| [ATE 03](evidence/assembly/ATE_03_Integrated_Analog_Functional_Test_Setup.jpg) | Integrated setup · supply shows 2.50 V, meter display blank |

The screenshots show development runs. The [final four records](results/functional_test_results.csv) come from a later sequence. The photo documents wiring only. The [procedure](documentation/test-plans/INITIAL_VALIDATION_CHECKLIST.md) separates reported meter readings from calculated values.

## Modbus RTU

| Capture | What it shows |
| --- | --- |
| [01A · Initial read](evidence/modbus/MODBUS_01A_Holding_Register_Read.png) | Device 1 returned `registers=[100]` with zero retries. |
| [01B · Python comparison](evidence/modbus/MODBUS_01B_Automated_Register_Test_PASS.png) | Expected 100, printed `100` and `Test passed`. |
| [02 · PulseView](evidence/modbus/MODBUS_02_Function03_Request_Response_Decoded.png) | Function 03 request and reply, CRC bytes and EN transitions. |
| [03A · ID 2](evidence/modbus/MODBUS_03A_Wrong_Device_ID_Timeout.png) | No response after three retries. Python raised `ModbusIOException`. |
| [04 · Offset 1](evidence/modbus/MODBUS_04_Invalid_Register_Exception.png) | Device 1 returned function 131 and exception 2. |

The terminal captures show successive script revisions. The [saved client](test-executive/modbus_register_read.py) uses ID 1 and offset 0. Only the successful exchange has a waveform. Negative tests were recorded at the terminal only. [Frame analysis](documentation/MODBUS_RTU.md)

## RS-485 · December 9, 2026

| Artifact | What it establishes |
| --- | --- |
| [03A · Arduino](evidence/rs485/RS485_03A_HELLO_Transmission.png) | The sender prints `RS485 message sent` on its USB debug port. PC receipt of HELLO is recorded in bench notes. |
| [03B · HELLO waveform](evidence/rs485/RS485_03B_Direction_Control_Decoded.png) | TX decodes as HELLO plus CR/LF. EN remains high across all seven frames. |
| [04A · Both terminals](evidence/rs485/RS485_04A_PING_PONG_Communication.png) | The UUT debug window shows PING and the adapter window shows PONG. |
| [04B · Turnaround](evidence/rs485/RS485_04B_PING_PONG_Direction_Control.png) | RX request, approximately 10 ms idle, TX reply and EN release on the UUT. |
| [05 · Bench assembly](evidence/assembly/RS485_05_Bench_Test_Setup.jpg) | ESP32, transceiver, USB adapter, logic analyzer and breadboard wiring. |

The [electrical readings](results/RS485_Electrical_Verification.csv) and [early delay trials](documentation/RS485_TROUBLESHOOTING.md) are transcribed from bench notes. Separate meter photos and the corrupted terminal response were not retained in the project.

## SPI · December 8, 2026

| Register | Arduino Serial Monitor | PulseView |
| --- | --- | --- |
| `CTRL_REG4` at `0x20` | [Repeated 7](evidence/spi/SPI_03_Even_Register_Read_Success.png) | [MOSI A0 FF, MISO FF 07](evidence/spi/SPI_03A_Even_Register_Read_Decoded.png). Two clock groups under one CS assertion. |
| `WHO_AM_I` at `0x0F` | [Repeated 3F and PASS](evidence/spi/SPI_04_WHO_AM_I_16Bit_Transfer_PASS.png) | [MOSI 8F FF, MISO FF 3F](evidence/spi/SPI_04A_WHO_AM_I_16Bit_Transfer_Decoded.png). Sixteen continuous clocks. |

Both saved reads succeeded. The initial `0xFF` and powered `0x00` responses are recorded in the [investigation](documentation/SPI_TROUBLESHOOTING.md) from bench notes only.

## UART

| Capture | What to look for |
| --- | --- |
| [Hello](evidence/uart/hello.png) | The decoded text ends with carriage return and line feed. |
| [PING and PONG](evidence/uart/ping-pong-115200.png) | CH0 shows the request. CH1 shows the reply after the request ends. |
| [Serial Monitor](evidence/uart/UART_06_Serial_Commands.png) | The UUT starts with firmware 1.0 and returns PONG. The version shown comes from the startup banner. |
| [Start bit of P](evidence/uart/UART_07_Bit_Time_Measurement.png) | The cursors span the decoded start bit. Their rounded labels differ by about 9 microseconds. |

At 115200 baud the nominal bit period is 8.68 microseconds. RX stays low across the start bit and the first four data bits of P. The second cursor marks a decoder boundary, so the trace gives no independent edge-to-edge measurement of a single bit.

## UUT accelerometer identification · December 7, 2026

The scan returned one device at `0x1E` according to the bench notes. No standalone scan image was found.

| Capture | Observation |
| --- | --- |
| [Arduino Serial Monitor](evidence/i2c/I2C_10A_LIS3DSH_WHO_AM_I.png) | The standalone UUT sketch repeatedly prints `3F` and `LIS3DSH Identification: PASS`. FAIL and ERROR were not exercised. |
| [PulseView](evidence/i2c/I2C_10B_LIS3DSH_WHO_AM_I_Decoded.png) | 4 MHz, 10 million samples selected. START → `0x1E` write ACK → `0x0F` ACK → repeated START → `0x1E` read ACK → `0x3F` NACK → STOP. |

The address bytes on the wire are `0x3C` and `0x3D`. The controller ends the single-byte read with a NACK. The electronic ID supports a likely LIS3DSH. Package markings were not checked.

## I2C-06 and I2C-07 · Loaded INA219 · December 7, 2026

The [serial capture](evidence/i2c/I2C_09_INA219_Shunt_Current.png) shows `0x0032`, 50 counts, 0.00050 V and 5.00 mA. The bench notes record `0x0033`, 51 counts, 0.00051 V and 5.10 mA. The [CSV](results/I2C_09_INA219_Shunt_Current.csv) separates both observations from the theoretical estimate. The load photo and DMM current comparison were intentionally skipped.

## I2C-05 · Bus voltage · December 7, 2026

| Evidence | Observation |
| --- | --- |
| [Bench setup](evidence/assembly/Assembly_07_INA219_Bus_Voltage_Setup.jpg) | Korad supply, USB-powered fixture and INA219 on the breadboard. |
| [5.00 V serial output](evidence/i2c/I2C_08_Bus_Voltage_Measurement.png) | `0x272A` gives 1253 counts and 5.012 V. |
| [DMM photograph](evidence/i2c/I2C_08A_Bus_Voltage_DMM_Comparison.jpg) | The meter displays 5.00 V. The bench notes record 4.99 V. The photograph and serial samples have no shared timestamp. |
| [2.50 V serial output](evidence/i2c/I2C_08B_Bus_Voltage_Multi_Point.png) | `0x139A` and `0x13A2` give 627 and 628 counts. The 2.49 V DMM reading comes from bench notes. |

[Three observations at two settings](results/I2C_08_Bus_Voltage_Validation.csv). The one-count change corresponds to 4 mV. Its cause remains undetermined.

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
