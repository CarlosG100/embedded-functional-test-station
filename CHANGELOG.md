# Changelog

## 2026-12-10

- Checked relay contact feedback on GPIO33 against GPIO32 commands. Corrected a poor COM connection and verified both states.
- Analyzed four simulated unit records in Python. Generated a Pareto chart from one low and one high voltage failure.
- Discovered an ECB-VAV over BACnet MS/TP and read UI1 with an open input, a fixed resistor and a thermistor.

## 2026-12-09

- Read GPIO35 through a 10 kΩ / 10 kΩ divider and compared the first point with a multimeter. Added a separate Modbus sketch for live ADC data.
- Added Python firmware and voltage checks, combined verdicts and timestamped CSV records. [Four runs](results/functional_test_results.csv) cover nominal input, two injected faults and recovery.

- Measured [five DAC outputs](documentation/DAC_VOLTAGE_OUTPUT.md) and recorded deviations from the nominal model.
- Checked the NTC response to warming, open, short and reconnection. [Investigated a missed short](documentation/THERMISTOR_TROUBLESHOOTING.md) and verified the revised short diagnostic.

## Modbus RTU milestone (bench date unrecorded)

- Added a standalone ESP32 server and a Python check for holding register 40001. Confirmed 100 with zero retries on the initial read and verified both frames in PulseView.
- Tested a silent device address and an invalid register separately. [Test record](documentation/MODBUS_RTU.md)

## 2026-12-09

- Checked MAX3485 pin continuity, termination resistance and differential polarity. Recorded measured voltages and calculated termination current separately.
- Verified HELLO transmission and bidirectional PING/PONG on UART2 at 9600 baud. A 10 ms wait before enabling the driver resolved a corrupted reply on this bench. [Troubleshooting notes](documentation/RS485_TROUBLESHOOTING.md)

## 2026-12-08

- Verified LIS3DSH identification over SPI on the UUT. A continuous 16-bit transfer returned `0x3F`, matching the earlier I²C result.
- Documented the [SPI investigation](documentation/SPI_TROUBLESHOOTING.md) with register comparisons, serial output and decoded traces.

## 2026-12-07

- Replaced the fixed I²C probe with a scan of 112 addresses. The fixture prints responding addresses in hexadecimal and resets the count for each scan.
- Verified a NACK at `0x3F` followed by an ACK at `0x40` in PulseView.
- Confirmed that disconnecting SDA dropped the count from one to zero and reconnecting it restored detection.
- Replaced the scan loop with a two-byte INA219 configuration read using Arduino Wire. The fixture reports a failed read if the receive buffer holds fewer or more than two bytes.
- Verified the repeated START and final NACK in PulseView. Repeated reads returned `0x399F` with BRNG = 1 and PG = 3 (I2C-04, pass).

- Read INA219 bus voltage register `0x02` and converted bits 15–3 at 4 mV per count. The fixture followed a change from 5.00 V to 2.50 V without a firmware change. Recorded [three observations](results/I2C_08_Bus_Voltage_Validation.csv) across the two settings (I2C-05, functional pass).

- Read signed INA219 shunt voltage and calculated current with a nominal 1 kΩ load. Recorded 5.00 mA in the capture and 5.10 mA in the bench notes.
- Investigated an unexpected UUT address (`0x1E`). The identification sketch and PulseView both showed `0x3F` at register `0x0F`, consistent with LIS3DSH.

## 2026-12-06

Documented the first bench configuration and collected the UART and I²C captures.

- The UUT accepts newline-terminated commands at 115200 baud. The bidirectional capture shows the exchange from `PING` to `PONG`.
- The fixture probes the INA219 bus at 100 kHz. The two address tests compare an ACK at `0x40` with a NACK at `0x41`.
- The fixture sketch remains set to `0x41` so the missing-device case can be repeated.

### Bench captures

Paired the decoded ACK and NACK transactions with the corresponding serial output. Added photographs of both assemblies and a UART start-bit capture.
