# XIAO ESP32-S3 Plus 1.14-inch IPS port

This target builds from Tiny Engineer upstream commit `05c6cafc00af269e7e9342784d1a942c32400132`. It uses the XIAO ESP32-S3 Plus 1.14-inch display board and runs without a PCA9685 servo controller or an I2S speaker.

Build and upload with PlatformIO:

```sh
pio run -e xiao-ips
pio run -e xiao-ips -t upload --upload-port /dev/cu.usbmodem141201
pio run -e xiao-ips -t uploadfs --upload-port /dev/cu.usbmodem141201
```

Select the serial port for the connected device. The separate filesystem upload initializes the original LittleFS assets. A fresh XIAO boots in USB-only mode and skips the Wi-Fi setup access point and HTTP server. It uses the upstream serial protocol and CLI described in [USB serial control](../serial.md). Saved connection modes and legacy Wi-Fi credentials still take precedence. Factory reset followed by reboot returns an unconfigured XIAO to USB-only; the stock reset procedure therefore does not reopen the Wi-Fi setup AP on this target.

The display uses a 135×240 portrait layout with a pixel-art robot and labels for the current animation. The upstream 128×32 monochrome buffer is retained for startup and setup messages. The adapter uses Seeed_GFX2 1.0.0 and Arduino-ESP32 3.3.11. Screen CS, DC, SCK and MOSI use D2, D3, D8 and D10; reset is GPIO13 (D17) and backlight is GPIO12 (D18). The I2C bus uses GPIO5 and GPIO6. The XIAO target leaves PCA9685 output disabled and does not initialize the external speaker. Servo animations still update their software state.

The original flash was read to `.pio/backups/xiao-original-flash.bin` before flashing. This file contains the complete device flash and may contain private settings. The backup is excluded from Git and should be stored privately. Its SHA-256 is `d781e8819ddc04bb8b9e17b67b1b4addbb8b02a2832a15c9641c9c1943beb4b6`.

The screen's physical orientation, backlight, colors, placement, and animation appearance require a visual check on the device.

## Current display status on 2026-12-07

- The original monochrome eye display had backlight but no visible expression. A color-test firmware displayed red, green, blue, and white on the physical screen, as confirmed by the user.
- The portrait robot interface initially flashed and disappeared. A framebuffer version with continuous full-screen refresh still showed only a brief robot image. A diagnostic version that draws each state once was flashed; the user confirmed the robot stayed visible.
- The current source draws a complete frame when the state changes and updates small regions for animation. This partial-refresh version compiled successfully but has not yet been flashed or visually checked. The device currently contains the earlier single-draw diagnostic build, so its behavior differs from the current source.
- The interface currently reuses one robot image with state labels and state-specific overlays. USB commands were verified against earlier builds; animation, state transitions, colors, orientation, and stability still need to be checked on the physical screen using the current source.

## Earlier verification on 2026-12-07

- The XIAO target and the original ESP32-C3 target both compiled successfully. The upstream native suite passed 208 tests. The XIAO build reported 101,752 bytes of RAM and 1,372,839 bytes of application flash.
- The device reported ST7789 initialization and `ROBOT READY`. In a temporary USB test configuration, the 30-minute run completed 461 confirmed animation state changes across `none`, `reading`, `thinking`, `typing`, `ring`, and `error`. It recorded 1,383 requests, zero request errors, zero resets, zero detected raw serial errors, and 180 display refresh reports. The test duration was 1,801.5 seconds.
- At that earlier stage, firmware was flashed after removing the temporary test configuration. A short USB check confirmed four state changes and twelve successful requests. The device was then reset to the upstream unprovisioned Wi-Fi setup state and answered serial sync with `provisioning: true`.
- Wi-Fi association and HTTP animation requests were not verified because local Wi-Fi credentials were unavailable. Screen appearance must be checked visually.
- Build, upload, boot, native test, and final smoke-test logs are under `.pio/verification/`. The detailed 30-minute serial log was accidentally overwritten by the final smoke test; its summary above was captured from the completed test process.
