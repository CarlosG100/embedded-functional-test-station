# Bench test procedure

## December 10 checks

| Check | Acceptance criterion | Outcome |
| --- | --- | --- |
| [Relay](../RELAY_FEEDBACK.md) | Verify COM changes continuity between NC and NO. Sample NO after each command. Require LOW on ON and HIGH on OFF. | Initial ON failure. Both states passed after COM repair. |
| [Analysis](../MANUFACTURING_ANALYSIS.md) | Reconcile the four CSV rows with verdicts and cumulative counts. | 2 pass, 2 fail. Low/high/firmware counts 1/1/0. Cumulative 50/100/100%. |
| [BACnet](../BACNET_MSTP.md) | Discover the controller, read UI1 units, compare open and fixed resistance, then check for decreasing NTC resistance on warming. | Functional response observed. No accuracy tolerance assigned. |

Record the date, board, firmware revision and analyzer settings for each run. Use the [bench wiring](../../hardware/README.md) for channel assignments.

## Analog input and automated acceptance

1. Verify the [divider and common ground](../../hardware/README.md) before applying the stimulus. Use the standalone GPIO35 sketch at 12 bits and `ADC_11db`. Read counts and millivolts separately.
2. Compare the midpoint with the expected half-supply voltage. The bench notes report the following individual observations. The [captures](../../EVIDENCE_INDEX.md) show other samples.

| Supply | Ideal | DMM | Counts | ADC | Difference from ideal |
| ---: | ---: | ---: | ---: | ---: | ---: |
| 5.00 V | 2.500 V | 2.500 V | 2903–2906 | 2.539 V | +39 mV (+1.56%) |
| 2.50 V | 1.250 V | Skipped | 1370 | 1.275 V | +25 mV (+2.00%) |

Only the first point has a reported meter comparison. These observations establish functional response. Accuracy, linearity and uncertainty remain unqualified.

3. Load the integrated sketch and use the [three-register client](../MODBUS_RTU.md). Require ID 100 and 1.200 ≤ voltage ≤ 1.300 V. These limits apply to the nominal 1.25 V test only. They are demonstration limits.
4. Manually set the supply to 2.50, 2.00, 3.00 and 2.50 V in order. Run the client once at each setting with a distinct test ID. Keep limits fixed. Expect firmware to pass throughout and overall results PASS, FAIL, FAIL, PASS. A missing reply is a communication error, never a measured voltage failure.
5. Check the [log](../../results/functional_test_results.csv) for a single header and one appended row per successful read. The first two saved timestamps use month/day/year and minutes. The last two use year-month-day and seconds. Preserve the original precision.

## Standalone DAC and NTC checks

1. Run the [GPIO25 sweep](../DAC_VOLTAGE_OUTPUT.md) at 115200 baud. Record the meter units and voltage for each 15-second step. Check for increasing values at 0, 64, 128, 192 and 255. Compare with the unrounded nominal model. Keep standalone midpoint observations separate.
2. Measure the isolated probe resistance at room temperature and after warming. Use the [GPIO34 divider](../THERMISTOR_INPUT_AND_DIAGNOSTICS.md) and record the three-second reports. Expect resistance and voltage to decrease as temperature rises.
3. With the fixed upper resistor retained, check the open lower leg and a grounded midpoint separately. Require the corresponding fault label and suppression of temperature and resistance output. Reconnect the probe and verify normal values resume.
4. Record the sketch revision for each test. Review the [short-circuit correction](../THERMISTOR_TROUBLESHOOTING.md) before interpreting regression coverage. These are functional checks only.

## Modbus RTU functional checks

1. Use the [standalone server and PC client](../MODBUS_RTU.md). Verify the port assignments, 9600 baud and 8E1. Confirm `SERVER IS READY` on the separate debug port.
2. Request one register at offset 0 on device 1. Expect 100 and `Test passed`. Capture RX, TX and EN. Check both frames and CRCs against the linked record.
3. Change only the device ID to 2 with no second server present. Expect silence and a timeout after retries. Record the exception separately from any returned data.
4. Restore device 1 and change only the offset to 1. Expect an actual reply with function `0x83` and exception `0x02`. A timeout fails this case.
5. Restore device 1, offset 0, quantity 1 and expected value 100. For a new run, repeat the baseline and retain its result separately.

[Recorded outcomes](../../results/MODBUS_RTU_Validation.csv)

## RS-485 functional checks

Use the [RS-485 wiring record](../../hardware/README.md) and the three independent [UUT sketches](../../firmware/README.md). Save the serial windows and the UUT-side TX, RX and EN trace.

1. **Hardware.** With power disconnected and devices separated, check the module pad mapping and record resistance across each pair. The bench readings were 120 Ω and 18 kΩ.
2. **Polarity.** Leave the PC adapter disconnected. Run the electrical sketch. With red on A and black on B, verify positive A − B for logic 1 and negative for logic 0. GPIO17 alternates every five seconds with EN high. [Recorded readings](../../results/RS485_Electrical_Verification.csv)
3. **Transmit.** Connect the adapter for half-duplex communication. Set the PC port to 9600 baud, 8N1, and debug to 115200 baud. Confirm HELLO at the PC and EN high through the last stop bit.
4. **Receive and reply.** Use the PING/PONG sketch. Send `PING` with LF from the adapter port. Check for PING on debug and PONG on the adapter terminal. Verify EN low during RX, high for the reply and low after TX. Record missing or corrupted characters as a failure.
5. **Interpretation.** Compare the observed sequence with the [turnaround study](../RS485_TROUBLESHOOTING.md). The configured 10 ms delay is a working setting. No minimum interval or electrical compliance limit was established.

