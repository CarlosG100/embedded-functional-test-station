# Reading a controller input over BACnet MS/TP

I used YABE on a Windows PC to check whether changing the resistance at UI1 changed the value reported by a Distech Controls ECB-VAV. This was a separate, read-only bench exercise.

## Connection and discovery

| Item | Bench record |
| --- | --- |
| Supply | Korad at 24.00 V DC, 0.500 A limit, constant voltage. About 23.9 V at the controller and 0.060 A drawn, or roughly 1.43 W |
| Link | Premier Cable FTDI USB to RS-485 adapter on COM14, TX+ to NET+, TX− to NET−, 38400 baud, 8N1 |
| Network | YABE source MAC 0, controller DIP address 1, Max Master 127, Max Frames 1 |
| Termination | Controller EOL enabled, bias off, approximately 133 Ω measured. Adapter ground and shield unused on this short isolated bench |

POWER stayed on. Three STATUS blinks were consistent with a missing token during setup. The reason for the blinking supply indicator remains unresolved. I verified communication through discovery and successful reads.

I changed YABE’s source address from −1 to 0 to give the PC its own link address. The controller remained at MAC 1. Its device instance was 364001 (364000 + 1 on this controller). [Discovery](../evidence/bacnet/BACNET_02_MSTP_Device_Discovery.png) listed 177 objects. YABE logged ReadPropertyRequest, ReadPropertyMultipleRequest and ComplexAck during the session. These are application logs, without a wire-level capture.

## UI1 response

[Analog Input 1](../evidence/bacnet/BACNET_03_Analog_Input_Property_Read.png) reported ohms. Status flags were 0000, event state Normal, reliability No Fault Detected, Out of Service false and COV increment 10. The open reading alone does not establish an open-circuit alarm.

| Applied condition | Present Value | Interpretation |
| --- | ---: | --- |
| Open | 55,000 Ω | Upper reading observed |
| [Nominal 10 kΩ resistor](../evidence/bacnet/BACNET_04A_UI1_10K_Resistance_Test.png) | 9,947.835 Ω | 52.165 Ω below nominal (−0.522%) |
| Room-temperature NTC | About 10,991 Ω | Bench note |
| [Warmed NTC](../evidence/bacnet/BACNET_04C_UI1_Thermistor_Warmed.png) | 7,597.298 Ω | About 30.9% lower |

The resistance decreased as the probe warmed. YABE displayed the units supplied by the controller. I did not convert resistance to temperature or change the controller configuration. The nominal resistor comparison lacks an independent meter reference. No writes, COV subscription, output tests, triac operation or Python integration were part of this exercise.

[Recorded readings](../results/bacnet_ui1.csv)
