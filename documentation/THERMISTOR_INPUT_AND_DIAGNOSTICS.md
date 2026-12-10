# NTC thermistor input · December 9, 2026

The [GPIO34 sketch](../firmware/UUT/UUT_Thermistor_Input/UUT_Thermistor_Input.ino) uses a 10 kΩ fixed resistor from 3.3 V to ADC1_CH6 and a 10 kΩ NTC probe from that node to ground. As the probe warms, its resistance falls and the midpoint voltage decreases.

The independent meter checks gave 10.8 kΩ at room temperature and 7.2 kΩ after hand warming, a 33.3% decrease. With a nominal 3.3 V supply, `Vout = 3.3 × Rntc / (10000 + Rntc)` predicts 1.713 V and 1.381 V respectively. A 10 kΩ probe gives 1.650 V. The reported meter reading near 1.5 V occurred during cooling. The meter and serial samples were taken separately.

## Serial observations

| Capture | ADC count | mV | Calculated resistance | Temperature |
| --- | ---: | ---: | ---: | ---: |
| [Room](../evidence/analog/ANALOG_06A_Thermistor_Room_Temperature.png) | 1930 | 1764 | 11.48 kΩ | 22.17 °C |
| [Warmed](../evidence/analog/ANALOG_06B_Thermistor_Warmed_Response.png) | 1622 | 1478 | 8.11 kΩ | 30.58 °C |
| [Recovery](../evidence/analog/ANALOG_06E_Thermistor_Recovery.png) | 1949 | 1741 | 11.17 kΩ | 21.31 °C |

Every three seconds the sketch reads a 12-bit count and millivolts separately with `ADC_11db` attenuation. For a normal input it calculates `Rntc = 10000 × Vout / (3.3 − Vout)` in ohms. The installed NTC_Thermistor 2.1.0 library uses the ESP32 constructor with GPIO34, 10 kΩ fixed, 10 kΩ at 25 °C, beta 3435 K, 3300 mV and 4095 full-scale counts. Celsius, Fahrenheit and Kelvin calls take separate readings, so the values within one report can differ after unit conversion.

The observed direction of response agrees with an NTC probe. No calibrated temperature reference was used. Blank CSV fields indicate unavailable or inapplicable readings.

[Measurements](../results/thermistor_measurements.csv) · [Fault investigation](THERMISTOR_TROUBLESHOOTING.md)
