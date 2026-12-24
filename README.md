# Coffee Bean Slow Feeder

A 3D-printed, battery-powered **slow feeder for the DF64 Gen 2 grinder**. It sits on the grinder in place of the stock hopper. A small stepper motor slowly turns a notched disk under the hopper floor, which drops beans into the burrs a bean or two at a time instead of all at once.

<p align="center">
  <img src="docs/img/hero.png" alt="Coffee Bean Slow Feeder" height="420" />
  &nbsp;&nbsp;
  <img src="docs/img/exploded_a.png" alt="Body, electronics insert and base pulled apart" height="420" />
</p>

## 📖 Build guide

**[Open the step-by-step build guide](https://jovit.github.io/coffee-bean-slow-feeder/)** (web page), or download the **[PDF version](Coffee_Bean_Slow_Feeder_Build_Guide.pdf)** (38 pages, landscape letter).

The guide assumes no prior electronics experience. It covers tools, multimeter and soldering basics, printing, uploading the code, all 19 wires (with a picture for each step), testing on the table, final assembly and troubleshooting.

---

## Key features

- **Drop-in for the DF64 Gen 2:** the electronics base copies the underside of the stock hopper, so it sits on the grinder the same way.
- **Slow, even feeding:** a 28BYJ-48 stepper turns a 5-notch disk at 12 rpm (about one notch per second). The beans fall through a drop hole and a tube straight into the grinder.
- **Battery powered with USB-C charging:** 2000 mAh LiPo, TP4056 charger, MT3608 boost to 5 V. About 4 hours of running per charge (roughly 100 doses of 2–3 minutes). The waterproof USB-C port is on the back, away from the coffee.
- **One-button use:** a 12 mm latching button with an LED ring is the power switch. The motor starts gently, runs quietly (the code fades the current from coil to coil instead of switching it hard), and stops by itself after 10 minutes if you forget it.
- **All electronics on one insert:** the boards, the battery, the button and the USB-C jack all go onto a single printed insert, out in the open on your table. You wire and test everything there, then slide the insert into the base until it clicks. To change the code later, pull the insert out and plug a cable into the Nano.
- **No glue, five printed parts:** spring clips at both ends press the boards firmly into the insert, the bottom cover clicks into the body, and the base twist-locks onto the body (a 20° bayonet with one wide tab, so it only fits one way). Double-sided tape holds the battery, so its exact size doesn't matter.
- **Easy to print:** about 5 h and 180 g of PLA on a Bambu Lab P1S. Only the body and the base need supports (tree, build plate only).

---

## Repository contents

| Path | Description |
|---|---|
| [`Coffee_Bean_Slow_Feeder_Build_Guide.pdf`](Coffee_Bean_Slow_Feeder_Build_Guide.pdf) | The illustrated build guide as a PDF. |
| [`docs/`](docs/) | The same guide as a web page (`index.html`, served with GitHub Pages), its images, and `make_pdf.sh`, which rebuilds the PDF with Google Chrome. |
| [`BOM_AliExpress.md`](BOM_AliExpress.md) | Parts list with AliExpress links, which option to pick, and the few extra items and tools you need. |
| [`print/`](print/) | Ready-to-print Bambu Studio projects for a P1S (0.4 mm nozzle, 0.20 mm layers, PLA, walls and supports already set). `Coffee_Bean_Slow_Feeder_P1S.3mf`: all five parts. `Electronics_Insert_P1S.3mf`: only the insert. `New_Base_and_Insert_P1S.3mf`: the base and the insert, if you printed the version from before the insert. |
| [`stl/`](stl/) | The five printed parts as STL, already oriented flat side down: `01_Main_Body`, `02_Bottom_Cover`, `03_Electronics_Base`, `04_Disk`, `05_Electronics_Insert`. |
| [`cad/`](cad/) | `Coffee_Bean_Slow_Feeder_printed_parts.step`: the five printed parts in their assembled positions, for editing in any CAD program. |
| [`firmware/coffee_feeder/`](firmware/coffee_feeder/) | Arduino sketch for the Nano. No extra libraries needed. |

The Fusion source file isn't included because it contains third-party models of the electronics boards that can't be redistributed. The STEP file has all the printed geometry.

---

## How it fits together

<p align="center">
  <img src="docs/img/ins_8_wired.png" alt="The electronics insert with everything wired" width="58%" />
  <img src="docs/img/slide_in.png" alt="The insert slides into the base" width="40%" />
</p>
<p align="center">
  <img src="docs/img/insert_layout.png" alt="Electronics layout on the insert" width="49%" />
  <img src="docs/img/schematic.png" alt="Circuit diagram" width="49%" />
</p>

- **Main body:** the hopper, with the motor screwed under its sloped floor and the disk on the motor shaft.
- **Bottom cover:** clicks into the body under the motor. The beans fall through its round hole, and the motor cable comes out of its rectangular hole.
- **Electronics insert:** holds the battery, charger, boost board, Nano, motor driver, capacitor, button and USB-C jack, and contains the bean tube. Two arms click it into the base.
- **Electronics base:** an empty cup with two slits for the insert's button and USB-C panels. It sits on the grinder and twist-locks onto the body.

---

## Quick start

1. **Order the parts:** see [`BOM_AliExpress.md`](BOM_AliExpress.md). Don't forget the two **M3 × 8 mm** socket-head screws and nuts for the motor, and about 15 cm of double-sided tape for the battery and capacitor. The clips fit specific board sizes, so **measure your boards before printing** (guide step A.1).
2. **Print:** open [`print/Coffee_Bean_Slow_Feeder_P1S.3mf`](print/Coffee_Bean_Slow_Feeder_P1S.3mf) in Bambu Studio, or slice the files in [`stl/`](stl/) on any printer (0.2 mm layers, 15 % infill, 4 walls for the insert, 3 for the base, 2–3 for the rest, tree supports on build plate only for the body and the base).
3. **Upload the code:** open [`firmware/coffee_feeder/coffee_feeder.ino`](firmware/coffee_feeder/coffee_feeder.ino) in the Arduino IDE, choose **Arduino Nano** and processor **ATmega328P** (or **ATmega328P (Old Bootloader)** if the upload fails), and click Upload.
4. **Build:** follow the [build guide](https://jovit.github.io/coffee-bean-slow-feeder/) from section 0 to G.

### Firmware settings

The settings are at the top of `coffee_feeder.ino`:

| Setting | Default | What it does |
|---|---|---|
| `DISK_RPM` | `12` | Disk speed. Slower is quieter. Above about 14 the motor may skip. |
| `DIRECTION` | `1` | Set to `-1` to turn the disk the other way. |
| `AUTO_STOP_MINUTES` | `10` | Stops and releases the motor if left on (`0` = never). |
| `MOTOR_BOOST` | `0.0` | `0` is quietest. Up to `0.5` makes the motor stronger, but louder. |
| `BATTERY_CHECK` | `false` | Set to `true` once the two optional 100 kΩ resistors are fitted (guide step C.11), to stop at low battery. |
| `LOW_BATTERY_V` | `3.30` | Low-battery threshold, in volts. |
| `UNJAM_EVERY_STEPS` | `0` | For example `2038`: back off briefly every half turn to free stuck beans. |

---

## Changes

- **2026-12-24:** **Quieter motor.** The code now fades the current smoothly between the motor's coils instead of switching them on and off. The wiring didn't change: upload [`coffee_feeder.ino`](firmware/coffee_feeder/coffee_feeder.ino) again (guide step B.3) with the button off. If the motor ever feels too weak, raise `MOTOR_BOOST`.
- **2026-12-22, second update:** The **boost board (MT3608)** is now squeezed at three heights, like the other boards, so thinner and shorter ones sit tight too (1.0–1.7 mm thick, 36–37.3 mm long). Only the insert changed, and the board goes in the same way. **Already printed the insert?** If your boost board is a little loose, stick about 2 mm of double-sided foam tape behind its middle; there's no need to reprint.
- **2026-12-22:** Better clips on the **electronics insert**. Every board is now held at both ends by springs that keep pressing on it, so nothing rattles, and the hooks reach further over the boards. The motor driver and the Nano get a second clip each. The boost board now goes in differently: stand its bottom edge in two grooves, then push its top edge back until both arms click (guide step F.2). **Already have the insert from 2026-12-21?** Print only [`Electronics_Insert_P1S.3mf`](print/Electronics_Insert_P1S.3mf) (about 1 h 25 min, 35 g) and move the boards over; the base and the wiring didn't change.
- **2026-12-21:** New **electronics insert**. All the boards, the battery, the button and the USB-C jack now go onto one part that you wire and test on the table, then slide into the base until it clicks. The base is now an empty cup with two slits; its posts and the separate charger holder are gone. The wiring list is unchanged, but the boost board's four wires now go on its parts side. The base is 4 mm taller. **Upgrading?** Print only [`New_Base_and_Insert_P1S.3mf`](print/New_Base_and_Insert_P1S.3mf) (about 2 h 20 min); the body, cover and disk didn't change.
- **2026-12-13:** The charger holder in the electronics base now fits the real TP4056 USB-C board (26.7 × 17.15 × 0.95 mm). Its B+/B− end slides into a slot, and its own USB-C socket slides down a channel. The battery is now held down with double-sided tape. **If you printed the electronics base before this date, reprint it.** The other parts didn't change.
- **2026-12-12:** First release.

---

## License

Released under the [MIT License](LICENSE).
