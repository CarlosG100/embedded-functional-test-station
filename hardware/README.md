# Bench wiring

## Relay and controller benches

- [KS0058 contact check](../documentation/RELAY_FEEDBACK.md) — external 5 V module supply, GPIO32 to IN1 through 1 kΩ, COM to ESP32 ground and NO to GPIO33 with pull-up. NC was unused during feedback testing.
- [ECB-VAV input check](../documentation/BACNET_MSTP.md) — separate 24 V DC controller bench. The PC adapter connected directly to NET+ and NET−. A fixed resistor and then an NTC probe supplied the UI1 stimulus.

## Standalone DAC and NTC setups · December 9, 2026

| Test | ESP32-WROOM-32D connection | Independent check |
| --- | --- | --- |
| [DAC1](../documentation/DAC_VOLTAGE_OUTPUT.md) | USB-powered UUT, GPIO25 output | Meter voltage relative to ESP32 ground |
| [NTC divider](../documentation/THERMISTOR_INPUT_AND_DIAGNOSTICS.md) | 3.3 V through a fixed 10 kΩ resistor to GPIO34, then through the probe to ground | Probe resistance measured separately at room temperature and after warming |

The GPIO34 sensor setup is separate from the GPIO35 supply divider. No DAC loopback was used.

## Analog input · December 9, 2026

The Korad positive terminal feeds R1 (10 kΩ). GPIO35 (ADC1_CH7) connects to the R1/R2 junction. R2 (10 kΩ) returns to Korad negative, shared with ESP32 ground. The divider drives the input-only pin externally and leaves UART2 and EN available. The RS-485 connections below are unchanged.

The nominal ratio is R2 / (R1 + R2) = 0.5. At 5.00 V, the ideal current is 0.25 mA through 20 kΩ and the midpoint is 2.50 V. At 2.50 V the ideal midpoint is 1.25 V. This passive scaling circuit has no dedicated input protection. [Setup photo](../evidence/assembly/ATE_03_Integrated_Analog_Functional_Test_Setup.jpg)

| Board | Signal | ESP32 pin | Analyzer |
| --- | --- | --- | --- |
| UUT | UART RX | GPIO3 | CH0 |
| UUT | UART TX | GPIO1 | CH1 |
| Fixture | INA219 SDA | GPIO21 | CH2 |
| Fixture | INA219 SCL | GPIO22 | CH3 |

The fixture supplies 3.3 V to the FeatherWing’s 3VO pin and shares ground with the sensor. VIN+ and VIN− were left open for the address probe.

## Modbus RTU on the same wiring

The ESP32-WROOM, DIYables MAX3485 and Premier Cable USB adapter stayed connected as shown below. UART2 used GPIO16 RX and GPIO17 TX at 9600 baud, 8E1. The ModbusRTU library controlled GPIO27 EN without the text sketch’s 10 ms delay. UART0 debug used COM13 at 115200 baud. The PC client used COM14. Verify port assignments on each PC. [Capture and timing](../documentation/MODBUS_RTU.md)

## UUT RS-485 wiring · December 9, 2026

The Keyestudio KS5019 ESP32-WROOM board uses its USB-C serial interface for programming and UART0 debugging. UART2 runs separately on explicitly assigned pins. UART1 is unused. GPIO27 was available for EN without reusing another assigned signal. The SPI and RS-485 tests reuse analyzer channels in separate setups.

| ESP32 UUT | DIYables MAX3485 pad | IC pin checked by continuity | Analyzer |
| --- | --- | --- | --- |
| 3.3 V | VCC | — | — |
| GND | UART-side GND | — | Common GND |
| GPIO17 TX | RXD | 4, DI | D4 |
| GPIO16 RX | TXD | 1, RO | D5 |
| GPIO27 | EN | 2, /RE and 3, DE | D6 |

The pad names follow the module’s perspective. EN low enables reception and disables the driver. EN high enables transmission and disables the receiver. The logic analyzer monitored the 3.3 V side.

For the PC link I connected TX+A to A, TX-B to B and adapter ground to module ground. The RX terminals were unused. The adapter drawing lists Premier Cable PCM-KW-469 with FT232RNL, UM213 and MAX485. I did not probe its internal enable signal. The UUT module uses a separate MAX3485.

Before connection I measured 120 Ω across the module pair and 18 kΩ across the adapter pair. I used the onboard termination without adding a second resistor on this short bench link. Biasing and termination were not qualified for other installations.

[Bench photo](../evidence/assembly/RS485_05_Bench_Test_Setup.jpg) · [Module](https://diyables.io/products/ttl-to-rs485-module-max3485-3.3v-uart-converter) · [Transceiver datasheet](https://www.analog.com/media/en/technical-documentation/data-sheets/MAX3483-MAX3491.pdf) · [USB adapter](https://www.premier-cable.store/products/usb-to-rs232-rs485-rs422-ttl-serial-cable)

## UUT SPI wiring · December 8, 2026

The same accelerometer moved from I²C to SPI. I removed the fixed CS and SDO connections used for I²C.

| ESP32 UUT | Module | Analyzer |
| --- | --- | --- |
| GPIO18, SCK | SCL/SPC | D4 |
| GPIO23, MOSI | SDA/SDI | D5 |
| GPIO19, MISO | SDO | D6 |
| GPIO5, active-low CS | CS | D7 |
| 3.3 V | VCC | — |
| GND | GND | GND |

The UUT used VSPI at 100 kHz, MSB first, mode 3 (CPOL = 1, CPHA = 1). CLK idles high. Data changes on falling edges and is sampled on rising edges. [Decoded transaction](../evidence/spi/SPI_04A_WHO_AM_I_16Bit_Transfer_Decoded.png)

## I2C-05 — No-load bus voltage setup

The USB-powered ESP32 supplied 3.3 V to the INA219. SDA and SCL stayed on GPIO21 and GPIO22. The Korad KA3005P supplied the voltage under test.

| Connection | Destination |
| --- | --- |
| Korad positive | INA219 VIN+ |
| Korad negative | Common ESP32 and INA219 ground |
| INA219 VIN− | No external load. The nominal 0.1 Ω onboard shunt connects VIN+ to VIN−. |
| DMM comparison | DC voltage from VIN− to common ground |

The bus register reports VIN− relative to ground. [Bench photograph](../evidence/assembly/Assembly_07_INA219_Bus_Voltage_Setup.jpg)

## Loaded INA219 and UUT accelerometer

For the current test, I kept the 5 V supply on VIN+ and added a nominal 1 kΩ resistor between VIN− and common ground. The USB-powered fixture read the drop across the onboard 0.1 Ω shunt.

The accelerometer used the separate UUT ESP32. Both boards use GPIO21 and GPIO22 on their respective I²C buses.

| Accelerometer pin | UUT during the I²C test |
| --- | --- |
| VCC and GND | 3.3 V and common ground |
| SDA and SCL | GPIO21 and GPIO22 |
| CS and SDO/SEL | 3.3 V and ground |

[Bench parts and instruments](bom/bench.csv)

## Hardware inventory — December 7, 2026

| Item | Bench status |
| --- | --- |
| ESP32 boards (2) | One runs the UART command parser. The other reads the INA219 over I²C. |
| INA219 FeatherWing | Responded at `0x40` and returned `0x399F` from register `0x00` with the same wiring used for discovery. |
| Logic analyzer | Captured UART, I²C and SPI transactions for decoding in PulseView. |
| Accelerometer module | Purchased as LIS3DH. Headers soldered. Address `0x1E` and ID `0x3F` indicate a likely LIS3DSH. |
