# I2C I/O Expander

Controls LEDs through a PI4IOE5V9535 16-bit I/O expander, using an ESP32 DevKit V1 and ESP-IDF with PlatformIO. Two I2C wires control up to 16 pins. The program scans for the chip, then runs one light back and forth across the LEDs.

## Wiring

- GPIO 21 to SDA, GPIO 22 to SCL, 3.3 V to VCC and GND to GND.
- A 4.7k pull-up resistor from SDA to 3.3 V and another from SCL to 3.3 V. The code also turns on the ESP32's internal pull-ups, but they are weak.
- A0, A1 and A2 set the address, from 0x20 to 0x27. The code uses 0x22 (A1 high, A0 and A2 low). Change `DEVICE_ADDR` to match yours.
- Each LED goes from 3.3 V through a resistor to an expander pin, starting at IO0_0.

## Build and run

    pio run -t upload -t monitor

## What I learned

- A write is the chip's address, a register number, then the data. After one data byte, the chip moves to the other register in the pair, so three bytes set all 16 pins.
- Pins start as inputs. Setting the output values before the direction stops the LEDs flashing.
- With the LED tied to 3.3 V, 0 turns it on and 1 turns it off.
- One write changes 8 pins, so the code remembers all 16 in one variable to change a single LED.
- I2C chips only pull the lines low. Without pull-ups, nothing answers the scan.

Datasheet: [PI4IOE5V9535](https://www.diodes.com/datasheet/download/PI4IOE5V9535.pdf)
