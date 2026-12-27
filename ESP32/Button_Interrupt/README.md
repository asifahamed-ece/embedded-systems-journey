# Button Interrupt with Debouncing

Counts button presses on an ESP32-S3 with a GPIO interrupt, using ESP-IDF with PlatformIO. The LED follows the button, and the main loop prints the count when it changes.

## Wiring

- Button between GPIO 17 and GND, using the internal pull-up.
- LED on GPIO 42 (the green onboard LED on the EdgeHax ESP32-S3 Pro).

## Build and run

    pio run -t upload -t monitor

## What I learned

- An interrupt handler must be short and never wait. Calling `printf` inside one resets the board.
- Every endless loop needs a delay, or the task watchdog complains.
- A button bounces on press and release, so a press counts only if the pin has been unchanged for 50 ms.
