# Electrical Master

**Revision:** 20261228-01 · **Date:** 2026-12-23

## Block diagram

![System electrical block diagram](drawings/electrical_block_diagram.svg)

## Schematic

![System electrical schematic](drawings/system_electrical_schematic.svg)

First draft. AC entry and cabinet outlets, supplies, coil-rail protection, controller boards, grounds and device blocks. Safety layers (Mains, Tier 1 to Tier 3) are marked on the drawing. Coil and input pin numbers are not drawn; see [I/O map](#io-map). The controller board circuit is the CobraPin open-source design: [github.com/cobra18t/CobraPin](https://github.com/cobra18t/CobraPin), design files v2.01. The design files are not stored in this repository.

## Safety architecture

Industry-standard, defense-in-depth electrical safety (requirement C-03). Protection is organized in three tiers by scope, below an AC-mains tier. Each tier is independent, and the default state on any loss of control or power is **coils OFF**.

| Tier | Scope | Protection |
|---|---|---|
| Mains | Whole machine | Fused + switched AC inlet (F_AC and the rocker combined in one filtered C14 inlet module, DP-13 Master power switch), covered L / N / PE distribution blocks, chassis earth bond, GFCI at the wall (portable use) |
| Tier 1 | Coil rail (all 18 coils) | F_MAIN ahead of the CobraPin coil power input J9; bleeder P-04 across J9 +24 V and GND |
| Tier 2 | One circuit / feed | CobraPin bank fuses F1–F3, sensor fuse F_SENS and the 5 V rail fuses — clear a hard short and isolate one branch; bank fuses also clear a stuck-on coil (T1.6A slow-blow (Littelfuse 218), provisional) |
| Tier 3 | One device | Fail-safe default: each CobraPin gate pulldown holds its MOSFET OFF on loss of signal; flyback diode per coil output; switch inputs protected by a resettable fuse and a 3.3 V clamp; LEDs de-energize with 5 V loss; single star ground |

**Stuck coil or shorted driver (≈4.5 A):** cleared by the CobraPin bank fuse, rated to open on one stuck-on coil and to pass normal fire pulses; T1.6A slow-blow (Littelfuse 218), provisional: stuck-on coil opening shown on the test rig, normal play survival not verified ([Coil bank fuse test](system_common_components/tests/test_coil_bank_fuse.md)). Rail-current detection is added only if no bank fuse rating meets both conditions. **Hard shorts (tens of A):** cleared by the bank fuses. One open bank fuse disables every coil on that bank. No per-coil fuses are used. All firing runs through board firmware (no hardware autofire; Machine Master, Electrical).

**Surge limiter:** CobraPin thermistor TH1 (NTC, 1.5 Ω at 25 °C) is in series with J9 and limits switch-on current. Its resistance falls as it heats. Jumper JP9, which bypasses it, is left open. It is not a safety layer.

**Bulk filter:** the CobraPin 2 × 10,000 µF capacitors are the 24 V bulk filter; there is no external capacitor bank.

**Open safety items**

| Item | Status |
|---|---|
| Bank fuse: stuck-on coil opening time and coil temperature | Test rig, BOJACK T1.6A, one coil stuck on at 24 V (4.247 A): the fuse opened at about 5.7 s; coil warm by touch, no smell, smoke or discoloration; winding about 75 °C average, estimated from the current drop. A second coil, not on video, opened about 2 s later and was hot with a slight odor. Re-verify with the Littelfuse 218 part on the machine prototype |
| Bank fuse: normal play survival, one flipper coil holding per bank (0.668 A bench) plus coil pulses on the same bank | Not verified. The test rig passed 10 pulses of 130 ms on 2 coils |
| Bank fuse part with a DC voltage rating | Not selected (the Littelfuse 218 series datasheet lists no DC rating) |
| Coil left on at hold level (below fuse opening current) | No verified protection; firmware max-on timer not yet implemented (DC-04 Flipper assembly: 2 minutes; other coils TBD) |
| Stored charge | CobraPin carries 2 × 10,000 µF on the 24 V coil rail, charged after the supply is switched off. The on-board path (three 33 kΩ bank indicators) takes several minutes (estimate). The bleeder is required across J9 +24 V and GND; value and discharge time TBD |
| Coil output state on firmware hang or host loss | Not verified for OPP firmware |

### Circuit fuse table

One fused feed per circuit. Ratings are set during the power-supply and coil-coordination design tasks (bench thermal-withstand, test DC-06) and are left blank until defined. CobraPin bank fuses are 5 × 20 mm slow-blow, 10 A maximum (CobraPin documentation).

| Fuse | Tier | Circuit / feed | Coils | Rating |
|---|---|---|---|---|
| F_AC | Mains | AC mains input (P-01) | — | TBD |
| F_MAIN | 1 | 24 V coil rail, ahead of CobraPin J9 | — | TBD |
| CobraPin F1 | 2 | Bank A (J6): DC-04C, DC-01A–C, DB-01, DB-03 eject | 6 | T1.6A, provisional |
| CobraPin F2 | 2 | Bank B (J7): DC-04B, DC-02A–B, DC-03A–B | 5 | T1.6A, provisional |
| CobraPin F3 | 2 | Bank C (J8): DC-04A, DC-05 (3), DC-07 (2), DC-06 (1) | 7 | T1.6A, provisional |
| CobraPin F4 | 2 | CobraPin NeoPixel 5 V input J10 to J11, J12, J14 | — | TBD |
| F_SENS | 2 | 24 V inductive sensors x9 (DP-18 x7, DB-01, DB-04) | — | TBD |
| F_5V_LOGIC | 2 | 5 V logic rail (Hall boards, switch inputs) | — | TBD |
| F_5V_LED | 2 | 5 V lighting rail (WS2812B addressable LEDs, ~103) | — | TBD |

Coils on CobraPin F1–F3 total 18 (power-budget counts; the DC-05 and DC-07 coil counts are confirmed by bench test). F_SENS carries no coils; the F_SENS sensor feed is separate from the coil rail. Fuse designators F1–F4 are those on the CobraPin board.

## Grounding architecture

![System grounding architecture](drawings/grounding_architecture.svg)

Single-point **star ground** at the CobraPin board ground, which is common to its power inputs and connector ground pins. The system bonds to earth at one point.

- **Coil current:** returns through the CobraPin coil outputs to board ground and through J9 to the 24 V supply. No separate coil-return or gate-return wires.
- **24 V coil wiring:** 18 AWG for drop-target pulse-fire coils (CobraPin coil connectors accept AWG 22–16). Not established for continuous-hold coils.
- **Switch and sensor returns:** to the ground pin (pin 5) of input connectors J1–J5, and the 24 V sensor supply return to the star.
- **LED 5 V return:** heavy (~6 A); routing to the star TBD.
- **Single earth bond:** CobraPin board ground bonds to chassis / mains protective earth (PE) at one point; GFCI protection depends on this bond.
- **Host ground:** the host PC is mains-earthed and connects to the processor boards over USB (P-07), so its USB ground ties board ground to the same earth reference. If a ground loop appears, add a USB isolator.
- **DP-42 USB hub:** the EG STARTS encoder connects through the permanent self-powered DP-42 USB hub on the host's 4th USB-A port, which also provides a free maintenance port (keyboard, mouse, flash drive). The three OPP serial links (DP-28A processor boards 0 and 1, DP-28B SweetLED) stay on direct host ports so a hub does not reorder their serial device paths.

## Board architecture

All coil drivers are on the controller board. There are no per-device driver boards.

| ID | Board | Content |
|---|---|---|
| DP-28A | CobraPin Pinball Controller | Two plug-in STM32F103 (Blue Pill) processor boards, board 0 and board 1, OPP firmware; 24 MOSFET coil outputs in three fused banks (J6–J8), each with gate resistor, gate pulldown, indicator LED and flyback diode; 38 direct switch inputs (J1–J5); two NeoPixel outputs (J11, J12) with on-board level shifting; relay control output J15 (not used); coil power input J9 with surge limiter and capacitors |
| DP-28B | Expansion board | **CobraPin SweetLED board** (decision D83, session 2026-12-11; supersedes D75). Per Cobra Amusements: same processor and OPP firmware as the other CobraPin boards (not bench verified), OPP number 252, a 60 V blocking diode on each input, J7 data and ground only (LED chain power supplied separately). Cobra shop listing: 30 direct inputs, NeoPixel output 256 RGB or 192 RGBW pixels. The ~103 WS2812 LEDs (DP-31–41) split over J11, J12 and DP-28B J7. **Backup:** CobraPin Satellite (23 inputs, 8 coil outputs, 1 NeoPixel output, own processor board and USB-C). Processor and USB-C on the board; pin numbers in the [DP-28 Controller board README](../devices/controllers_power/dp-28_controller_board/README.md). Device pin assignments TBD |

- **Pins kept free:** A13 and A14 on both CobraPin processor boards (coil output 0 and input 16) stay unwired, leaving 22 coil outputs and 36 direct inputs.
- **Firing rule:** a firing input and its coil are on the same processor board.
- **Coil wiring:** each coil connects between its output pin and the supply (HV) pin of the **same** connector, so the flyback diode returns to that bank.
- **Source:** CobraPin design files v2.01. The seller supplies v2.02; its changes are not reviewed.

## I/O map

DP-28A CobraPin Pinball Controller with DP-28B expansion board; OPP firmware. Connector pins and numbers are from the CobraPin v2.01 design files. Coil numbers and switch numbers are separate MPF number sets (coil 0-0-1 and switch 0-0-1 are different pins).

### Coil outputs

**J6: bank A, CobraPin F1**

| Pin | MPF number | STM32 | Assignment |
|---|---|---|---|
| 1 | 0-0-14 | B10 | DB-03 Ball trough eject |
| 2 | 0-0-13 | B1 | DB-01 Scoop eject |
| 3 | 0-0-12 | B0 | DC-01C Pop bumper |
| 4 | 0-0-0 | A13 | unwired (kept free) |
| 5 | 0-0-11 | A3 | DC-01B Pop bumper |
| 6 | HV_A | — | Coil supply, bank A |
| 7 | 0-0-10 | A2 | DC-01A Pop bumper |
| 8 | 0-0-9 | A1 | DC-04C Flipper lower-R |
| 9 | 0-0-8 | A0 | spare |

**J7: bank B, CobraPin F2**

| Pin | MPF number | STM32 | Assignment |
|---|---|---|---|
| 1 | 0-0-1 | A8 | DC-04B Flipper lower-L |
| 2 | 0-0-2 | A9 | DC-02A Slingshot L |
| 3 | 0-0-3 | A10 | DC-02B Slingshot R |
| 4 | 0-0-4 | B6 | DC-03A Outlane save L |
| 5 | HV_B | — | Coil supply, bank B |
| 6 | 0-0-5 | B7 | DC-03B Outlane save R |
| 7 | 0-0-6 | B8 | spare |
| 8 | 0-0-7 | B9 | spare |
| 9 | 0-0-15 | B11 | spare |

**J8: bank C, CobraPin F3**

| Pin | MPF number | STM32 | Assignment |
|---|---|---|---|
| 1 | 1-0-1 | A8 | DC-04A Flipper upper-L |
| 2 | 1-0-2 | A9 | DC-05 Drop target bank, coil 1 |
| 3 | 1-0-3 | A10 | DC-05 Drop target bank, coil 2 |
| 4 | HV_C | — | Coil supply, bank C |
| 5 | 1-0-4 | B6 | DC-05 Drop target bank, coil 3 |
| 6 | 1-0-5 | B7 | DC-07 Drop target inline, coil 1 |
| 7 | 1-0-6 | B8 | DC-07 Drop target inline, coil 2 |
| 8 | 1-0-7 | B9 | DC-06 Drop target (single) |
| 9 | 1-0-0 | A13 | unwired (kept free) |

**J15: relay control** — not used; JP10 and JP11 left open.

### Switch inputs

**J1: board 0**

| Pin | MPF number | STM32 | Assignment |
|---|---|---|---|
| 1 | — | — | not an input |
| 2 | 0-0-1 | B12 | DP-09L Flipper button L |
| 3 | 0-0-2 | B13 | DP-09R Flipper button R |
| 4 | 0-0-3 | B14 | DC-01A Pop bumper switch |
| 5 | GND | — | ground |
| 6 | 0-0-8 | A15 | DC-01B Pop bumper switch |
| 7 | 0-0-9 | B3 | DC-01C Pop bumper switch |
| 8 | 0-0-10 | B4 | DC-02A-sw1, -sw2 Slingshot L switches (parallel) |
| 9 | 0-0-11 | B5 | DP-18D Rollover, L outlane |

**J2: board 0**

| Pin | MPF number | STM32 | Assignment |
|---|---|---|---|
| 1 | 0-0-27 | A7 | DP-24B Rebound switch |
| 2 | 0-0-26 | A6 | DP-24A Rebound switch |
| 3 | 0-0-25 | A5 | DP-18G Rollover, R outlane |
| 4 | 0-0-24 | A4 | DC-02B-sw1, -sw2 Slingshot R switches (parallel) |
| 5 | GND | — | ground |
| 6 | 0-0-19 | C15 | DP-20R Programmable button R |
| 7 | 0-0-18 | C14 | DP-20L Programmable button L |
| 8 | 0-0-17 | C13 | DP-12 Start button |
| 9 | 0-0-16 | A14 | unwired (kept free) |

**J3: board 1**

| Pin | MPF number | STM32 | Assignment |
|---|---|---|---|
| 1 | — | — | not an input |
| 2 | 1-0-1 | B12 | DC-05A Drop target bank Hall |
| 3 | 1-0-2 | B13 | DC-05B Drop target bank Hall |
| 4 | 1-0-3 | B14 | DC-05C Drop target bank Hall |
| 5 | GND | — | ground |
| 6 | 1-0-8 | A15 | DC-05D Drop target bank Hall |
| 7 | 1-0-9 | B3 | DC-05E Drop target bank Hall |
| 8 | 1-0-10 | B4 | DC-05F Drop target bank Hall |
| 9 | 1-0-11 | B5 | DC-05G Drop target bank Hall |

**J4: board 1**

| Pin | MPF number | STM32 | Assignment |
|---|---|---|---|
| 1 | 1-0-31 | B11 | DC-07A Drop target inline Hall |
| 2 | 1-0-30 | B10 | DC-07B Drop target inline Hall |
| 3 | 1-0-29 | B1 | DC-07C Drop target inline Hall |
| 4 | 1-0-28 | B0 | DC-07D Drop target inline Hall |
| 5 | GND | — | ground |
| 6 | 1-0-27 | A7 | DC-06 Drop target (single) Hall |
| 7 | 1-0-26 | A6 | DP-18A Rollover, top |
| 8 | 1-0-25 | A5 | DP-18B Rollover, top |
| 9 | 1-0-24 | A4 | DP-18C Rollover, top |

**J5: board 1**

| Pin | MPF number | STM32 | Assignment |
|---|---|---|---|
| 1 | 1-0-23 | A3 | spare |
| 2 | 1-0-22 | A2 | DP-18E Rollover, L inlane |
| 3 | 1-0-21 | A1 | DP-18F Rollover, R inlane |
| 4 | 1-0-20 | A0 | DP-09L Flipper button L (second input, contact paralleled with switch 0-0-1) |
| 5 | GND | — | ground |
| 6 | 1-0-19 | C15 | DB-01 Scoop sensor |
| 7 | 1-0-18 | C14 | spare (was DB-03 single sensor; trough is now 5 optical positions on DP-28B) |
| 8 | 1-0-17 | C13 | DB-04 Shooter lane sensor |
| 9 | 1-0-16 | A14 | unwired (kept free) |

### Expansion inputs

| Input | Location |
|---|---|
| DP-01A Standup target | DP-28B, pin TBD |
| DP-01B Standup target | DP-28B, pin TBD |
| DP-01C Standup target | DP-28B, pin TBD |
| DP-01D Standup target | DP-28B, pin TBD |
| DP-01E Standup target | DP-28B, pin TBD |
| DP-01F Standup target | DP-28B, pin TBD |
| DP-19 Standup target (single) | DP-28B, pin TBD |
| DB-03 Ball trough optical ×5 (4 balls + 1 jam) | DP-28B, pins TBD |
| DP-03 Spinner (ITR9606-F) | DP-28B, pin TBD |
| DP-04 Tilt (plumb-bob, digital) | DP-28B or board spare, pin TBD |

### NeoPixel outputs

| Output | Processor | Use |
|---|---|---|
| J11 pin 2 | Board 0, B15 | LED group 1 |
| J12 pin 2 | Board 1, B15 | LED group 2 |
| DP-28B J7 (data, ground) | DP-28B | LED group 3 |

### Wing configuration

OPP direction is set per wing (CobraPin OPP configuration files for board 0 and board 1, direct inputs).

| Wing | Board 0 | Board 1 |
|---|---|---|
| W0 | NEO_SOL | NEO_SOL |
| W1 | SOL | SOL |
| W2 | SOL | INP |
| W3 | SOL | INP |

### Firing links

Input and coil are on the same processor board. The DP-09L Flipper button L contact is wired to one input on each processor board, so each board fires its own left-side flipper coil locally.

| Input | Coil |
|---|---|
| DP-09L Flipper button L (switch 0-0-1, board 0) | DC-04B Flipper lower-L (coil 0-0-1) |
| DP-09L Flipper button L (switch 1-0-20, board 1) | DC-04A Flipper upper-L (coil 1-0-1) |
| DP-09R Flipper button R (switch 0-0-2, board 0) | DC-04C Flipper lower-R (coil 0-0-9) |
| DC-02A-sw1, -sw2 in parallel (switch 0-0-10) | DC-02A Slingshot L (coil 0-0-2) |
| DC-02B-sw1, -sw2 in parallel (switch 0-0-24) | DC-02B Slingshot R (coil 0-0-3) |
| DC-01A, B, C switches (switches 0-0-3, 0-0-8, 0-0-9) | DC-01A, B, C Pop bumper (coils 0-0-10, 0-0-11, 0-0-12) |
| DP-18D Rollover, L outlane (switch 0-0-11) | DC-03A Outlane save L (coil 0-0-4) |
| DP-18G Rollover, R outlane (switch 0-0-25) | DC-03B Outlane save R (coil 0-0-5) |

### Spare pins

| Board | Spare inputs | Spare coil outputs |
|---|---|---|
| DP-28A board 0 | none | 0-0-6, 0-0-7, 0-0-8, 0-0-15 (4) |
| DP-28A board 1 | 1-0-23 (1) | none |
| DP-28B | 15 (30 inputs less 15 assigned); pins TBD | — |

### Pin quantity assessment

Session 2026-12-11. Main-board counts are from the CobraPin v2.01 design files with A13 and A14 kept free on both processor boards. SweetLED counts are from the Cobra shop listing; its pin numbers are from the board silkscreen.

| Resource | Required | DP-28A (main) | DP-28B (SweetLED) | Total available | Spare |
|---|---|---|---|---|---|
| Direct switch inputs | 47 (33 on main, 14 on expansion) | 36 | 30 | 66 | 19 (3 main, 16 expansion) |
| Coil outputs | 18 | 22 | 0 | 22 | 4 |
| NeoPixel pixels (103 required) | 103 | 2 chains J11, J12 | 1 chain J7 (256 RGB) | well above 103 | — |

Expansion inputs required (14): DP-01A–F (6), DP-19, DB-03 optical ×5, DP-03, DP-04.

| Open point | Effect |
|---|---|
| Five main-board inputs on C13–C15 (DP-12, DP-20L, DP-20R, DB-01, DB-04) | 3.3 V-only pins shared with the 32 kHz crystal and LED; not tested as inputs |

### Not assigned

| Item | Reason |
|---|---|
| DP-28B pin numbers | Recorded in the [DP-28 Controller board README](../devices/controllers_power/dp-28_controller_board/README.md); device assignments TBD |
| DP-03 Spinner | Everlight ITR9606-F slotted optical; DP-28B input; slot vs flag CAD check pending (OI-05) |
| DP-04 Tilt sensor | DIY plumb-bob (digital) input; no analog accelerometer (no analog wing type) |
| DB-02 Ball lock | Quantity 0–1 |
| DP-23 Monitor menu joystick | To host via the cabinet USB encoder (EG STARTS kit) |
| DP-31 to DP-41 lights | LED chain index not assigned |

### User interface inputs

DP-23 Monitor menu joystick and the cabinet buttons DP-12 Game setup/start button (Button-1, Enter) and DP-20 Programmable button (Button-2, Button-3) connect to the DP-27 host through one USB encoder (EG STARTS kit; presents as a single USB gamepad). The kit's button LEDs are constant-on, not host-controlled. The CobraPin board-0 J2 inputs for DP-12 and DP-20 (C13–C15) stay wired as the fallback if the encoder is not used; the DP-23 joystick has no CobraPin pin. DP-21 Exit button and DP-22 Volume control are removed from the design — exit/quit and volume are on-screen menu functions driven by the joystick and Button-1.

### Open notes

- Assumption: one switch per DC-01 Pop bumpers unit.
- Assumption: three coils on DC-05 Drop target bank (side-by-side); bench test confirms.
- Device-to-bank allocation is a first allocation, except the three DC-04 Flipper assembly coils: one per bank (DC-04C on F1, DC-04B on F2, DC-04A on F3), so no fuse carries more than one flipper hold current (0.668 A bench, 42 % of T1.6A). Session 2026-12-27. The F1 to F3 rating is provisional. Simultaneous coil firing is evaluated in the Power budget (single-ball 3 coils 13.5 A; multiball 4 coils 18 A, the design worst case).
- Pin data is from the CobraPin v2.01 design files and mapping document; not checked against a physical board. Wiring is not bench tested.
- C13, C14, C15 (inputs 17–19 on both processor boards; onboard LED and 32.768 kHz crystal pins) are untested as inputs here: DP-12, DP-20L, DP-20R, DB-01, DB-03 and DB-04 use them.
- A13 and A14 are set by the OPP configuration but left unwired. ST-Link use with the processor boards fitted to CobraPin is not verified.
- OPP firmware version 3.0.0.1 compatibility with CobraPin is not verified.
- LED data from J11 and J12 may be driven while the LED 5 V supply is off (each on-board level translator is powered from its processor board's USB 5 V); not evaluated.

## Power budget

Supply sizing is set by the average rail current plus margin; the CobraPin 2 x 10,000 uF bulk capacitors and the DP-29 24 V coil supply share the brief coil fire pulse, so the supply is not sized to the full peak. Coil current is a coil-only upper bound from the JF-1039B DC resistance (5.2 to 5.4 ohm), cross-checked by a direct-to-supply measurement of 1.5 A at 8 V (one coil, no driver in circuit; drop-target single-blade solenoid test). At 24 V that is 24 / 5.3 ohm = about 4.5 A per coil. The actual in-circuit fire current is lower: the series MOSFET RDS(on), the CobraPin surge thermistor TH1 (near 1.5 ohm cold at the start of a pulse) and the wiring add series resistance. The through-driver one-coil current measured on the bench (MOSFET driver, no TH1) is 4.247 A; see the Bench columns.

### 5 V rail (DP-30 5 V supply)

| Device | Type | Qty | Unit (Est) | Unit (Bench) | Subtotal A (Est) | Subtotal A (Bench) | Basis |
|---|---|---|---|---|---|---|---|
| DP-31 to DP-41 Lights (WS2812B) | LED | 103 | 60 mA | — | 6.18 | — | 60 mA per pixel full-white design value |
| DC-05 / DC-06 / DC-07 Drop-target Hall (US5781) | Hall sensor | 12 | 9 mA | — | 0.108 | — | Allegro ICC max at VCC 8 V |
| DC-05 / DC-06 / DC-07 Hall board indicator LED | Indicator | 3 | 7 mA | — | 0.021 | — | 330 ohm at about 4.3 V |
| DB-03 Ball trough IR emitters | Optical | 5 | 20 mA | — | 0.100 | — | 180 ohm series at 5 V |
| DB-03 Ball trough phototransistors | Optical | 5 | 1 mA | — | 0.005 | — | Receiver, negligible |
| DP-03 Spinner (ITR9606-F) | Optical | 1 | 20 mA | — | 0.020 | — | Slotted interrupter emitter |
| Leaf and button switch inputs (DP-01 Standup targets, DP-09 Flipper buttons, DP-12 Game setup/start button, DP-19 Standup target (single), DP-20 Programmable button, DP-24 Rebound switch, DP-04 Tilt sensor) | Logic-switch | — | 0 | — | 0.000 | — | Dry contacts, internal pull-up |
| DP-28A CobraPin controller board | Controller | 1 | 0 | — | 0.000 | — | Logic, MOSFET gate drive, NeoPixel level shifters on host USB 5 V, not DP-30 |
| DP-28B SweetLED expansion board | Controller | 1 | 0 | — | 0.000 | — | Processor and level shifting on host USB 5 V, not DP-30 |
| 5 V total | | | | | 6.43 | — | Full-white worst case; controller boards draw from host USB, not DP-30 |

### 24 V rail (DP-29 24 V coil supply) — continuous

| Device | Type | Qty | Unit (Est) | Unit (Bench) | Subtotal A (Est) | Subtotal A (Bench) | Basis |
|---|---|---|---|---|---|---|---|
| DB-01 Scoop/hole, DB-04 Shooter lane ball-present sensor, DP-18 Rollover sensor (GoHz M12) | Inductive sensor | 9 | 15 mA | — | 0.135 | — | Typical M12 inductive; no datasheet, low confidence |
| DP-28A CobraPin controller board | Controller | 1 | 2.2 mA | — | 0.002 | — | Bank indicator LEDs, 3 x 33 kohm; MOSFET and TH1 losses are in-line with coil current, not separate |
| DP-28B SweetLED expansion board | Controller | 1 | 0 | — | 0.000 | — | No coil banks; no 24 V load |
| 24 V continuous total | | | | | 0.137 | — | Sensors plus controller board bank LEDs |

### 24 V rail — coils (JF-1039B)

| Device | Type | Qty | Fire A/coil (Est) | Fire A/coil (Bench) | Hold A/coil avg (Est) | Hold A/coil avg (Bench) | Basis |
|---|---|---|---|---|---|---|---|
| DC-04 Flipper assembly (L / R / upper-L) | Coil | 3 | 4.5 | 4.247 | 0.9 | 0.67 | 24 V / 5.3 ohm; hold 20% duty |
| DC-01 Pop bumpers | Coil | 3 | 4.5 | 4.247 | — | — | Pulse fire only |
| DC-02 Slingshots | Coil | 2 | 4.5 | 4.247 | — | — | Pulse fire only |
| DC-03 Outlane save gate/deflector | Coil | 2 | 4.5 | 4.247 | — | — | Pulse fire only |
| DC-05 Drop target bank (side-by-side), DC-06 Drop target (single), DC-07 Drop target 4-blade (inline) | Coil | 6 | 4.5 | 4.247 | — | — | Pulse fire only |
| DB-01 Scoop/hole, DB-03 Ball trough | Coil | 2 | 4.5 | 4.247 | — | — | Pulse fire only |

Bench values: one JF-1039B with its return spring on the test driver at 24 V; hold is at hold step 3 (18.75 %), no mechanism ([solenoid current and PWM test](system_common_components/tests/test_solenoid_current.md)).

### 24 V rail — peak and average

| Case | 24 V current (Est) | 24 V current (Bench) | Basis |
|---|---|---|---|
| Simultaneous fire, single-ball (peak), cap-buffered | 13.5 A | 12.74 A | 3 coils at 4.5 A: both flipper buttons (left fires DC-04A upper-left + DC-04B lower-left, right fires DC-04C lower-right). A 4th coincident fire is improbable in single-ball play: upper-left flipper DC-04A to the nearest pop bumper is about 250 mm (device_registry.svg, CAD controls), beyond the ball reach of 70 to 175 mm in the 30 to 40 ms flipper fire window; slingshots are off the upper-flipper shot path. |
| Simultaneous fire, multiball 4-ball option (peak), cap-buffered; **design worst case** | 18 A | 16.99 A | 4 coils at 4.5 A: the 3 flipper coils plus one ball striking a coil device (pop bumper) in the same window. A second ball-struck coil device inside the same 30 to 40 ms window is negligible-probability, so 4 coils is the multiball design worst case. Left button, right button and a pop bumper together: 2 coils on CobraPin F1 (DC-04C, DC-01), 1 on F2 (DC-04B) and 1 on F3 (DC-04A). The current is calculated as 4 times the estimated 4.5 A; 4 times the measured 4.247 A is 16.99 A ([solenoid current and PWM test](system_common_components/tests/test_solenoid_current.md)). |
| Gameplay average (supply sizing) | 3 to 5 A | 2.00 A with 3 flipper coils holding (sensors and intermittent pulse fire not measured) | Sensors 0.135 A, up to 3 flippers held (2.7 A), plus intermittent pulse fire |

### Rail summary

| Rail | Continuous A (Est) | Coil avg A (Est) | Total avg A (Est) | Peak A (Est) | Supply | Rated A | Load (avg) |
|---|---|---|---|---|---|---|---|
| 5 V | 6.43 | — | 6.43 | 6.43 | DP-30 5 V | 10 | 64% |
| 24 V | 0.137 | 3 to 5 | 3 to 5 | Est 13.5 single-ball / 18 multiball, design worst case (cap-buffered); Bench 12.74 / 16.99 | DP-29 24 V | 15 | 20 to 33% |

Both supplies have margin: 5 V at 6.43 A of 10 A, and 24 V average 3 to 5 A of 15 A (about 70 to 120 W of 360 W). The 24 V peak is shared by the CobraPin bulk capacitors and the supply.

### Separately powered (not on DP-29 or DP-30)

| Device | Source |
|---|---|
| DP-25 Display monitor | Own AC brick into cabinet outlet A, switched by DP-13 Master power switch |
| DP-26 Speakers | Own / amplifier AC into cabinet outlet B, switched by DP-13 Master power switch |
| DP-27 Host computer | OEM 12 V / 3 A wall-wart into cabinet outlet A, switched by DP-13 Master power switch |
| DP-42 USB hub | Own AC brick into cabinet outlet B, switched by DP-13 Master power switch |
| DP-28A CobraPin controller board (2 Blue Pill processors) | USB 5 V from host (logic); also listed on the 24 V and 5 V tables above |
| DP-28B SweetLED expansion board (processor) | USB 5 V from host (logic); also listed on the 24 V and 5 V tables above |
| DP-13 Master power switch | Mains; no load current |

All AC feeds above are switched by DP-13 Master power switch — one machine master energizes the whole machine (Machine Master, Electrical item 6). Bricks plug unmodified into two covered NEMA 5-15R duplex outlets inside the cabinet, fed from the switched AC blocks; the DP-29 24 V coil supply and DP-30 5 V supply are wired direct to their L, N and FG screw terminals. Connector detail is on the schematic parts table.

The DP-27 Host computer is shut down on-screen ("safe to power off") before DP-13 Master power switch is switched OFF, so host storage is never cut while running. Switching DP-13 Master power switch back ON restores AC from a de-energized machine and the host boots unaided; the BIOS setting and the power-cycle test that confirm this are in the DP-27 Host computer README.

### Controller board overhead and power-on inrush

DP-28A CobraPin controller and DP-28B SweetLED expansion appear as line items on the 5 V, 24 V continuous and separately-powered tables above. This section covers the loss and transient mechanisms behind those rows.

| Board element | Note |
|---|---|
| MOSFET conduction loss | Series loss within the coil current, about I-squared times RDS(on): about 0.45 W per coil output at the 4.5 A coil-only upper bound (IRLZ44N RDS(on) about 0.022 ohm, about 0.1 V drop); in-circuit current and loss are lower. Not an added supply draw; heat sinking is thermal margin for continuous, stuck-on and PWM-switching conditions |
| Bulk capacitors (2 x 10,000 uF) | Energy storage, not a steady draw; see inrush below. They share the coil fire peaks with the supply (the cap-buffered peak rows) |
| On-board flyback diodes | Conduct only at coil turn-off; no steady draw |
| Light group 3 LEDs (DP-28B SweetLED NeoPixel output) | 5 V lighting rail, included in the 103-LED total; SweetLED J7 carries data and ground only, LED chain power is supplied separately |

Power-on inrush: charging the 20,000 uF bulk capacitance through the CobraPin surge thermistor TH1 (1.5 ohm) draws about 16 A at 24 V for about 0.1 to 0.15 s, decaying as the capacitors charge. This is a transient, not a steady load, and sets the DP-29 24 V coil supply constant-current (recover-automatically) requirement.
