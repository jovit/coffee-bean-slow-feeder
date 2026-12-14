# Coffee Bean Slow Feeder

A 3D-printed, battery-powered **slow feeder for the DF64 Gen 2 grinder**. It sits on the grinder in place of the stock hopper. A small stepper motor slowly turns a notched disk under the hopper floor, which drops beans into the burrs a bean or two at a time instead of all at once.

<p align="center">
  <img src="docs/img/hero.png" alt="Coffee Bean Slow Feeder" height="420" />
  &nbsp;&nbsp;
  <img src="docs/img/exploded_a.png" alt="Body and electronics base pulled apart" height="420" />
</p>

## 📖 Build guide

**[Open the step-by-step build guide](https://jovit.github.io/coffee-bean-slow-feeder/)** (web page), or download the **[PDF version](Coffee_Bean_Slow_Feeder_Build_Guide.pdf)** (40 pages, landscape letter).

The guide assumes no prior electronics experience. It covers tools, multimeter and soldering basics, printing, uploading the code, all 19 wires (with a picture for each step), testing on the table, final assembly and troubleshooting.

---

## Key features

- **Drop-in for the DF64 Gen 2:** the electronics base copies the underside of the stock hopper, so it sits on the grinder the same way.
- **Slow, even feeding:** a 28BYJ-48 stepper turns a 5-notch disk at 12 rpm (about one notch per second). The beans fall through a drop hole and a tube in the base straight into the grinder.
- **Battery powered with USB-C charging:** 2000 mAh LiPo, TP4056 charger, MT3608 boost to 5 V. About 4 hours of running per charge (roughly 100 doses of 2–3 minutes). The waterproof USB-C port is on the back, away from the coffee.
- **One-button use:** a 12 mm latching button with an LED ring is the power switch. The motor soft-starts, and stops by itself after 10 minutes if you forget it.
- **No glue, four printed parts:** the bottom cover clicks into the body with two snap arms, and the electronics base twist-locks onto the body (a 20° bayonet with one wide tab, so it only fits one way). The boards slide into printed holders, and a strip of double-sided tape holds the battery down.
- **Easy to print:** about 4 h 15 min and 155 g of PLA on a Bambu Lab P1S. Only the body and the base need supports (tree, build plate only).

---

## Repository contents

| Path | Description |
|---|---|
| [`Coffee_Bean_Slow_Feeder_Build_Guide.pdf`](Coffee_Bean_Slow_Feeder_Build_Guide.pdf) | The illustrated build guide as a PDF. |
| [`docs/`](docs/) | The same guide as a web page (`index.html`, served with GitHub Pages), its images, and `make_pdf.sh`, which rebuilds the PDF with Google Chrome. |
| [`BOM_AliExpress.md`](BOM_AliExpress.md) | Parts list with AliExpress links, which option to pick, and the few extra items and tools you need. |
| [`print/`](print/) | `Coffee_Bean_Slow_Feeder_P1S.3mf`: ready-to-print Bambu Studio project for a P1S (0.4 mm nozzle, 0.20 mm layers, PLA, supports already set). |
| [`stl/`](stl/) | The four printed parts as STL, already oriented flat side down: `01_Main_Body`, `02_Bottom_Cover`, `03_Electronics_Base`, `04_Disk`. |
| [`cad/`](cad/) | `Coffee_Bean_Slow_Feeder_printed_parts.step`: the four printed parts in their assembled positions, for editing in any CAD program. |
| [`firmware/coffee_feeder/`](firmware/coffee_feeder/) | Arduino sketch for the Nano. No extra libraries needed. |

The Fusion source file isn't included because it contains third-party models of the electronics boards that can't be redistributed. The STEP file has all the printed geometry.

---

## How it fits together

<p align="center">
  <img src="docs/img/base_layout.png" alt="Electronics layout in the base" width="49%" />
  <img src="docs/img/schematic.png" alt="Circuit diagram" width="49%" />
</p>

- **Main body:** the hopper, with the motor screwed under its sloped floor and the disk on the motor shaft.
- **Bottom cover:** clicks into the body under the motor. The beans fall through its round hole, and the motor cable comes out of its rectangular hole.
- **Electronics base:** holds the battery, charger, boost board, Nano, motor driver, button and USB-C jack in printed slots, and twist-locks onto the body.

---

## Quick start

1. **Order the parts:** see [`BOM_AliExpress.md`](BOM_AliExpress.md). Don't forget the two **M3 × 8 mm** socket-head screws and nuts for the motor, and a few centimetres of double-sided tape for the battery.
2. **Print:** open [`print/Coffee_Bean_Slow_Feeder_P1S.3mf`](print/Coffee_Bean_Slow_Feeder_P1S.3mf) in Bambu Studio, or slice the files in [`stl/`](stl/) on any printer (0.2 mm layers, 2–3 walls, 15 % infill, tree supports on build plate only for the body and the base).
3. **Upload the code:** open [`firmware/coffee_feeder/coffee_feeder.ino`](firmware/coffee_feeder/coffee_feeder.ino) in the Arduino IDE, choose **Arduino Nano** and processor **ATmega328P** (or **ATmega328P (Old Bootloader)** if the upload fails), and click Upload.
4. **Build:** follow the [build guide](https://jovit.github.io/coffee-bean-slow-feeder/) from section 0 to G.

### Firmware settings

The settings are at the top of `coffee_feeder.ino`:

| Setting | Default | What it does |
|---|---|---|
| `DISK_RPM` | `12` | Disk speed. Above about 14 the motor may skip. |
| `DIRECTION` | `1` | Set to `-1` to turn the disk the other way. |
| `AUTO_STOP_MINUTES` | `10` | Stops and releases the motor if left on (`0` = never). |
| `BATTERY_CHECK` | `false` | Set to `true` once the two optional 100 kΩ resistors are fitted (guide step C.11), to stop at low battery. |
| `LOW_BATTERY_V` | `3.30` | Low-battery threshold, in volts. |
| `UNJAM_EVERY_STEPS` | `0` | For example `2038`: back off briefly every half turn to free stuck beans. |

---

## Changes

- **2026-12-13:** The charger holder in the electronics base now fits the real TP4056 USB-C board (26.7 × 17.15 × 0.95 mm). Its B+/B− end slides into a slot, and its own USB-C socket slides down a channel. The battery is now held down with double-sided tape. **If you printed the electronics base before this date, reprint it.** The other parts didn't change.
- **2026-12-12:** First release.

---

## License

Released under the [MIT License](LICENSE).
