# RF Sweeper — Project Record

**Device:** Handheld receive-only RF/electronics evidence scanner
**Rule:** Receive-only. No jamming, deauth, injection, or network access. Reports *evidence*, never certainty.

---

## Current state

- **Phase:** 4 — Minimal firmware and board verification
- **Checkpoint:** 4.3 — **PARTIAL 2026-08-23.** Battery polarity passed at +3.99 V. The received TP4056 board was measured at 1.20 kΩ / approximately 1 A and rejected without modification. Proposed replacement is the compact Olimex USB-uLiPo at its default 470 mA setting; purchase and connector-polarity inspection are pending. Battery remains disconnected from every charger.
- **BOM revision:** rev F (final, ordered)
- **Toolchain:** `arduino-cli` 1.5.1 + official Espressif `esp32:esp32` core **3.3.11**, installed and compile-tested 2026-08-22. See `firmware/README.md`.
  PlatformIO's official platform is pinned to core 2.0.17 and **cannot build for the C6** — avoided.

### Physical header map — VERIFIED FROM BOARD SILKSCREEN

Board viewed component-side, USB-C at right:

| Upper row, left → right | GPIO5 | GPIO4 | GPIO3 | GPIO2 | GPIO1 | GPIO0 | 3V3 | GND | 5V |
|---|---|---|---|---|---|---|---|---|---|
| Lower row, left → right | GPIO9 | GPIO18 | GPIO19 | GPIO20 | GPIO23 | GPIO12 | GPIO13 | RX0 | TX0 |

`02_pin_mapper` is no longer needed and must not be run: the silkscreen provides the mapping directly.
- **Sourcing date:** 2026-08-20. **All delivery quotes assume MOSCOW** — user has not confirmed city.
- **Constraint applied:** everything purchasable for next-day delivery (Ozon filter `delivery=2`)

---

## V1 sensing modes

| Mode | In V1? | Rationale |
|---|---|---|
| Wi-Fi / BLE / 802.15.4 discovery | **Yes** | Native to ESP32-C6, zero added BOM |
| Broadband RF field strength | **Yes, delayed** | AD8317 — not available next-day, arrives later |
| Close-range RF probing | **Yes, delayed** | Shares the AD8317 front end |
| **Sub-GHz 300–928 MHz discovery** | **Yes (rev D)** | CC1101 RSSI channel scan. Catches 433/868 MHz bugs that 2.4 GHz discovery cannot see at all |
| **Camera lens retroreflection** | **Yes (rev D)** | Red LED ring + aperture. **The only V1 mode that finds a powered-off / non-transmitting camera** |
| **IR illuminator detection** | **Yes (rev D)** | BPW34 photodiode. Catches active night-vision IR floods, invisible to the eye |
| Thermal hotspot | **No — rejected on physics** | See analysis below |
| Active ultrasonic | No | No verified ≥40 kHz mic part; low value |
| Magnetometer | No | Low value for this application |

### Why thermal was rejected (AMG8833)

Verified specs: 8×8 array, **60° FOV**, **±2.5 °C accuracy**.

- 60° / 8 = 7.5° per pixel → pixel footprint ≈ 0.131 × distance
- At 2 m → ~26 cm per pixel; at 1 m → ~13 cm; at 0.5 m → ~6.5 cm
- A ~1.5 cm hidden camera fills ~5 % of one pixel at 0.5 m, ~0.3 % at 2 m
- A device 20 °C above ambient therefore shows ≈ 1 °C apparent rise at 0.5 m, ≈ 0.07 °C at 2 m — the latter far below ±2.5 °C accuracy

**Conclusion: unusable as a room scanner for small objects.** The "detects humans at 7 m" figure applies to a large, very warm target and does not transfer. MLX90640 (32×24) is ~4× better angularly but is still a contact-range confirmation tool, not a sweeper. Revisit only as an optional close-range upgrade.

---

## BOM rev D — next-day order

