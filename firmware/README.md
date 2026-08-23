# RF Sweeper — Firmware

Target: **Waveshare ESP32-C6-LCD-1.47** (received ESP32-C6FH8, **8 MB flash**, ST7789 172×320)

---

## Toolchain

| Component | Version | Why |
|---|---|---|
| `arduino-cli` | ≥ 1.0 | Scriptable, exact reproducible commands |
| `esp32` core | **≥ 3.0.0** | **ESP32-C6 support does not exist before 3.0.0** |

Verified project versions on 2026-08-23:

| Dependency | Version |
|---|---|
| `arduino-cli` | 1.5.1 |
| Espressif `esp32:esp32` core | 3.3.11 |
| Adafruit GFX Library | 1.12.6 |
| Adafruit ST7735 and ST7789 Library | 1.11.0 |

Install the display dependencies:

```bash
arduino-cli lib install "Adafruit GFX Library@1.12.6"
arduino-cli lib install "Adafruit ST7735 and ST7789 Library@1.11.0"
```

### Why not PlatformIO

PlatformIO's official `espressif32` platform is pinned to arduino-esp32 **2.0.17**, which has no
ESP32-C6 support. Building for the C6 there requires the third-party `pioarduino` fork. We use
`arduino-cli` with Espressif's own core instead — officially supported, and fully scriptable.

---

## One-time setup (macOS)

```bash
brew install arduino-cli
```

```bash
arduino-cli config init
```

```bash
arduino-cli config add board_manager.additional_urls https://espressif.github.io/arduino-esp32/package_esp32_index.json
```

```bash
arduino-cli core update-index
```

```bash
arduino-cli core install esp32:esp32
```

### Verify the core is 3.x — this is the step that matters

```bash
arduino-cli core list
```

**Expected:** an `esp32:esp32` row with version **3.0.0 or higher**. If it shows 2.x, the C6 will
not build. Re-run `core update-index` and `core install esp32:esp32` .

### Confirm the board is known

```bash
arduino-cli board listall esp32c6
```

**Expected:** a line containing `esp32:esp32:esp32c6`.

---

## Board options

Print every available menu option for this board:

```bash
arduino-cli board details --fqbn esp32:esp32:esp32c6
```

The C6 has **native USB Serial/JTAG** — there is no USB-to-UART chip. `Serial` output therefore
only appears if **USB CDC On Boot is enabled**. Find the exact option id in the output above
(it is under a `CDCOnBoot` menu) and append it to the FQBN.

The commands below use:

```
esp32:esp32:esp32c6:CDCOnBoot=cdc
```

If `board details` shows a different id, substitute it. **Do not guess** — if `Serial` prints
nothing, this is the first thing to check.

---

## Build / flash / monitor

Find the port with the board plugged in:

```bash
arduino-cli board list
```

On macOS the C6 usually appears as `/dev/cu.usbmodem*`.

Compile:

```bash
arduino-cli compile --fqbn esp32:esp32:esp32c6:CDCOnBoot=cdc 01_board_id
```

Upload (substitute your port):

```bash
arduino-cli upload -p /dev/cu.usbmodem101 --fqbn esp32:esp32:esp32c6:CDCOnBoot=cdc 01_board_id
```

Monitor:

```bash
arduino-cli monitor -p /dev/cu.usbmodem101 -c baudrate=115200
```

Quit the monitor with `Ctrl-C`. **The monitor holds the port** — close it before uploading again.

### If upload fails

Hold the **BOOT** button, tap **RESET**, release BOOT, then upload. This forces the download mode.

---

## Test sequence

Each sketch tests exactly one thing. Do not skip ahead — a later failure is far harder to
diagnose if an earlier stage was never confirmed.

| # | Sketch | Verifies | Hardware connected |
|---|---|---|---|
| 01 | `01_board_id` | Toolchain, USB link, chip identity | **Board only** |
| 02 | `02_pin_mapper` | Which physical pad is which GPIO | Board + multimeter |
| 03 | `03_display_test/03_display_test.ino` | LCD pattern and backlight at 50% | Board only |

---

## Cable warning

Many USB-C cables are **charge-only** and carry no data lines. If `arduino-cli board list` shows
no port at all, try a different cable before assuming the board is faulty.
