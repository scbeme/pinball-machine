# Electrical Master

**Revision:** 20261211-01 · **Date:** 2026-12-11

## Block diagram

![System electrical block diagram](drawings/draft_electrical_block_diagram.svg)

## Schematic

![System electrical schematic](drawings/draft_system_electrical_schematic.svg)

First draft. Supplies, coil-rail protection, controller boards, grounds and device blocks. Safety layers (Mains, Tier 1 to Tier 3) are marked on the drawing. Coil and input pin numbers are not drawn; see [I/O map](#io-map). The controller board circuit is the CobraPin open-source design: [github.com/cobra18t/CobraPin](https://github.com/cobra18t/CobraPin), design files v2.01. The design files are not stored in this repository.

## Safety architecture

Industry-standard, defense-in-depth electrical safety (requirement C-03). Protection is organized in three tiers by scope, below an AC-mains tier. Each tier is independent, and the default state on any loss of control or power is **coils OFF**.

| Tier | Scope | Protection |
|---|---|---|
| Mains | Whole machine | Fused + switched AC inlet (F_AC, DP-13 Master power switch), chassis earth bond, GFCI (portable use) |
| Tier 1 | Coil rail (all 18 coils) | F_MAIN ahead of the CobraPin coil power input J9; bleeder P-04 across J9 +24 V and GND |
| Tier 2 | One circuit / feed | CobraPin bank fuses F1–F3, sensor fuse F_SENS and the 5 V rail fuses — clear a hard short and isolate one branch; bank fuses also clear a stuck-on coil (rating TBD; not verified) |
| Tier 3 | One device | Fail-safe default: each CobraPin gate pulldown holds its MOSFET OFF on loss of signal; flyback diode per coil output; switch inputs protected by a resettable fuse and a 3.3 V clamp; LEDs de-energize with 5 V loss; single star ground |

**Stuck coil or shorted driver (≈4.5 A):** cleared by the CobraPin bank fuse, rated to open on one stuck-on coil and to pass normal fire pulses; rating TBD, not verified. Rail-current detection is added only if no bank fuse rating meets both conditions. **Hard shorts (tens of A):** cleared by the bank fuses. One open bank fuse disables every coil on that bank. No per-coil fuses are used. All firing runs through board firmware (no hardware autofire; Machine Master, Electrical).

**Surge limiter:** CobraPin thermistor TH1 (NTC, 1.5 Ω at 25 °C) is in series with J9 and limits switch-on current. Its resistance falls as it heats. Jumper JP9, which bypasses it, is left open. It is not a safety layer.

**Bulk filter:** the CobraPin 2 × 10,000 µF capacitors are the 24 V bulk filter; there is no external capacitor bank.

**Open safety items**

| Item | Status |
|---|---|
| Bank fuse: stuck-on coil opening time and coil temperature; normal fire pulse survival | Not verified |
| Bank fuse part with a DC voltage rating | Not selected (the Littelfuse 218 series datasheet lists no DC rating) |
| Coil left on at hold level (below fuse opening current) | No verified protection; firmware max-on timer TBD |
| Stored charge | CobraPin carries 2 × 10,000 µF on the 24 V coil rail, charged after the supply is switched off. The on-board path (three 33 kΩ bank indicators) takes several minutes (estimate). The bleeder is required across J9 +24 V and GND; value and discharge time TBD |
| Coil output state on firmware hang or host loss | Not verified for OPP firmware |

### Circuit fuse table

One fused feed per circuit. Ratings are set during the power-supply and coil-coordination design tasks (bench thermal-withstand, test DC-06) and are left blank until defined. CobraPin bank fuses are 5 × 20 mm slow-blow, 10 A maximum (CobraPin documentation).

| Fuse | Tier | Circuit / feed | Coils | Rating |
|---|---|---|---|---|
| F_AC | Mains | AC mains input (P-01) | — | TBD |
| F_MAIN | 1 | 24 V coil rail, ahead of CobraPin J9 | — | TBD |
| CobraPin F1 | 2 | Bank A (J6): DC-04A, DC-04C, DC-01A–C, DB-01, DB-03 eject | 7 | TBD |
| CobraPin F2 | 2 | Bank B (J7): DC-04B, DC-02A–B, DC-03A–B | 5 | TBD |
| CobraPin F3 | 2 | Bank C (J8): DC-05 (3), DC-07 (2), DC-06 (1) | 6 | TBD |
| CobraPin F4 | 2 | CobraPin NeoPixel 5 V input J10 to J11, J12, J14 | — | TBD |
| F_SENS | 2 | 24 V inductive sensors x10 (DP-18 x7, DB-01, DB-03, DB-04) | — | TBD |
| F_5V_LOGIC | 2 | 5 V logic rail (Hall boards, switch inputs) | — | TBD |
| F_5V_LED | 2 | 5 V lighting rail (WS2812B addressable LEDs, ~103) | — | TBD |

Coils on CobraPin F1–F3 total 18 (power-budget counts; the DC-05 and DC-07 coil counts are confirmed by bench test). F_SENS carries no coils; the F_SENS sensor feed is separate from the coil rail. Fuse designators F1–F4 are those on the CobraPin board.

## Grounding architecture

![System grounding architecture](drawings/draft_grounding_architecture.svg)

Single-point **star ground** at the CobraPin board ground, which is common to its power inputs and connector ground pins. The system bonds to earth at one point.

- **Coil current:** returns through the CobraPin coil outputs to board ground and through J9 to the 24 V supply. No separate coil-return or gate-return wires.
- **24 V coil wiring:** 18 AWG for drop-target pulse-fire coils (CobraPin coil connectors accept AWG 22–16). Not established for continuous-hold coils.
- **Switch and sensor returns:** to the ground pin (pin 5) of input connectors J1–J5, and the 24 V sensor supply return to the star.
- **LED 5 V return:** heavy (~6 A); routing to the star TBD.
- **Single earth bond:** CobraPin board ground bonds to chassis / mains protective earth (PE) at one point; GFCI protection depends on this bond.
- **Host ground:** the host PC is mains-earthed and connects to the processor boards over USB (P-07), so its USB ground ties board ground to the same earth reference. If a ground loop appears, add a USB isolator.

## Board architecture

All coil drivers are on the controller board. There are no per-device driver boards.

| ID | Board | Content |
|---|---|---|
| DP-28A | CobraPin Pinball Controller | Two plug-in STM32F103 (Blue Pill) processor boards, board 0 and board 1, OPP firmware; 24 MOSFET coil outputs in three fused banks (J6–J8), each with gate resistor, gate pulldown, indicator LED and flyback diode; 38 direct switch inputs (J1–J5); two NeoPixel outputs (J11, J12) with on-board level shifting; relay control output J15 (not used); coil power input J9 with surge limiter and capacitors |
| DP-28B | Expansion board | **CobraPin SweetLED board** (decision D83, session 2026-12-11; supersedes D75). Per Cobra Amusements: same processor and firmware as the other CobraPin boards, OPP number 252, a 60 V blocking diode on each input, J7 data and ground only (LED chain power supplied separately). Cobra shop listing: 30 direct inputs, NeoPixel output 256 RGB or 192 RGBW pixels. The ~103 WS2812 LEDs (DP-31–41) split over J11, J12 and DP-28B J7. **Backup:** CobraPin Satellite (23 inputs, 8 coil outputs, 1 NeoPixel output, own processor board and USB-C). **Pending (OI-03):** SweetLED pin numbers (marked on the silkscreen only; pinout requested from Cobra) and whether a processor board ships with it. Pins TBD |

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
| 9 | 0-0-8 | A0 | DC-04A Flipper upper-L |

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
| 1 | 1-0-1 | A8 | spare |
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
| 4 | 1-0-20 | A0 | spare |
| 5 | GND | — | ground |
| 6 | 1-0-19 | C15 | DB-01 Scoop sensor |
| 7 | 1-0-18 | C14 | spare (was DB-03 single sensor; trough is now 5 optical positions on DP-28B, OI-03) |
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
| DP-21 Exit button | DP-28B, pin TBD |
| DB-03 Ball trough optical ×5 (4 balls + 1 jam) | DP-28B, pins TBD (OI-03) |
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

Input and coil are on processor board 0.

| Input | Coil |
|---|---|
| DP-09L Flipper button L (switch 0-0-1) | DC-04A Flipper upper-L (coil 0-0-8), DC-04B Flipper lower-L (coil 0-0-1) |
| DP-09R Flipper button R (switch 0-0-2) | DC-04C Flipper lower-R (coil 0-0-9) |
| DC-02A-sw1, -sw2 in parallel (switch 0-0-10) | DC-02A Slingshot L (coil 0-0-2) |
| DC-02B-sw1, -sw2 in parallel (switch 0-0-24) | DC-02B Slingshot R (coil 0-0-3) |
| DC-01A, B, C switches (switches 0-0-3, 0-0-8, 0-0-9) | DC-01A, B, C Pop bumper (coils 0-0-10, 0-0-11, 0-0-12) |
| DP-18D Rollover, L outlane (switch 0-0-11) | DC-03A Outlane save L (coil 0-0-4) |
| DP-18G Rollover, R outlane (switch 0-0-25) | DC-03B Outlane save R (coil 0-0-5) |

### Spare pins

| Board | Spare inputs | Spare coil outputs |
|---|---|---|
| DP-28A board 0 | none | 0-0-6, 0-0-7, 0-0-15 (3) |
| DP-28A board 1 | 1-0-23, 1-0-20 (2) | 1-0-1 (1) |
| DP-28B | 15 (30 inputs less 15 assigned); pins TBD | — |

### Pin quantity assessment

Session 2026-12-11. Main-board counts are from the CobraPin v2.01 design files with A13 and A14 kept free on both processor boards. SweetLED counts are from the Cobra shop listing; its pin numbers are unverified.

| Resource | Required | DP-28A (main) | DP-28B (SweetLED) | Total available | Spare |
|---|---|---|---|---|---|
| Direct switch inputs | 48 (33 on main, 15 on expansion) | 36 | 30 | 66 | 18 (3 main, 15 expansion) |
| Coil outputs | 18 | 22 | 0 | 22 | 4 |
| NeoPixel pixels (103 required) | 103 | 2 chains J11, J12 | 1 chain J7 (256 RGB) | well above 103 | — |

Expansion inputs required (15): DP-01A–F (6), DP-19, DP-21, DB-03 optical ×5, DP-03, DP-04.

| Open point | Effect |
|---|---|
| SweetLED pin numbers unknown | Expansion pins cannot be assigned (OI-03) |
| Blue Pill included with SweetLED, and a third host USB port | Unknown; ask Cobra |
| Five main-board inputs on C13–C15 (DP-12, DP-20L, DP-20R, DB-01, DB-04) | 3.3 V-only pins shared with the 32 kHz crystal and LED; not tested as inputs |

### Not assigned

| Item | Reason |
|---|---|
| DP-28B pin numbers | Marked on the board silkscreen; not yet recorded. Pinout requested from Cobra Amusements (OI-03) |
| DP-03 Spinner | Everlight ITR9606-F slotted optical; DP-28B input; slot vs flag CAD check pending (OI-05) |
| DP-04 Tilt sensor | DIY plumb-bob (digital) input; no analog accelerometer (no analog wing type) |
| DB-02 Ball lock | Quantity 0–1 |
| DP-22 Volume control, DP-23 Monitor menu joystick | To host |
| DP-31 to DP-41 lights | LED chain index not assigned |

### Open notes

- Assumption: one switch per DC-01 Pop bumpers unit.
- Assumption: three coils on DC-05 Drop target bank (side-by-side); bench test confirms.
- Device-to-bank allocation is a first allocation; fuse ratings and simultaneous coil firing are not yet evaluated.
- Pin data is from the CobraPin v2.01 design files and mapping document; not checked against a physical board. Wiring is not bench tested.
- C13, C14, C15 (inputs 17–19 on both processor boards; onboard LED and 32.768 kHz crystal pins) are untested as inputs here: DP-12, DP-20L, DP-20R, DB-01, DB-03 and DB-04 use them.
- A13 and A14 are set by the OPP configuration but left unwired. ST-Link use with the processor boards fitted to CobraPin is not verified.
- OPP firmware version 3.0.0.1 compatibility with CobraPin is not verified.
- LED data from J11 and J12 may be driven while the LED 5 V supply is off (each on-board level translator is powered from its processor board's USB 5 V); not evaluated.