| # | Part | Ozon ID | ₽ | Purpose |
|---|---|---|---|---|
| 1 | Waveshare **ESP32-C6-LCD-1.47**, headers pre-soldered | 4382717018 | 2 073 | MCU + display in one board |
| 2 | LiPo **523450**, 1000 mAh, 3.7 V, 52×34×5 mm, JST PH2.0 | 1815735831 | 509 | Battery |
| 3 | ~~TP4056 USB Type-C charger~~ **REJECTED after test** | 621665762 | 74 | Received board is configured for approximately 1 A; do not use with this battery |
| 4 | Tactile buttons 6×6×5 mm, 10 pcs | 1298579180 | 112 | UI input |
| 5 | GSMIN **SS-12F15** slide switch 1P2T 0.5 A, 10 pcs | 1218954267 | 215 | Hard power cutoff |
| 6 | **CC1101** 433 MHz transceiver module w/ SMA antenna, SPI | 2003560753 | 511 | Sub-GHz RSSI scanning — **RX ONLY in firmware** |
| 7 | **BPW34** photodiode | 3533817735 | 166 | IR illuminator detection |
| 8 | LED set 5 mm, 300 pcs assorted (need ~6 red) | 1279352397 | 326 | Lens-retroreflection ring |
| 9 | **KY-006 (HW-508)** PASSIVE piezo buzzer module, 3.3–5 V | 1633038085 | 122 | Audio proximity feedback |
| 10 | Resistor kit 600 pcs, 0.25 W, 1 % | 982218146 | 229 | LED ring, photodiode bias, pull-ups |
| 11 | [Breadboard MB-102 830 pts + power module + 65 wires](https://www.ozon.ru/product/testovyy-komplekt-pitanie-maketnaya-plata-830-tochek-mb-102-nabor-provodov-65sht-arduino-1847738672/) | 1847738672 | 603 | Bench prototyping (Phases 3–6) |
| 12 | Dupont jumpers 120 pcs (M-M, M-F, F-F) | 4549312658 | 154 | Module interconnect |
| 13 | JST PH 2.0 2-pin cable + board socket, 5 pcs | 2146880151 | 168 | **Removable** battery connection to TP4056 |
| 14 | Heat-shrink assortment, 164 pcs | 1416286653 | 122 | Insulate battery joints — safety |
| | **Next-day subtotal** | | **5 384** | |

### Tools

**User HAS:** soldering iron, solder, **multimeter**, 3D printer.

**Confirm/obtain locally (cheap):** USB-C **DATA** cable (many are charge-only and will not program the board), wire strippers / flush cutters, lighter or heat gun for heat-shrink, calipers (Phase 10).

**Multimeter caveat:** confirm it has a **mA DC current range**. The power budget below is estimated and must be replaced with measured values in Phase 4.

### Deferred — order with the AD8317 or at Phase 10, not now

Perfboard (permanent in-case wiring) · SMA pigtail cable (near-field probe) · enamelled copper wire (probe loop, biquad) · M2/M2.5 screws and heat-set inserts (printed case) · optional op-amp for BPW34.

> **Buzzer must be PASSIVE (KY-006).** The KY-012 is the *active* variant — same price, near-identical board, contains its own oscillator and can only emit one fixed tone. Pitch modulation is impossible with it.

### Ordered separately — cannot arrive next-day

| Part | Ozon ID | ₽ | Arrives | Why acceptable |
|---|---|---|---|---|
| AD8317 log detector module 1M–10000 MHz | 1835917255 | 629 | ~Aug 28 | Not needed until Phase 5 |

**Total ≈ 3 612 ₽ (~$38).**

### Charger replacement — proposed, not yet confirmed

| Part | Supplier | Essential specification | Status |
|---|---|---|---|
| Olimex **USB-uLiPo** | ChipDip product 9000281827 | One-cell 3.7 V Li-Po charger; 470 mA default; JST-PH 2.0; 30×13 mm; external battery pads | **Pending purchase and physical polarity verification** |

The scanner must be switched off while charging because this module is not treated as a verified power-path/load-sharing controller. Do not connect the battery until JST polarity has been checked with a multimeter; physical connector compatibility does not guarantee matching polarity.

### Rejected / superseded

- **Seeed XIAO ESP32-C6** — not available next-day (Aug 25 earliest); ChipDip quotes 6–7 weeks.
- **Separate 1.9″ 170×320 ST7789 module** (1 019 ₽) — replaced by the integrated LCD board. Still a valid fallback.
- **2.4 GHz IPEX-1 pigtail antenna** (user's earlier Ozon find) — **likely unusable**; the Waveshare board has no confirmed u.FL socket.
- **BONREX 682940** — hard MOQ of 30 units. Rejected.
- **GoPower LP103450** — 10 mm thick vs 5 mm for the 523450.
- **AD8318** — 4.5–5.5 V, 68 mA; needs a boost converter. Replaced by AD8317 (3.0–5.5 V, 22 mA).
- **AD8318ACPZ bare IC** — LFCSP-16, unsolderable by hand, needs 50 Ω RF PCB. **Revisit in Phase 9.**
- **Waveshare 1.3″ LCD HAT** — 40-pin Pi header; wrong form factor, and needs 14 GPIO vs 11 available.
- **Ozon 18650 cells claiming 6800–18800 mAh** — physically impossible, counterfeit, fire risk. Avoid.

---

## Known pin allocations — ESP32-C6-LCD-1.47

Source: Waveshare documentation. **Verify against the physical board before wiring.**

| Function | GPIO |
|---|---|
| LCD MOSI | 6 |
| LCD SCLK | 7 |
| LCD CS | 14 |
| LCD DC | 15 |
| LCD Reset | 21 |
| LCD Backlight | 22 |
| RGB LED | 8 |
| SD MISO / MOSI / SCLK / CS | 5 / 6 / 7 / 4 |

**Broken out:** 2× 9-pin headers carrying **13 GPIO, 6 of them ADC-capable**, plus UART, I2C, PWM, 5 V, 3.3 V, GND.

### GPIO budget (rev D)

| Consumer | Pins | Type |
|---|---|---|
| AD8317 VOUT | 1 | ADC |
| BPW34 photodiode | 1 | ADC |
| Buttons ×2 | 2 | GPIO |
| CC1101 (SCK, MOSI, MISO, CS, GDO0) | 5 | GPIO/SPI |
| KY-006 passive buzzer | 1 | GPIO (PWM/LEDC) |
| **Total** | **10 of 13** | 2 of 6 ADC |

**Lens-detection LED ring costs zero GPIO** — wired as a standalone analog circuit (battery → momentary button → resistor → LEDs). ~6 LEDs at 20 mA = ~120 mA peak, which exceeds safe GPIO drive and needs no firmware anyway. This also justifies the 0.5 A slide switch.
Exact pin-to-pad mapping still to be read off the silkscreen on arrival.

### Board physical
- **36.37 × 20.32 mm** (excluding USB-C port)
- **Received MCU/flash:** ESP32-C6 revision 2, 160 MHz, **8 MB embedded flash** — verified by bootloader and running firmware on 2026-08-22.
- **Onboard ceramic antenna — no u.FL/IPEX connector.**
- No VBAT/battery input pin → external TP4056 required (confirmed).

---

## Decisions made

1. Receive-only. No transmit capability of any kind.
2. V1 = radio discovery + broadband RF + near-field probe. Thermal/lens/ultrasonic deferred.
3. Elongated colour display, not the original 0.91″ OLED.
4. AD8317 replaces AD8318 — 3.3 V, 22 mA, no boost converter needed.
5. **Integrated MCU+display board replaces XIAO + separate panel** — driven by the next-day constraint, but it is also smaller and removes the SPI harness.
6. Charging is external because this board has no onboard charger. The received TP4056 board is rejected at its approximately 1 A configuration and will not be modified. Olimex USB-uLiPo at its default 470 mA is the proposed replacement, pending purchase and polarity inspection.
7. RF detector is off the critical path; its later arrival does not block Phases 2–4.
8. **CC1101 is a transceiver but is used RECEIVE-ONLY.** Firmware must never call any transmit/strobe-TX path. Enforce with a wrapper that exposes only RX/RSSI calls, and assert TX registers stay unset. This is a hard project rule, not a preference.
9. Thermal rejected on verified physics (see mode table), not on cost.
10. Lens-detection ring is deliberately *not* automated — the operator looks through the aperture. Photodiode automation would false-positive on every glossy surface.
11. **No camera in the device. AR overlay uses the PHONE's camera.** Rejected on three independent verified grounds:
    - **ESP32-C6 has no DVP/LCD_CAM parallel camera peripheral.** Only ESP32 / S2 / S3 / P4 do; C3/C6/H2 lack a parallel camera port entirely. A camera cannot be attached to this board in any practical way.
    - **BLE cannot carry video.** Real-world BLE 5 throughput is ~800–1000 kbps on 2M PHY (~1.4 Mbps theoretical ceiling). Video needs several Mbps. Not viable.
    - **Self-interference — the decisive one.** Video would require Wi-Fi, turning the scanner into a strong 2.4 GHz transmitter centimetres from its own RF detector and its own Wi-Fi scanner. The device would detect itself and swamp every sensor. This is architectural, not fixable by tuning.

    **Chosen instead:** device streams only sensor readings over BLE (a few hundred bytes/sec — trivial for BLE); the phone app overlays them on its own live camera feed. Zero added hardware, zero added power, better camera, no self-interference.

---

## Open problems — verify, do not assume

1. ~~Which GPIOs are broken out~~ **RESOLVED**: 13 GPIO on 2× 9-pin headers, 6 ADC-capable. Need 3. Only the pad-to-GPIO silkscreen mapping remains to confirm on arrival.
2. **Charger — OPEN:** received protected TP4056 board measured approximately 1 A and is rejected without modification. Olimex USB-uLiPo is proposed; its physical revision, connector polarity, and wiring must be inspected before first use. The battery listing claims built-in PCM, but no trustworthy cell datasheet has been obtained.
3. **Two USB-C ports** — board USB-C (programming) and TP4056 USB-C (charging). Phase 2 must decide whether to wire them together or keep both accessible through the enclosure.
4. **AD8317 module supply rail** — IC takes 3.0–5.5 V, but the breakout may have a regulator expecting 5 V. Check board photos.
5. ~~Antenna u.FL?~~ **RESOLVED**: onboard ceramic antenna only, no u.FL. The user's pigtail antenna is unusable — do not order it. **Consequence: the metal-enclosure revision (Phase 13) needs either an RF-transparent window over the ceramic antenna or a board change.**
6. ~~Delivery city~~ **RESOLVED: Moscow.** All quoted dates were Moscow-default and stand.
7. Earlier error, corrected: I stated Seeed SKU 113991114 for the C6; that is the **S3**. C6 is 113991254. Moot under rev C.
8. **Receiving inspection:** Waveshare ESP32-C6-LCD-1.47, CC1101 433 MHz module, KY-006/HW-508 passive buzzer, 523450 1000 mAh LiPo, BPW34, buttons, switches, breadboard, wires, resistors, LEDs, heat-shrink, and JST leads visually confirmed. Battery appears flat and undamaged; connector polarity still requires meter verification before mating.
9. **TP4056 rejected. AD8317 is still in transit.** Do not connect either module. Inspect the AD8317 board markings before wiring.
10. **Board-only USB test passed 2026-08-22:** factory firmware boots and displays onboard parameters. No battery or external modules connected.
11. **Battery voltage/polarity passed 2026-08-22:** sealed 523450 LiPo measured **+3.99 V** with the red probe on the red-wire JST contact and black probe on black. No swelling/damage reported. Battery has not yet been connected to the charger or device.
12. **TP4056 charge-current resistor measured 2026-08-22:** unpowered `R3` measured **1.20 kΩ**, corresponding to approximately **1 A nominal charge current**. This is not approved for the 1000 mAh cell without its datasheet. Battery must remain disconnected until R3 is changed to a safer value and rechecked.

---

## Pre-order design review (2026-08-20)

### Power chain — VERIFIED, no boost converter needed

`Battery 3.0–4.2 V → approved external charger/battery pads → slide switch → board 5 V pin → ME6217C33 LDO → 3.3 V rail`

ME6217C33M5G verified: **input 2–6.5 V, dropout 180 mV @ 300 mA, 800 mA max**. Battery feeds the 5 V pin directly and the LDO holds 3.3 V down to ~3.4 V of battery — roughly 85–90 % of usable capacity. Linear supply, so **no switching noise near the AD8317**. A boost converter would have been both unnecessary and harmful here.

### THREE RULES THAT PREVENT DESTROYED PARTS

1. **CC1101 is 3.3 V ONLY.** CC1101 absolute max is ~3.6 V. Never connect it to the 5 V pin or to raw battery (4.2 V). It must take the board's regulated **3.3 V pin**.
2. **Power the AD8317 module from 3.3 V, not 5 V.** Its VOUT can swing toward its own supply rail. At 5 V supply it could exceed the ESP32-C6 ADC's ~3.3 V limit and damage the input. Running it at 3.3 V caps the output safely. (Module tolerates 3.0–5.5 V.)
3. **Never connect the board's USB-C while the battery switch is ON.** USB 5 V would back-drive through the switch into the TP4056's protected output, which is not designed to be back-fed. **Switch the battery off before plugging in USB.** Charging is done through the TP4056's own USB-C, not the board's. Phase 9 PCB must add proper power ORing / load-share.

### Missing from design — now added

- **Battery voltage sensing was absent.** Add a 2:1 divider (2 × 100 kΩ) from battery to an ADC pin for low-battery warning and gauge. Resistors covered by the kit.

### Revised GPIO budget

| Consumer | Pins |
|---|---|
| AD8317 VOUT (ADC) | 1 |
| BPW34 (ADC) | 1 |
| **Battery sense (ADC)** | **1** |
| Buttons ×2 | 2 |
| CC1101 SPI (SCK/MOSI/MISO/CS) + GDO0 | 4–5 |
| Buzzer PWM | 1 |
| **Total** | **10–11 of 13** (3 of 6 ADC) |

### Estimated current — TO BE MEASURED, NOT ASSUMED

ESP32-C6 scanning ~80–120 mA · LCD+backlight ~20–40 mA · CC1101 RX ~16 mA · AD8317 22 mA · buzzer intermittent · LED ring ~120 mA **only while its button is held**.
Rough continuous total 150–200 mA → **~5–6 h on the 1000 mAh cell**. LDO's 800 mA ceiling is ample. All figures must be replaced with meter readings in Phase 2/4.

### Known risk

**BPW34 sensitivity.** A bare photodiode into a load resistor may be too insensitive for useful range. Test with a plain resistor first; if weak, add a transimpedance op-amp (MCP6002 / LM358). Not ordered yet — decide after measurement.

## Audio feedback (KY-006 passive buzzer)

**Rationale:** during near-field probing the operator's eyes are on the surface being swept, not on the screen. Audio frees vision — the same reason metal detectors and Geiger counters use sound. This directly improves the device's most important mode.

### Modes

| Mode | Behaviour | Use |
|---|---|---|
| **Geiger (primary)** | Click *rate* rises with signal above baseline. Slow tick = background, rapid chatter = hot. | Probing surfaces |
| **Pitch** | Continuous tone, frequency rises with signal. | Fine peaking on a maximum |
| **Alert chirp** | Distinct sound when a new radio appears in a scan. | Passive monitoring |
| **Mute** | Silent. **Must be reachable in one action.** | Discreet sweeps |

Driven via PWM/LEDC on one GPIO. Piezo is capacitive and draws only a few mA — direct GPIO drive is fine, no transistor needed. Volume at 3.3 V will be modest.

### Tests this creates

- **Phase 5 — RF contamination:** log AD8317 baseline with buzzer silent vs. sounding, device stationary. Audio-frequency PWM is far from RF, but supply-rail current spikes could couple. **Pass = no significant shift in reading.**
- **Phase 10 — acoustics:** the enclosure needs a sound port over the buzzer; a piezo needs a small cavity to be audible. Do not seal it behind solid wall.

*Possible later addition, not ordered:* a vibration motor for fully silent operation. Mute plus the phone's own haptics covers this for now.

## Direction finding — capability and limits

**V1 as ordered gives PROXIMITY, not bearing.** Every antenna in the BOM is omnidirectional:
- ESP32-C6 onboard ceramic antenna — no useful pattern
- CC1101 SMA whip — donut pattern, uniform in azimuth
- AD8317 near-field probe — responds to *closeness*, not angle

**Do not claim bearing in UI or firmware.** Report signal strength and let the operator localise by movement.

### Why proximity is the right primary technique, not a compromise

Indoors, RF multipath is severe — signals reflect off walls, metal, and appliances. **Any** direction-finding method, including expensive commercial gear, can point confidently at a reflection instead of the source. Near-field probing works at centimetre range where the direct path dominates and reflections are negligible, so it is *more* reliable indoors than bearing-based DF, not less.

### Techniques available, ranked

1. **Near-field probe gradient (primary).** Sweep surfaces; reading climbs toward the source. Precise, multipath-immune. Requires physical access to surfaces.
2. **RSSI proximity on discovered radios.** Walk toward a device, RSSI rises. Noisy and multipath-prone — treat as coarse.
3. **Body shadowing (zero hardware).** Hold device at arm's length, rotate slowly; readings dip when the body blocks the path. Crude, roughly ±45°.
4. **Sweep heatmap in app.** Aggregates 2 and 3 over a rotation. Weak but real.

### Upgrade path — already built in, no board change

Both the AD8317 and CC1101 modules carry **SMA connectors**, so antennas swap freely:
- **2.4 GHz biquad** — DIY from copper wire + reflector, ~10 dBi, ~70° beamwidth. Gives genuine room-scale bearing. Not sourceable next-day; hand-build alongside the near-field probe.
- **433 MHz loop** — sharp broadside null; rotate to find bearing. 180° ambiguous, resolved by moving. Classic RDF, easy to build.

**Out of scope:** pseudo-doppler / phased-array DF. Requires multiple synchronised receivers.

## Phone app — AR overlay scope (Phase 8)

Device sends sensor frames over BLE; phone renders them over its own camera.

**Honest capability limits — the sensors are essentially omnidirectional.** The app must NOT draw a box claiming "device is here." What it can legitimately do:

1. **Live gauges over the camera view** — RF strength, Wi-Fi/BLE/802.15.4 device count, sub-GHz activity, IR level.
2. **Sweep heatmap** — as the operator pans the room, tag each RF reading with phone orientation (ARKit/ARCore or IMU) to build an angular strength map. Renders as a "warmer/colder" directional overlay. This is the honest version of "point it at the bug."
3. **Manual peak markers** — operator confirms a hotspot; app pins a marker with photo, reading, and timestamp.
4. **Survey log** — exportable inspection record of the room with readings and photos.

Precise spatial localisation comes from the **near-field probe** (move it and watch the reading climb), not from the AR view.

## Phase 2 — block diagram, power budget, provisional pin plan

### Block diagram

```
  USB-C (charge only) ──► TP4056 + protection
                            B+/B- ──── LiPo 523450, 1000 mAh
                            OUT+/OUT-
                                 │
                          [SPDT slide switch]        3.0–4.2 V
                                 ▼
  USB-C (program only) ──► ESP32-C6-LCD-1.47
                            5V pin ─► ME6217C33 LDO ─► 3.3 V rail
                            LCD 172×320 ST7789 (internal, GPIO 6/7/14/15/21/22)
                            onboard ceramic antenna ─► Wi-Fi / BLE / 802.15.4
                                 │
        ┌──────────┬─────────────┼──────────────┬────────────┐
     3.3V+SPI     ADC           ADC            ADC          PWM
        ▼          ▼             ▼              ▼            ▼
     CC1101     AD8317        BPW34        Vbat divider    KY-006
     + SMA      + near-field  photodiode   2×100 kΩ        buzzer
     (RX only)  loop probe

  Battery ──[momentary button]──[6× ~100 Ω]──[6× red LED]   ← standalone, no GPIO
```

### Power budget — ESTIMATED, replace with measurements in Phase 4

| Consumer | Rail | Est. mA | Confidence |
|---|---|---|---|
| ESP32-C6 core + Wi-Fi RX scan | 3.3 V | 80–120 | must measure |
| LCD + backlight | 3.3 V | 20–40 | must measure |
| AD8317 | 3.3 V | 22 | datasheet |
| CC1101 RX | 3.3 V | ~16 | datasheet |
| Buzzer (intermittent) | 3.3 V | ~5 avg | estimate |
| BPW34 + divider | 3.3 V | <1 | estimate |
| **Continuous total** | | **~145–205** | |
| LED ring (momentary only) | battery | ~120 | while button held |

Usable capacity ≈ 850 mAh (85 % of 1000 mAh, to LDO dropout at ~3.4 V).
**Estimated runtime ≈ 4–6 h continuous.** LDO ceiling 800 mA — ample headroom.

### Provisional pin plan — GPIO NUMBERS NOT YET CONFIRMED

Occupied internally: **4, 5, 6, 7, 8, 14, 15, 21, 22**. USB: 12, 13.
ESP32-C6 ADC1 lives on GPIO 0–6; since 4/5/6 are taken, **free ADC candidates are GPIO 0, 1, 2, 3** — exactly four available for the three we need.

| Function | Type | Candidate | Status |
|---|---|---|---|
| AD8317 VOUT | ADC | GPIO 0–3 | assign on arrival |
| BPW34 | ADC | GPIO 0–3 | assign on arrival |
| Battery sense | ADC | GPIO 0–3 | assign on arrival |
| CC1101 SCK / MOSI / MISO / CS | digital | TBD | assign on arrival |
| CC1101 GDO0 | digital | TBD | **first to drop if pins are tight** — poll instead of interrupt |
| Button ×2 | digital, internal pull-up | TBD | assign on arrival |
| Buzzer | PWM/LEDC | TBD | assign on arrival |

Needs **3 ADC + 7–8 digital = 10–11 of the 13 broken-out pins.** Fits, but not loosely.

### First power-on checklist (Phase 4, before wiring anything else)

1. Board alone on USB. Confirm it enumerates and the LCD lights.
2. Read the silkscreen; **write down the actual pad-to-GPIO map.** This closes the last open item.
3. Battery switch OFF. Charge the cell on the TP4056 alone; confirm it terminates near 4.2 V.
4. USB unplugged, battery ON: measure the **3.3 V pin** — expect ~3.3 V.
5. Measure total current in series at the switch. Compare against the table above.
6. Only then attach modules, one at a time.

## Not yet defined

- Pin assignment table (Phase 2 — blocked on open problem 1)
- Power budget (Phase 2 — requires measured currents, not assumed)
- Mechanical stack (Phase 10)
- BLE protocol (Phase 7)

---

## Next action

User confirms BOM rev C and delivery city → order → Phase 2 (block diagram, pin budget, power budget).
