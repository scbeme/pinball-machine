# DP-28 controller board

**Revision:** 20261227-02 · **Source:** CobraPin Pinball Controller design files (open source, GPLv3, KiCad), checked at v2.01 · Purchased board revision TBD

| ID | Board | Role |
|---|---|---|
| DP-28A | CobraPin Pinball Controller, with two plug-in Blue Pill (STM32F103C8T6) processor boards, board 0 and board 1 | Coil drivers, switch inputs, light groups 1 and 2 |
| DP-28B | Expansion board: CobraPin SweetLED board. Backup: CobraPin Satellite board | Further switch inputs and light group 3; device pin assignments TBD |

### Expansion board (DP-28B): CobraPin SweetLED

Sources: Cobra Amusements reply, received 2026-12-07; board [photo](drawings/dp-28b_sweetled_photo_top.png) and [silkscreen](drawings/dp-28b_sweetled_silkscreen_top.png).

| Item | Value |
|---|---|
| Processor and firmware | Same processor and OPP firmware as the other CobraPin boards, per Cobra Amusements (maker). Cobra's shop sells one CobraPin processor board in OPP-configured variants (Boards 0, 1, 2, 3 and 252); Board 252 is the FadeCandy-alternative LED variant, one chain of 256 LEDs addressed 252-0-0 to 252-0-255, data on pin B15. Consistent with the board photo (48-pin LQFP processor, 8 MHz crystal, SWD header). The chip marking is not legible and no Cobra document names the part. Not bench verified |
| OPP number | 252 ([configuration file](../../../system/software/opp/README.md#expansion-board-dp-28b)) |
| Pin numbers | J2: 0, 1, 2, 3, G, CK, 5, 6, 7 · J3: 8, 9, 10, 11, G, 12, 13, 14, 15 · J4: 23, 22, 21, 20, G, 19, 18, 17, 16 · J5: 31, 30, 29, 28, G, 27, 26, 25, 24 (order as read on the silkscreen; pin 2 and CK are highlighted) |
| Processor and USB | Processor and USB-C (J6) on the board; no plug-in processor board |
| Inputs | 60 V blocking diode per input; 30 direct inputs (Cobra shop listing; the listing also offers reconfiguring 8 inputs as 8 RC servo outputs, not used). The silkscreen shows 31 numbered pins; the design uses the listed 30, so one numbered pin is not counted as an input (which one is not identified) |
| NeoPixel capacity | 256 RGB or 192 RGBW pixels (Cobra shop listing) |
| Backup | CobraPin Satellite: 23 inputs, 8 coil outputs, 1 NeoPixel output, own processor board and USB-C |
| Pin quantity assessment | [Electrical Master](../../../system/electrical_master.md#pin-quantity-assessment) |
| LED output | J7: N/C, DOUT, GND (data and ground only). LED chain power is supplied separately |

| File | Supplied as |
|---|---|
| `drawings/dp-28b_sweetled_photo_top.png` | `1797373393008_Image.jpg` (pinside.com photo; converted to PNG) |
| `drawings/dp-28b_sweetled_silkscreen_top.png` | `1797373409208_4148a4b902cae73e8ffb1802451d1830a2c9a09e.png` |

## 1. Requirements

| Item | Requirement |
|---|---|
| Board content and pins | [Electrical Master](../../../system/electrical_master.md#board-architecture): Board architecture and I/O map |
| Power | 24 V to J9 from [DP-29 24 V coil supply](../dp-29_24v_coil_supply/README.md); NeoPixel 5 V to J10 from [DP-30 5 V supply](../dp-30_5v_supply/README.md). Processor boards and the DP-28B expansion board powered over USB from the host |
| Jumpers | JP9 open (surge-limiter thermistor TH1 active). JP10 and JP11 open (relay output J15 not used) |
| Coil flyback | On-board diode per coil output; no diode at the coil. The wire to the supply (HV) pin of the same connector is mandatory: [Coil flyback](../../../system/system_common_components/README.md) |
| Grounds | Single star ground at the CobraPin board ground: [Electrical Master](../../../system/electrical_master.md#grounding-architecture) |
| Bank fuses | On-board 5×20 mm holders, one per coil bank (F1–F3) plus F4, the NeoPixel 5 V fuse (holder rated 10 A; MPF CobraPin documentation and Pinball Makers wiki); slow-blow. F1 to F3: T1.6A slow-blow (Littelfuse 218), provisional; on the test rig a BOJACK T1.6A opened at about 5.7 s with one coil stuck on at 24 V (4.247 A). F_SENS (24 V inductive sensors) is not an on-board fuse; it is a separate fuse (see the Electrical Master). Rating is set by the [coil bank fuse test](../../../system/system_common_components/tests/test_coil_bank_fuse.md) (TBD). Fuses are user-supplied |
| Board identification | Each processor board is identified by its serial number (board 0 = serial 0, board 1 = serial 1). Verified with J9 unplugged and the capacitors discharged, at setup and after any processor board is replaced, reflashed or removed from its socket |
| Wiring | Coil wire: Electrical Master. Connector mating parts TBD |

## 2. Mechanical

TBD, defined by CAD.

## 3. Electrical

Connection drawing: [schematic.svg](schematic.svg) (DP-28A connectors, fuses, jumpers and pin assignments).

Board circuit: [CobraPin design files](https://github.com/cobra18t/cobrapin/tree/db459d9ed5b3528c2ab9b2fb72c7eb50baca628b/KiCad). Not copied into this repository.

### 3.1 Blue Pill board as purchased

Source: Amazon vendor listing (ASIN B0G1S5M8YB), read 2026-11-19. The listing is the only documentation: no board schematic or datasheet exists, and the seller is a reseller, not the manufacturer. The chip is documented by ST (DS5319); the board is not. The seller may change or stop selling this board; the ASIN is not a controlled part source.

Photo of the board as used: [bluepill_actual.png](bluepill_actual.png)

| Item | Listing value |
|---|---|
| Seller / brand | EC Buying (ShenZhen EC Buyiing Technology Co). Reseller, not the manufacturer |
| Pack | 3 boards: 2 fitted on DP-28A (board 0 and board 1), 1 spare |
| MCU | STM32F103C8T6, ARM Cortex-M3, 72 MHz |
| Memory | 64 KB flash, 20 KB SRAM |
| Supply range (MCU) | 2.0 to 3.6 V |
| Crystal | 4 to 16 MHz (MCU range; board crystal marked 8000 in the project photo, 8 MHz in the bench test card) |
| Reset | POR / PDR |
| USB | Type-C (the listing also says "Micro USB" in one feature bullet; the specification line and the bench board are Type-C) |
| Debug | SWD, 3 wires |
| Headers | 2.54 mm single-row pins, soldered (pins welded) |
| Size / color | 53 mm x 22 mm, blue |

| Not stated by the listing | Status |
|---|---|
| Regulator part and current rating | Unknown |
| Diode between USB VBUS and the 5V pin | Unknown |
| USB D+ pull-up resistor value | Unknown |
| Flash size actually fitted (chip marking vs. 64 KB) | Not verified |
| Whether later shipments match this board | No assurance |

## 4. Software

Blue Pill firmware and driver map: Software Master. Board configuration: [OPP](../../../system/software/opp/README.md). Fire and hold times: Control and Timing Table. No hardware autofire; all solenoid firing runs through the board firmware.

### 4.1 Bench programming setup

Diagrams: [ST-Link SWD wiring](bench_stlink_wiring.svg), [USB power chain](bench_usb_power.svg).

| Item | Setup |
|---|---|
| Programmer | ST-Link V2 clone, SWD: SWCLK (pin 2) and SWDIO (pin 4) from the bottom row (2-4-6-8-10), GND on the top row; GND pin and wire colors TBD |
| Wrong row | Signals on the top row 1-3-5-7-9 (RST / SWIM) give "unable to connect to the target" |
| 3.3V wire | Not connected. The Blue Pill is powered from USB only |
| CobraPin socket | Remove the Blue Pill from its CobraPin socket to flash it. Programming while fitted is not verified |
| Boot jumpers | BOOT0 = 0, BOOT1 = 0 |
| USB chain | Mac USB-C port, USB-C to USB-A adapter at the Mac, USB-A to USB-C cable to the Blue Pill. Adapter at the Blue Pill end gives 0 V |
| First connect | Approve "Allow accessory to connect" on the Mac. Board appears as `/dev/cu.usbmodem...` (not in Finder) |
| Tools | VS Code with PlatformIO, ARM-native toolchain override `toolchain-gccarmnoneeabi@~1.120301.0` (Apple Silicon) |

## 5. Acceptance Criteria

TBD
