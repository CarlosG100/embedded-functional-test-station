# ESP32 DAC output · December 9, 2026

I measured GPIO25 (DAC1) relative to board ground on the USB-powered ESP32-WROOM-32D. The [standalone sketch](../firmware/UUT/UUT_DAC_Voltage_Output/UUT_DAC_Voltage_Output.ino) passes an 8-bit code to `dacWrite()` every 15 seconds. The serial monitor at 115200 baud prints calculated voltages. The meter supplies the independent readings.

## Five-point sweep

![Five DAC settings with the corresponding multimeter readings](../evidence/analog/ANALOG_05C_DAC_Five_Point_Test_Simple.jpg)

| Code | Model (V) | Meter (V) | Meter minus model (mV) |
| ---: | ---: | ---: | ---: |
| 0 | 0.000 | 0.0631 | +63.1 |
| 64 | 0.828 | 0.835 | +6.8 |
| 128 | 1.656 | 1.607 | −49.5 |
| 192 | 2.485 | 2.390 | −94.7 |
| 255 | 3.300 | 3.140 | −160.0 |

The sketch uses `3.3 × code / 255`. This endpoint model assigns about 12.94 mV per step across 256 codes. Differences use the unrounded calculation. The first meter reading is 63.1 mV.

All five sampled outputs increased in order. The positive output at zero and shortfall at full scale show why step size alone cannot predict accuracy. The actual reference was not measured. The test does not isolate offset, gain, reference variation, nonlinearity or meter uncertainty. No accuracy tolerance, calibration or full-code monotonicity claim follows from this sweep.

## Midpoint records

The initial notes report 1.624 V at code 128. [05A](../evidence/analog/ANALOG_05A_DAC_Midscale_Output.png) shows code 128. [05B](../evidence/analog/ANALOG_05B_DAC_DMM_Measurement.jpg) shows 1.608 V without a visible code. The sweep pairs 128 with 1.607 V. The records do not establish whether the initial notes and standalone photo refer to the same observation.

[Serial predictions](../evidence/analog/ANALOG_05C_DAC_Five_Point_Test.png) · [Measurement records](../results/dac_voltage_measurements.csv)
