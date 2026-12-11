# Bench firmware

[UUT relay output and feedback](UUT/UUT_Relay_Output/UUT_Relay_Output.ino) drives GPIO32 and samples GPIO33 after 100 ms. The [contact test](../documentation/RELAY_FEEDBACK.md) covers both command states in one sketch. The earlier output-only capture shows a development step.

Each sketch runs independently. The UUT and fixture use separate ESP32 boards.

| Board | Sketch | Bench check |
| --- | --- | --- |
| UUT | [UART parser](UUT/UUT.ino) | Newline-delimited commands at 115200 baud |
| UUT | [I²C scanner](UUT/UUT_I2C_Scan/UUT_I2C_Scan.ino) | Probe addresses `0x08` through `0x77` and count responses |
| UUT | [I²C identification](UUT/UUT_LIS3DSH_I2C_Identification/UUT_LIS3DSH_I2C_Identification.ino) | Read `0x0F` at `0x1E` and compare with `0x3F` |
| UUT | [SPI identification](UUT/UUT_LIS3DSH_SPI_Identification/UUT_LIS3DSH_SPI_Identification.ino) | Send `0x8FFF` and check the low response byte |
| UUT | [Differential polarity](UUT/UUT_RS485_Electrical_Test.ino/UUT_RS485_Electrical_Test.ino) | Toggle GPIO17 every five seconds with EN high |
| UUT | [HELLO transmission](UUT/UUT_RS485_Transmit.ino/UUT_RS485_Transmit.ino) | Send seven UART frames and release EN after TX completion |
| UUT | [PING/PONG](UUT/UUT_RS485_Ping_Pong.ino/UUT_RS485_Ping_Pong.ino) | Ignore CR, recognize LF and wait 10 ms before enabling the reply |
| UUT | [Modbus RTU server](UUT/UUT_Modbus_RTU_Server/UUT_Modbus_RTU_Server.ino) | Serve 100 at offset 0 on device 1. [Function 03 check](../documentation/MODBUS_RTU.md) |
| UUT | [Standalone ADC](UUT/UUT_ADC_Voltage_Read/UUT_ADC_Voltage_Read.ino) | Print GPIO35 counts, mV and V once per second at 115200 baud |
| UUT | [Modbus ADC](UUT/UUT_Modbus_ADC/UUT_Modbus_ADC/UUT_Modbus_ADC.ino) | Serve firmware ID, counts and millivolts to the [Python test](../test-executive/modbus_adc_read.py) |
| UUT | [DAC sweep](UUT/UUT_DAC_Voltage_Output/UUT_DAC_Voltage_Output.ino) | GPIO25, five levels held for 15 seconds each |
| UUT | [Thermistor input](UUT/UUT_Thermistor_Input/UUT_Thermistor_Input.ino) | GPIO34, NTC_Thermistor 2.1.0, open and short checks every three seconds |
| Fixture | [INA219 shunt reader](Fixture/Fixture.ino) | Read signed register `0x01` and calculate current |

Earlier fixture revisions cover the address probe (`f88beeb`), scanner (`646c806`) and configuration read (`d253c81`). The [bus voltage results](../results/I2C_08_Bus_Voltage_Validation.csv) and [captures](../EVIDENCE_INDEX.md) document an intermediate sketch that was not saved separately.

[Wiring](../hardware/README.md) · [Validation checklist](../documentation/test-plans/INITIAL_VALIDATION_CHECKLIST.md) · [SPI investigation](../documentation/SPI_TROUBLESHOOTING.md)
