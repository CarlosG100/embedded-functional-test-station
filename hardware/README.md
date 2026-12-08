# Bench wiring

| Board | Signal | ESP32 pin | Analyzer |
| --- | --- | --- | --- |
| UUT | UART RX | GPIO3 | CH0 |
| UUT | UART TX | GPIO1 | CH1 |
| Fixture | INA219 SDA | GPIO21 | CH2 |
| Fixture | INA219 SCL | GPIO22 | CH3 |

The fixture supplies 3.3 V to the FeatherWing’s 3VO pin and shares ground with the sensor. VIN+ and VIN− were left open for the address probe.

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
