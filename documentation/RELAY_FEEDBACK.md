# Checking the relay contact

The relay clicked and its LED lit, yet the first automated ON check failed. The indicator told me the command reached the module. I needed a separate signal to confirm the contact closed.

[ESP32 sketch](../firmware/UUT/UUT_Relay_Output/UUT_Relay_Output.ino)

## Two independent checks

I supplied the KS0058 module with 5 V from the Korad. The unconnected IN1 measured about 46 mV. With a 3.3 V command through 1 kΩ, I measured about 2.2 V at IN1. I first checked the unloaded contacts with a continuity meter. NC and NO were open to each other in the resting state.

For feedback I connected COM to ESP32 ground and NO to GPIO33 with its internal pull-up enabled. NC was unused. GPIO32 starts LOW. The sketch waits 100 ms after each command, samples once, prints the verdict at 115200 baud and waits another three seconds.

| Command | GPIO32 | COM–NC by meter | COM–NO by meter | Expected GPIO33 |
| --- | --- | --- | --- | --- |
| ON | HIGH | Open | Continuity | LOW |
| OFF | LOW | Continuity | Open | HIGH |

## Diagnosing the mismatch

The [failed cycle](../evidence/relay/RELAY_02B_Control_Fault_Injection.png) shows ON FAIL and OFF PASS. An open ground return leaves the pull-up HIGH in both states, so an OFF pass alone can be misleading. I found a poor connection at COM, corrected it and [repeated the cycle](../evidence/relay/RELAY_02C_Fault_Recovery.png). Both states passed.

The filename refers to injection. The fault occurred during setup and I skipped the separate deliberate fault test. The screenshots record software decisions. The meter readings and connection repair come from bench notes. This check covers one unloaded channel. Contact resistance, switching time, bounce, endurance and loaded operation remain uncharacterized.
