# Bench wiring

| Board | Signal | ESP32 pin | Analyzer |
| --- | --- | --- | --- |
| UUT | UART RX | GPIO3 | CH0 |
| UUT | UART TX | GPIO1 | CH1 |
| Fixture | INA219 SDA | GPIO21 | CH2 |
| Fixture | INA219 SCL | GPIO22 | CH3 |

The fixture supplies 3.3 V to the FeatherWing’s 3VO pin and shares ground with the sensor. VIN+ and VIN− were left open for the address probe.
