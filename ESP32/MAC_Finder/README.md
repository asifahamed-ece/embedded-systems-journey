# ESP32 MAC Finder

Prints the ESP32's MAC addresses (base, Wi-Fi Station, SoftAP, Bluetooth and Ethernet) over serial, using ESP-IDF with PlatformIO.

## Build and run

ESP32 DevKit V1:

    pio run -e esp32doit-devkit-v1 -t upload -t monitor

ESP32-S3:

    pio run -e esp32-s3 -t upload -t monitor
