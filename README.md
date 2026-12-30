# ESP32-S3 Wordclock

Standalone ESP-IDF firmware. At boot I2S0 generates a free-running stereo WS
signal on GPIO 4 at nominal 48 kHz, 50% duty cycle. DMA streams silent frames
internally. Only WS is routed. No audio source, Wi-Fi or software PLL is needed.

## Build and flash

In an ESP-IDF 5.5.2 shell from this directory run

    idf.py set-target esp32s3
    idf.py build
    idf.py -p COM5 flash monitor

Replace COM5 with your port. For native IDF edit the defaults in src/main.c.
Alternatively edit WC_RATE and WC_GPIO in platformio.ini and run
**python -m platformio run -t upload** for an ESP32-S3-DevKitC-1.
Supported rate settings in Hz are 44100, 48000, 88200, 96000, 176400 and 192000.
Rebuild after changing the rate or pin.

## Output

Use a free GPIO and board ground. This is 3.3 V logic. For a terminated
75 ohm BNC input use a suitable line driver matched to the receiver.
Do not drive a terminated coax input directly from the GPIO.
Check the unloaded output with a high impedance probe. At 48 kHz expect
about 20.83 microseconds per period. Check for continuous output and lock
at the destination. Divider rounding and crystal tolerance affect the actual
rate. Frequency accuracy and jitter have not been characterized.
