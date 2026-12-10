# Reading one holding register over RS-485

## Live analog test · December 9, 2026

The [integrated server](../firmware/UUT/UUT_Modbus_ADC/UUT_Modbus_ADC/UUT_Modbus_ADC.ino) extends the single-register exercise below. Device 1 uses the same 9600 baud 8E1 link. The [ADC client](../test-executive/modbus_adc_read.py) requests three registers in one Function 03 read starting at offset 0.

| Offset | Reference | Value |
| ---: | ---: | --- |
| 0 | 40001 | Fixed firmware identifier 100 |
| 1 | 40002 | GPIO35 raw counts, 0–4095 |
| 2 | 40003 | GPIO35 millivolts from `analogReadMilliVolts()` |

The loop services `mb.task()` and refreshes offsets 1 and 2 via `mb.Hreg()` without an intentional delay. Raw counts and millivolts come from separate conversions. Python divides offset 2 by 1000 and uses the unrounded voltage for the limit check. Holding-register write permissions still need review before production use.

### Running the Python test

Use the Python environment listed below with the standard `csv` and `datetime` modules. From the repository root run `cd test-executive` and then `py -3.14 modbus_adc_read.py`. The relative output path depends on this working directory. Enter a simulated serial number and condition. The condition labels the row and does not determine the verdict.

The client appends a row per processed measurement to the [CSV](../results/functional_test_results.csv). It opens with `newline=""` and writes headers when `file.tell()` is zero. Protocol errors print `ERROR` without creating a measurement row. An unexpected exception can bypass serial cleanup. Operator entries are unchecked. Fixture ID, procedure revision and retest tracking remain open.

## Original fixed-register check

The [ESP32 server](../firmware/UUT/UUT_Modbus_RTU_Server/UUT_Modbus_RTU_Server.ino) initializes offset 0 to 100 and services requests with `mb.task()`. The [Python client](../test-executive/modbus_register_read.py) checks a known constant. This verifies the communication path and comparison logic. It provides no evidence of analog accuracy.

## Reproduce the check

The bench used Arduino ESP32 core 4.0.0, the ModbusRTU header from modbus-esp8266 4.1.0 (maintained by Alexander Emelianov), Python 3.14.2, PyModbus 3.16.3, pySerial 3.5 and PulseView. The installed package versions were checked locally.

Load the server using the [bench wiring](../hardware/README.md). Check the debug banner on COM13 at 115200. From the repository root, use `py -3.14 test-executive/modbus_register_read.py` with the adapter on COM14, 9600 baud, 8E1 and a one-second client timeout. Ports are specific to this setup.

## Function 03 on device 1

| UUT signal | Bytes in wire order | Interpretation |
| --- | --- | --- |
| RX | `01 03 00 00 00 01 84 0A` | Read one holding register starting at offset 0 (40001). |
| TX | `01 03 02 00 64 B9 AF` | Two data bytes, `00 64`, give decimal 100. |

![Decoded UART bytes and enable signal](../evidence/modbus/MODBUS_02_Function03_Request_Response_Decoded.png)

I checked the last two bytes of each frame separately. CRC-16/MODBUS starts at `0xFFFF`. XOR each input byte into the low byte, then shift right eight times, applying `0xA001` each time the outgoing bit is set. The request CRC is `0x0A84` and the response CRC is `0xAFB9`. Both appear low byte first. The libraries handle CRCs during operation. No corrupted frame was sent.

## Turnaround

At 9600 baud each bit takes 104.17 µs. One start bit, eight data bits, even parity and one stop bit give 11 bits per character, or 1.146 ms. EN stayed low during reception, rose for the reply and fell after transmission.

| Interval | Calculated | Estimated from trace |
| --- | ---: | ---: |
| Request, 8 characters | 9.167 ms | 9.2 ms |
| Silence, 3.5 character minimum | 4.010 ms minimum | 4.2 ms |
| Response, 7 characters | 8.021 ms | 8.0 ms |
| Start of request through end of response | — | 21.4 ms |

These estimates come from the screenshot scale. Bit width was not measured independently. One trace cannot establish timing compliance or explain the earlier [text reply issue](RS485_TROUBLESHOOTING.md).

## Two different failures

With ID 2, the client received no reply after three retries and raised `ModbusIOException`. With ID 1 and offset 1, the server answered with `0x83 0x02` (Illegal Data Address). The script prints `communication error` for that reply. Its exception details show that the request reached the server.

Both fault cases met their expected outcomes on review. Only the normal value comparison is automated. The client closes on its normal path. A timeout can bypass cleanup. A deliberate value mismatch, reliable exception handling and automatic result logging remain open.

[Procedure](test-plans/INITIAL_VALIDATION_CHECKLIST.md) · [Manually transcribed results](../results/MODBUS_RTU_Validation.csv) · [Evidence](../EVIDENCE_INDEX.md)
