# DP-28 controller board

**Revision:** 20261211-01 · **Source:** CobraPin Pinball Controller design files (open source, GPLv3, KiCad), checked at v2.01 · Purchased board revision TBD

| ID | Board | Role |
|---|---|---|
| DP-28A | CobraPin Pinball Controller, with two plug-in Blue Pill (STM32F103C8T6) processor boards, board 0 and board 1 | Coil drivers, switch inputs, light groups 1 and 2 |
| DP-28B | Expansion board: CobraPin SweetLED board. Backup: CobraPin Satellite board | Further switch inputs and light group 3; pins TBD |

### Expansion board (DP-28B): CobraPin SweetLED

Source: Cobra Amusements reply, received 2026-12-07.

| Item | Value |
|---|---|
| Processor and firmware | Same processor as the other CobraPin boards; same firmware |
| OPP number | 252 ([configuration file](../../../system/software/opp/README.md#expansion-board-dp-28b)) |
| Pin numbers | Marked on the board silkscreen; not yet recorded |
| Inputs | 60 V blocking diode per input; 30 direct inputs (Cobra shop listing) |
| NeoPixel capacity | 256 RGB or 192 RGBW pixels (Cobra shop listing) |
| Backup | CobraPin Satellite: 23 inputs, 8 coil outputs, 1 NeoPixel output, own processor board and USB-C |
| Pin quantity assessment | [Electrical Master](../../../system/electrical_master.md#pin-quantity-assessment) |
| Open | Pinout requested from Cobra; whether a processor board ships with it and a third host USB port |
| LED output | J7: data and ground only. LED chain power is supplied separately |

## 1. Requirements

| Item | Requirement |
|---|---|
| Board content and pins | [Electrical Master](../../../system/electrical_master.md#board-architecture): Board architecture and I/O map |
| Power | 24 V to J9 from [DP-29 24 V coil supply](../dp-29_24v_coil_supply/README.md); NeoPixel 5 V to J10 from [DP-30 5 V supply](../dp-30_5v_supply/README.md). Processor boards powered over USB from the host. Expansion board power TBD |
| Jumpers | JP9 open (surge-limiter thermistor TH1 active). JP10 and JP11 open (relay output J15 not used) |
| Coil flyback | On-board diode per coil output; no diode at the coil. The wire to the supply (HV) pin of the same connector is mandatory: [Coil flyback](../../../system/system_common_components/README.md) |
| Grounds | Single star ground at the CobraPin board ground: [Electrical Master](../../../system/electrical_master.md#grounding-architecture) |
| Board identification | Each processor board is identified by its serial number (board 0 = serial 0, board 1 = serial 1). Verified with J9 unplugged and the capacitors discharged, at setup and after any processor board is replaced, reflashed or removed from its socket |
| Wiring | Coil wire: Electrical Master. Connector mating parts TBD |

## 2. Mechanical

TBD, defined by CAD.

## 3. Electrical

Connection drawing: [draft_schematic.svg](draft_schematic.svg) (DP-28A connectors, fuses, jumpers and pin assignments).

Board circuit: [CobraPin design files](https://github.com/cobra18t/cobrapin/tree/db459d9ed5b3528c2ab9b2fb72c7eb50baca628b/KiCad). Not copied into this repository.

### 3.1 Blue Pill board as purchased

Source: Amazon vendor listing (ASIN B0G1S5M8YB), read 2026-11-19. The listing is the only documentation: no board schematic or datasheet exists, and the seller is a reseller, not the manufacturer. The chip is documented by ST (DS5319); the board is not. The seller may change or stop selling this board; the ASIN is not a controlled part source.

Photo of the board as used: [interim_bluepill_actual.png](interim_bluepill_actual.png)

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

Diagrams: [ST-Link SWD wiring](interim_bench_stlink_wiring.svg), [USB power chain](interim_bench_usb_power.svg).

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
