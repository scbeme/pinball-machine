# Pinball Session Notes

**Revision:** pinball_session_notes_20261129-01
**Date:** 2026-11-29

## 1. Open Items

| ID | Deliverable | Owner | Status | Blocked by |
|---|---|---|---|---|
| OI-01 | Move DC-07 Drop target 4-blade (inline) Hall perf board fire LED downstream of D1 | Scott | Open | — |
| OI-03 | Submit the SweetLED expansion board documentation request on the Pinside forum, 2026-12-02 | Scott | Open | — |
| OI-04 | Check coil bank current against the 10 A maximum bank fuse before any 24 V multi-coil test (banks A, B and C: worst cases about 13.6 A, calculated) | Claude | Open | — |
| OI-05 | Bench check that one flipper button fires two coils: DP-09L Flipper button L to DC-04A Flipper upper-L and DC-04B Flipper lower-L | Scott | Open | — |
| OI-06 | Bench test CobraPin J11 LED data on 2 LEDs with a 5.0 V supply; define the USB and 5 V power-on order | Scott | Open | — |
| OI-07 | Bench check inputs C13, C14 and C15 on both processor boards (board 1: DB-04 Shooter lane sensor, DB-03 Ball trough, DB-01 Scoop/hole; board 0: DP-12 Game setup/start button, DP-20 Programmable button L and R) | Scott | Open | — |
| OI-08 | Update the solenoid heating test rig and test card for CobraPin, including the 62.5 Hz flipper hold (rig uses 5 kHz), before building | Claude | Open | — |
| OI-09 | Define the 24 V rail-current stuck-on detect that opens K1; until it is built, nothing documented protects against a shorted coil MOSFET | Claude | Open | — |

## 2. Session scope

Change the controller board to the CobraPin Pinball Controller and carry the change through the system documents, drawings, device documents, workflow rules and README.

## 3. Decisions (salient design changes)

| ID | Tag | Decision |
|---|---|---|
| D37 | Controller board | DP-28A CobraPin Pinball Controller with DP-28B expansion board (preferred: CobraPin SweetLED; backup: CobraPin Satellite if SweetLED documentation is not received). Supersedes D16, D23, D24, D26, D29 to D36 and the driver part of D25 (the US5781 Hall sensor and solenoid are kept). Keeps the D32 18 AWG rule. Coil driver boards retired; the UF4007 diode and 120 Ω gate guard questions are closed. |
| D38 | Safety, fusing, grounds | Amends D15, D17 and D18: K1 coil-rail cutoff driven from CobraPin J15 (output 1-0-1); CobraPin bank fuses F1 to F3 replace F1 to F7; sensor fuse renamed F_SENS; CobraPin board ground is the star point; jumper JP9 open; external bulk capacitor removed; bleeder across J9; on-board flyback diodes with the supply (HV) pin wire mandatory; 24 V rail-current stuck-on detect TBD. |
| D39 | Flippers | Flipper hold PWM period fixed at 16 ms (62.5 Hz); TO-220 removed from the DC-04 Flipper assembly driver requirement. |
| D40 | I/O | Each slingshot's two leaf switches are wired in parallel to one board 0 input (0-0-10, 0-0-24); DP-18D Rollover, L outlane on 0-0-11 and DP-18G Rollover, R outlane on 0-0-25; DC-03 Outlane save runs as an MPF kickback; pins A13 and A14 unwired. |
| D41 | Lights | Light groups 1 and 2 on CobraPin J11 and J12 with the on-board level translator; 74AHCT125N removed from those groups (purchased parts are bench spares); light group 3 on the expansion board, TBD. |

## 4. Work done

| Item | PR / Release |
|---|---|
| System documents and drawings, system common components, OPP and MPF software READMEs updated for CobraPin; coil driver board specification removed | PR #65 · v2026.11.29.1 |
| Device documents updated: controllers and power, drop targets, flippers, slingshots, lights, ball handling, ball path sensing | PR #65 · v2026.11.29.1 |
| Drop target coil board drawing and DC-06 Drop target (single) coil driver board layouts removed | PR #65 · v2026.11.29.1 |
| Workflow rules and root README updated; DP-28 board photo renamed to `interim_bluepill_actual.png` | PR #65 · v2026.11.29.1 |
| Dashboard status: DC-06 board layout to Not Started; DC-06 schematic, DC-02, DC-03 and DC-04 control logic to In Progress | PR #65 · v2026.11.29.1 |
| Leftover-term search: no retired coil driver content in design documents or drawings; test cards left unchanged | — |
| OI-02 removed as obsolete (DC-06 coil driver perf board retired) | — |

## 5. Limits and deferred items

| Item | Detail |
|---|---|
| Hardware | CobraPin board and wiring are not bench tested; pin data is from the CobraPin v2.01 design files |
| Coil MOSFET (LSGG10R085W3) | No manufacturer datasheet found; RDS(on) at 4.5 V and 3.3 V gate not verified |
| OPP firmware | Version 3.0.0.1 compatibility, maximum on-time, watchdog and K1 opening, internal pull-up setting and the 62.5 Hz flipper hold not verified |
| Firing rules | One switch firing two coils, parallel slingshot switches and the outlane kickback rule not verified |
| Coil bank current (OI-04) | Calculated, assuming JF-1039B solenoids: bank A DC-04A + DC-04C about 9.1 A, plus one DC-01 Pop bumper about 13.6 A; bank B DC-04B + DC-02A + DC-02B about 13.6 A; bank C DC-05 about 13.6 A, DC-07 about 9.1 A, DC-06 about 4.5 A |
| Stored charge and K1 | Bleeder value and discharge time TBD; K1 rating and its USB-powered J15 drive not verified |
| LED data | J11 and J12 data into unpowered LEDs not evaluated; J11 and J12 connector rating not verified; level translator part and footprint labels do not match in the design files |
| Programming | ST-Link use with the processor boards fitted to CobraPin not verified |
| Expansion board | SweetLED documentation not received; expansion pins, power and light group 3 output TBD |
| Test cards | The solenoid heating card and rig drawing still show the earlier controller pins (OI-08); other test cards unchanged |
| Commit trailers | Commits 3ef0a03 and d059dd7 lack `Revision:` trailers; PR #65 lists every document and revision ID |
| Perf board limits in session notes 20261128-01 | No longer applicable to the retired coil driver boards |

## 6. Next session

Open items in section 1. OI-03 is dated 2026-12-02.
