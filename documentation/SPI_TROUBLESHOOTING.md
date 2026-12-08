# Why did one SPI register read work while the ID read failed?

On December 8, 2026, I used the UUT ESP32 to read the same accelerometer that had returned `0x3F` over [I²C](../evidence/i2c/I2C_10B_LIS3DSH_WHO_AM_I_Decoded.png). My acceptance criterion was a second-byte response of `0x3F` from `WHO_AM_I` (`0x0F`), with the serial result and the decoded bus transaction in agreement.

## Isolating the failure

My first attempt returned `0xFF` before I finished connecting sensor power and ground. After I connected both, the ID read returned `0x00`. These early results come from my bench notes.

1. I temporarily held CS low longer so I could check both logic states with a multimeter. That confirmed the pin could switch. I used PulseView to check what happened during the short transaction.
2. I saw the expected `0x8F` read command. CS stayed low across two groups of eight clocks with a pause between them.
3. A second module gave the same incorrect ID. Changing the dummy byte from `0x00` to `0xFF` did not restore the ID read.
4. I tried `CTRL_REG4` at `0x20`. Its reset value is `0x07` in the [ST register map](https://www.st.com/resource/en/datasheet/lis3dsh.pdf). The [serial output](../evidence/spi/SPI_03_Even_Register_Read_Success.png) and waveform agreed. The bus could return valid data, so I focused on how the ID read was framed.

## What the analyzer showed

| Register | Transfer | MOSI | MISO | Data byte |
| --- | --- | --- | --- | --- |
| `CTRL_REG4` | Two 8-bit calls | `A0 FF` | `FF 07` | `0x07` |
| `WHO_AM_I` | One 16-bit call | `8F FF` | `FF 3F` | `0x3F` |

![CTRL_REG4 returns 07 despite the pause between clock groups](../evidence/spi/SPI_03A_Even_Register_Read_Decoded.png)

The pause is visible while CS stays low. This is the successful control-register read. No saved trace of the failed ID read was available.

![WHO_AM_I returns 3F during the second half of a continuous 16-clock transfer](../evidence/spi/SPI_04A_WHO_AM_I_16Bit_Transfer_Decoded.png)

## Working change and verification

I replaced the two byte transfers with one `SPI.transfer16()` call. The [UUT sketch](../firmware/UUT/UUT_LIS3DSH_SPI_Identification/UUT_LIS3DSH_SPI_Identification.ino) sets bit 7 of `0x0F` to form `0x8F`, shifts the command into the upper byte and appends `0xFF` to generate the remaining clocks. The first received byte coincides with the command. Masking `0xFF3F` with `0x00FF` selects the ID.

At 100 kHz, mode 3, MSB first, the clock idled high and CS stayed low for 16 continuous clocks. PulseView showed `0x3F` and the [Serial Monitor](../evidence/spi/SPI_04_WHO_AM_I_16Bit_Transfer_PASS.png) repeatedly printed `3F` and `PASS`.

## What the result establishes

The continuous transfer restored identification on this setup. Timing is a plausible explanation. The saved traces use different registers, and no controlled gap sweep was performed. They cannot establish a maximum gap or prove an internal device defect.

For a manufacturing test, I would record the command, returned byte and CS timing alongside a failed ID check. A known register read provides a way to investigate the fixture and communication path before rejecting a unit.