## UUT SPI identification

1. Check the [SPI wiring](../../hardware/README.md). Use the [UUT SPI sketch](../../firmware/UUT/UUT_LIS3DSH_SPI_Identification/UUT_LIS3DSH_SPI_Identification.ino) and open Serial Monitor at 115200 baud.
2. Decode D4–D7 as CLK, MOSI, MISO and active-low CS, respectively. Set mode 3 and MSB first. Check for an idle-high clock near 100 kHz during the transfer.
3. Inspect a complete CS assertion. Expect 16 continuous clocks with MOSI `8F FF`. Compare the second MISO byte with `0x3F`. The firmware prints PASS on a match and FAIL otherwise.
4. Confirm the serial result matches the decoded byte. Save both views. The [verified run](../SPI_TROUBLESHOOTING.md) returned `FF 3F` and PASS. The first byte is outside the ID comparison.

## UUT accelerometer identification

1. Use the UUT I²C connections in the wiring record. Run the [scanner](../../firmware/UUT/UUT_I2C_Scan/UUT_I2C_Scan.ino) at 100 kHz and record the responding address.
2. For the observed `0x1E` device, run the [identification sketch](../../firmware/UUT/UUT_LIS3DSH_I2C_Identification/UUT_LIS3DSH_I2C_Identification.ino). Check for `3F` and PASS at 115200 baud.
3. Verify pointer `0x0F`, repeated START, data `0x3F`, controller NACK and STOP in PulseView. A different byte yields FAIL and a missing byte yields ERROR. Only PASS was tested.

## I2C-06 and I2C-07 — Shunt voltage and current

1. Use the loaded fixture wiring and [shunt sketch](../../firmware/Fixture/Fixture.ino). Record the nominal supply and load. Estimate current from 5 V divided by 1 kΩ.
2. Read both bytes of `0x01` at `0x40`. Interpret the full word as signed with no right shift. Multiply by 10 µV per count, then divide by 0.1 Ω for amperes.
3. Compare the printed values with the calculation. Keep the [nominal prediction](../../results/I2C_09_INA219_Shunt_Current.csv) separate from instrument readings. No independent current check was performed.

## I2C-05 — Bus voltage comparison

1. Use the [no-load wiring](../../hardware/README.md) and a reader for bus register `0x02`. The original bus sketch was replaced by the shunt reader. Open Serial Monitor at 115200 baud.
2. Set the supply to 5.00 V, then 2.50 V without changing the sketch. At each setting record the DMM reading from VIN− to common ground and the serial output. Keep adjacent counts as separate observations.
3. Combine the high and low bytes from register `0x02`. Shift right three bits and multiply by 0.004 V per count. Check the result against the printed voltage.
4. Verify that the reported voltage follows the change in supply setting. Record INA219 minus DMM in mV and the absolute difference divided by the DMM reading as a percentage. The functional check covers conversion and response. No accuracy limit was applied.

[Recorded observations](../../results/I2C_08_Bus_Voltage_Validation.csv)

## UART

1. Open the UUT serial port at 115200 baud, 8N1. Select LF as the line ending.
2. Send `PING` and check for `PONG`.
3. Compare the serial reply with the decoded TX channel. Inspect the start bit of P on RX. The nominal bit period is 8.68 µs.

## I2C-04 — INA219 configuration read

1. Use the [configuration reader](https://github.com/CarlosG100/embedded-functional-test-station/blob/d253c8164aed9b584a2cf5044c6ad9f966584f17/firmware/Fixture/Fixture.ino) with the INA219 at its reset defaults. Open Serial Monitor at 115200 baud.
2. Decode SDA on CH2 and SCL on CH3 at 100 kHz. Verify ACKs after the `0x40` write address, pointer `0x00` and `0x40` read address. Check for a repeated START between the pointer and read address.
3. Verify `0x39` ACK, `0x9F` NACK and STOP. Compare several serial output groups against `39`, `9F`, `399F`, `1`, `3` in order. Record any mismatch or `Register read failed` message.

## I²C scanner

Use the [fixture scanner](https://github.com/CarlosG100/embedded-functional-test-station/blob/646c806a2bdd18a4622678ed42d2cb970db815ff/firmware/Fixture/Fixture.ino) at 100 kHz with the INA219 as the only peripheral. Open the Serial Monitor at 115200 baud.

1. **I2C-03** — Check that successive scans print `Device Found At: 40` and `Total devices found: 1`. In PulseView, compare the NACK at `0x3F` with the ACK at `0x40`.
2. **I2C-03B** — Disconnect the INA219 SDA lead. Verify that complete scans report zero devices.
3. Reconnect SDA and verify that the fixture detects the device again. Record recovery separately from the disconnected result.

## Earlier fixed-address test

1. Confirm the INA219 is configured for `0x40` and no other device uses `0x41`.
2. Using the fixed-address sketch from commit `f88beeb`, set the target to `0x40` and check for an ACK and `INA219 DETECTED`.
3. Repeat at `0x41`. Check for a NACK and status 2. Save the serial output and the full transaction from START to STOP for both cases.
