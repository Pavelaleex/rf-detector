# RF Detector

Receive-only handheld device for finding **evidence of nearby electronics**. It combines passive radio discovery, RF-strength measurements, close-range probing, IR/camera-lens checks, a local display, audio feedback, and a future phone companion app.

The device reports evidence and signal strength—not certainty that an electronic object exists. Transmitting attacks, jamming, deauthentication, packet injection, exploitation, and unauthorized network access are outside the project scope.

## Current checkpoint

Phase 4: minimal firmware and board verification.

- Waveshare ESP32-C6-LCD-1.47 identified and programmed successfully.
- Onboard ST7789 display test passed.
- Battery polarity passed at +3.99 V.
- Original TP4056 charger rejected because its fixed 1 A charge current is not approved for the battery.
- Proposed replacement: Olimex USB-uLiPo, 470 mA default, pending purchase and polarity inspection.
- AD8317 module is still in transit.

See [PROJECT.md](PROJECT.md) for the BOM, electrical decisions, pin budget, tests, and next action. See [firmware/README.md](firmware/README.md) for exact build and flash instructions.

## Repository layout

```text
firmware/
  01_board_id/       Board and USB verification
  02_pin_mapper/      Superseded by verified silkscreen mapping; retained as history
  03_display_test/    ST7789 display verification
PROJECT.md            Master engineering record
```
