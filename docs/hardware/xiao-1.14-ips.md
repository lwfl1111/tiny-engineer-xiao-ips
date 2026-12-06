# XIAO ESP32-S3 Plus 1.14-inch IPS port

This target builds from Tiny Engineer upstream commit `05c6cafc00af269e7e9342784d1a942c32400132`. It uses the XIAO ESP32-S3 Plus 1.14-inch display board and runs without a PCA9685 servo controller or an I2S speaker.

Build and upload with PlatformIO:

```sh
pio run -e xiao-ips
pio run -e xiao-ips -t upload --upload-port /dev/cu.usbmodem141201
pio run -e xiao-ips -t uploadfs --upload-port /dev/cu.usbmodem141201
```

Select the serial port for the connected device. The separate filesystem upload initializes the original LittleFS assets. The board starts the upstream Wi-Fi setup access point when it has no saved connection mode. Follow the setup UI, skipping servo and speaker calibration. USB-only mode uses the upstream serial protocol and CLI described in `docs/serial.md`.

The display adapter retains the upstream 128×32 monochrome drawing buffer and scales it to 240×60 pixels, centered on the 240×135 landscape screen. The adapter uses Seeed_GFX2 1.0.0 and Arduino-ESP32 3.3.11. Screen CS, DC, SCK and MOSI use D2, D3, D8 and D10; reset is GPIO13 (D17) and backlight is GPIO12 (D18). The I2C bus uses GPIO5 and GPIO6. The XIAO target leaves PCA9685 output disabled and does not initialize the external speaker. Servo animations still update their software state.

The original flash was read to `.pio/backups/xiao-original-flash.bin` before flashing. This file contains the complete device flash and may contain private settings. The backup is excluded from Git and should be stored privately. Its SHA-256 is `d781e8819ddc04bb8b9e17b67b1b4addbb8b02a2832a15c9641c9c1943beb4b6`.

The screen's physical orientation, backlight, colors, placement, and animation appearance require a visual check on the device.

## Verification on 2026-12-07

- The XIAO target and the original ESP32-C3 target both compiled successfully. The upstream native suite passed 208 tests. The XIAO build reported 101,752 bytes of RAM and 1,372,839 bytes of application flash.
- The device reported ST7789 initialization and `ROBOT READY`. In a temporary USB test configuration, the 30-minute run completed 461 confirmed animation state changes across `none`, `reading`, `thinking`, `typing`, `ring`, and `error`. It recorded 1,383 requests, zero request errors, zero resets, zero detected raw serial errors, and 180 display refresh reports. The test duration was 1,801.5 seconds.
- The final firmware was flashed after removing the temporary test configuration. A short USB check confirmed four state changes and twelve successful requests. The device was then reset to the upstream unprovisioned Wi-Fi setup state and answered serial sync with `provisioning: true`.
- Wi-Fi association and HTTP animation requests were not verified because local Wi-Fi credentials were unavailable. Screen appearance must be checked visually.
- Build, upload, boot, native test, and final smoke-test logs are under `.pio/verification/`. The detailed 30-minute serial log was accidentally overwritten by the final smoke test; its summary above was captured from the completed test process.
