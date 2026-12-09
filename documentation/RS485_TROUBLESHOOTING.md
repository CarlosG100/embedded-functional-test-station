# RS-485 turnaround: PING arrived, but the reply was corrupted

## Objective and setup

On December 9, 2026, I tested whether a PC could send `PING` and receive `PONG` over one half-duplex pair. The UUT was a Keyestudio KS5019 ESP32 with a 3.3 V DIYables MAX3485 module. A four-in-one USB adapter connected the PC to A, B and common ground. I used UART2 at 9600 baud, 8N1, and kept UART0 at 115200 baud for debug output. [Wiring and pin checks](../hardware/README.md) · [Bench photo](../evidence/assembly/RS485_05_Bench_Test_Setup.jpg)

## What worked separately

- **Transmit.** The PC received `HELLO` according to my bench notes. [PulseView](../evidence/rs485/RS485_03B_Direction_Control_Decoded.png) decoded `48 45 4C 4C 4F 0D 0A` on TX. EN stayed high through the seven frames and dropped afterward.
- **Receive.** I sent `PING` with LF from the adapter port. The ESP32 printed the command on its independent USB debug port. The receiver ignored CR, accumulated characters until LF and cleared the command after processing it.

## What failed when I combined the two

The ESP32 recognized `PING`, but the PC displayed garbled characters when the UUT replied immediately. This happened during normal development. I checked the wiring, serial settings and sequence of direction changes. Since each direction worked alone, I tested whether waiting before the reply would change the result.

EN controls which end can drive the pair. UART2 generates the actual data bits. Raising EN enables the UUT driver even before the first start bit goes out. I placed the delay **before raising EN**, leaving the UUT in receive mode during the wait.

| Wait before asserting EN | Observation | Record |
| --- | --- | --- |
| No deliberate wait | Corrupted reply | Bench notes |
| 1000 ms | PC received PONG | Bench notes |
| 10 ms | Correct request and reply, with EN high during the reply | [Terminals](../evidence/rs485/RS485_04A_PING_PONG_Communication.png) and [decoded trace](../evidence/rs485/RS485_04B_PING_PONG_Direction_Control.png) |

The final [UUT sketch](../firmware/README.md) waits 10 ms after recognizing the command, raises GPIO27, sends `PONG` followed by CR/LF, waits for TX completion with `Serial2.flush()` and returns EN low.

## Checking the timing

![UART-side RX shows PING, followed by an idle interval and PONG on TX while EN is high](../evidence/rs485/RS485_04B_PING_PONG_Direction_Control.png)

The screen scale places the request near 2450–2455 ms and the response near 2465–2471 ms. The gap is roughly 10 ms. These are visual estimates. No precision cursor measurement was made.

At 9600 baud with 8N1, each byte takes ten bits. The calculated bit time is 104.17 µs and each frame takes about 1.042 ms.

| Message | Frames | Calculated duration |
| --- | ---: | ---: |
| HELLO + CR/LF | 7 | 7.292 ms |
| PING + LF | 5 | 5.208 ms |
| PONG + CR/LF | 6 | 6.250 ms |

## Conclusion for functional testing

The delayed reply passed on this bench. The analyzer observed TX, RX and EN on the UUT logic side. It did not monitor differential A/B or the adapter driver enable. The timing change supports a turnaround hypothesis. Driver overlap remains unproven, and the minimum reliable delay and long-run failure rate are unknown.

Before rejecting a unit for a corrupted reply, I would check whether the request arrived intact, when the fixture released the bus and whether the unit held its driver active through the final stop bit. A valid local TX decode alone cannot establish what the remote terminal received.
