# Why a grounded sensor input reported 134.85 °C

I replaced the lower NTC probe with a jumper to ground, leaving the fixed 10 kΩ resistor in place. I expected the short diagnostic to suppress the temperature calculation. The original firmware reported NORMAL, 449.65 Ω and 134.85 °C. These are invalid sensor estimates. The initial failure is documented in the bench notes only.

## What the threshold missed

The raw ADC count was 0. The separate millivolt read returned 142 mV, above the original 100 mV short threshold. The code entered the normal branch. This explains the classification error. The cause of the difference between the ADC readings remains unresolved.

## Revised decision order

1. Report a short if the millivolt reading is ≤100 or the raw count is ≤10.
2. Otherwise report an open if the reading is ≥3000 mV or the raw count is ≥4090.
3. Otherwise calculate resistance and report temperatures.

The [saved sketch](../firmware/UUT/UUT_Thermistor_Input/UUT_Thermistor_Input.ino) limits calculations to the third branch. The thresholds are preliminary bench criteria. A disconnected probe leaves the node pulled toward 3.3 V. A jumper to ground takes it toward 0 V.

## Retest evidence

- [06D](../evidence/analog/ANALOG_06D_Thermistor_Short_Circuit.png) shows the revised rule and SHORT CIRCUIT.
- [06C](../evidence/analog/ANALOG_06C_Thermistor_Open_Circuit.png) shows OPEN CIRCUIT. [06E](../evidence/analog/ANALOG_06E_Thermistor_Recovery.png) shows readings after reconnection. Both screenshots display the earlier short rule. The operator reported successful regression checks, but these two images cannot establish the revision used for the final retest.

The fault branches print labels only. The [test log](../results/thermistor_fault_injection_results.csv) leaves missing fault values blank. Recovery means normal readings resumed, without requiring a return to the exact starting temperature.
