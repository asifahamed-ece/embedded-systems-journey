# ESP-NOW Sender and Receiver

An ESP32-S3 sends a packet counter to an ESP32 DevKit over ESP-NOW every 2 seconds, using ESP-IDF with PlatformIO. The sender prints whether each packet was acknowledged, and the receiver prints the sender's MAC address and the message.

## Build and run

Flash the receiver first and note the MAC address it prints:

    cd receiver
    pio run -t upload -t monitor

Put that address in `RXR_MAC` in `sender/src/main.c`, then flash the sender:

    cd sender
    pio run -t upload -t monitor

With both boards connected, add `--upload-port` and `--monitor-port` to choose the board.

## What I learned

- Both boards must be on the same Wi-Fi channel, or the sender reports a failed send.
- The peer's channel must match the sender's own channel, or ESP-NOW refuses to send.
- A successful send means the receiver's radio acknowledged the packet.
