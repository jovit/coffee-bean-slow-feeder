# Coffee Bean Slow Feeder: parts list (AliExpress)

These are the exact parts the build guide and the clips on the electronics insert were designed around. Board sizes vary between sellers: **measure yours before printing** (guide step A.1). For each link, pick the option shown in **Option to pick**.

| # | Part | Qty used | Option to pick | Notes | Link |
|---:|---|---:|---|---|---|
| 1 | LiPo battery **103450**, 3.7 V 2000 mAh, JST-PH 2.0 plug | 1 | 1 pc | About 10 × 34 × 50 mm. It is held with double-sided tape, so the exact size isn't critical (up to about 11 mm thick with 1 mm foam tape). Check the plug polarity before use (guide B.1). | [AliExpress](https://www.aliexpress.com/item/1005011979367691.html) |
| 2 | **TP4056** USB-C charger board **with protection** | 1 | Type-C | Sold in packs; one is used. The clip fits this board: 26.7 × 17.15 × 0.95 mm, with its USB-C socket sticking out slightly at one end. | [AliExpress](https://www.aliexpress.com/item/1005007089641829.html) |
| 3 | **MT3608** boost board | 1 | no USB | 37 × 17.3 mm. Set to 5.0 V during the build (guide C.5). | [AliExpress](https://www.aliexpress.com/item/1005009065980527.html) |
| 4 | **Arduino Nano** (ATmega328P), USB-C | 1 | Type-C, unsoldered | 43.2 × 18 mm. Pins not soldered: the wires are soldered straight to the board. | [AliExpress](https://www.aliexpress.com/item/1005012899251640.html) |
| 5 | **28BYJ-48** 5 V stepper motor + **ULN2003** driver board | 1 set | 5 V, 1 set | Driver board 35 × 32 mm. | [AliExpress](https://www.aliexpress.com/item/1005009089856380.html) |
| 6 | Waterproof **USB-C panel jack** with nut and cap | 1 | 6P | Mounts in the 12 mm hole in the insert's back panel. Sold in packs of 5. | [AliExpress](https://www.aliexpress.com/item/1005006256311650.html) |
| 7 | **12 mm latching push button with LED ring**, with wire socket | 1 | 12 mm with wire, **3–6 V**, self-locking | The LED runs on 5 V, so pick the 3–6 V LED version. "Self-locking" = latching (stays in when pressed). | [AliExpress](https://www.aliexpress.com/item/1005006477375437.html) |
| 8 | **JST-PH 2.0** 2-pin pigtail pairs (plug + socket) | 2 pairs | 5 pairs | The 3 spare pairs are a handy source of short wires. | [AliExpress](https://www.aliexpress.com/item/1005011794947106.html) |
| 9 | **470 µF 16 V** electrolytic capacitor | 1 | 20 pcs | | [AliExpress](https://www.aliexpress.com/item/1005004832742535.html) |

## Also needed

| Qty | Part | Notes |
|---:|---|---|
| 2 + 2 | **M3 × 8 mm socket-head screws** and **M3 nuts** | Hold the motor. The heads sit in recesses in the hopper floor. |
| ~1 m | Thin stranded wire, 22–26 AWG | Several colours helps. The spare JST pigtails also work. |
| ~15 cm | Double-sided tape, 1–2 cm wide | Holds the battery (guide F.1) and the capacitor (F.6). Foam mounting tape up to 1 mm thick, or thin tape. |
| — | Heat-shrink tubing 2–3 mm, or electrical tape | |
| ~190 g | PLA filament | For the five printed parts. |
| 2 | 100 kΩ resistors (*optional*) | Only for the low-battery stop (guide C.11). |
| 2 | 5.1 kΩ resistors (*only if needed*) | Only if your USB-C jack has no CC resistors (guide C.2 shows how to check). Without them, charge with a USB-A to USB-C cable. |

## Tools

- Soldering iron with stand (temperature-adjustable, 40–80 W) and 0.8 mm rosin-core solder
- Digital multimeter with DC volts, resistance and continuity (beep) modes
- Wire stripper and flush cutters
- Heat gun or lighter (for heat-shrink)
- Helping hands, a small vise, or masking tape
- 2.5 mm hex key (for the M3 screws)
- Small flat screwdriver (for the boost board's adjuster)
- Pliers
- Computer and a USB-C **data** cable (to upload the code)
- Phone charger and a USB-A to USB-C cable (for charging and testing)

See section 0.4 of the [build guide](https://jovit.github.io/coffee-bean-slow-feeder/) for more detail on each tool.
