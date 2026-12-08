# Test Card — Solenoid Current Test (JF-1039B Bench Rig)

**Revision:** 20261208-01

**Supersedes:** test_solenoid_heating.md 20261207-01 (renamed; temperature testing removed)

## Header

| Field | Value |
|---|---|
| Test ID / name | Solenoid current test |
| Device ID and name | DC-04 Flipper assembly; DC-05 Drop target bank (side-by-side); DC-06 Drop target (single); DC-07 Drop target 4-blade (inline); DC-02 Slingshots; DC-01 Pop bumpers; DC-03 Outlane save gate/deflector; DB-01 Scoop/hole; DB-03 Ball trough |
| Date | 2026-12-08 |
| Tester | Scott |
| Status | Planned. Rig not built; firmware not written. No results recorded |
| Data log | [test_data_log_20261208-01.xlsx](test_data_log_20261208-01.xlsx) — Setup tab + one tab per configuration |
| Step 0 | Upload this test's firmware before every run ([USB bootloader card](test_bluepill_usb_bootloader.md), USB upload procedure) |

## Objectives

| # | Objective |
|---|---|
| 1 | Select the slow-blow bank fuse for safe operation: a blown fuse prevents a fire hazard on any stuck-on coil while passing all normal game actions |
| 2 | Determine the PWM parameters (minimum to maximum) for reliable solenoid operation across all pertinent game actions |
| 3 | Verify the solenoid current for worst-case game play is compatible with MPF, OPP and the CobraPin (DP-28A) controller board |

Solenoid current is the single measured operational parameter. Temperature is not measured (prior decision); see the flipper-hold note for the one qualitative check retained.

## Test Setup

One perf-board copy of the CobraPin v2.01 coil channel is built with **three** solenoid driver boards plus the +24 V power board (daisy-chain jumpers add coils). All firing runs through firmware (no hardware autofire), as in the final machine. The rig uses **bare bench solenoids** (no device mechanism); current is read for 1, 2 and 3 solenoids fired together.

### Metering

| Meter | Placement | Reads | Limit |
|---|---|---|---|
| Klein CL800 | Clamped around the main +24 V feed (test jumper stays fitted) | Total current, 1/2/3 coils | 60 A DC range, ±(2% + 8 digits); 3 samples/s — does not capture the 50 ms pulse peak |
| Fluke 177 | In series in one coil lead (JT1) | One solenoid's current | 10 A continuous; 20 A for 30 s max |

The 3-coil total (about 13.6 A calculated) exceeds the Fluke 10 A input, so totals are read with the CL800 clamp and per-solenoid values with the Fluke.

### Supplies

| Config | Supply |
|---|---|
| 1 solenoid | Owned bench supply, 30 V / 5 A max |
| 2 and 3 solenoids | Owned 24 V / 15 A supply |

### Rig summary

| Item | Value |
|---|---|
| Build | +24 V power board + three solenoid driver boards (copies of one CobraPin v2.01 coil channel); daisy-chained |
| Power path | +V, coil, drain, source and ground runs are 18 AWG or perf-board traces sized for 4.5 A per channel |
| Controller | Blue Pill STM32F103C8T6 (USB-C board), powered from USB; custom test firmware |
| Driver | IRLZ44NPbF (TO-220), one per channel; 100 Ω gate series, 10 kΩ gate pulldown, 1 kΩ + LED on the GPIO side, 100 kΩ gate-to-source |
| Flyback | 1N4007 per channel, anode at the drain, cathode (band) at +V |
| Solenoid | JF-1039B, 5.2–5.4 Ω bench resistance (no manufacturer datasheet); plunger return spring and C-clip removed (default drop-target configuration; record configuration per run) |
| Fuse | 5×20 mm slow-blow, Littelfuse 218 series; candidate 1.25 A (see Fuse selection) |

Rig drawing and schematic: [`draft_solenoid_rig_interconnect.png`](draft_solenoid_rig_interconnect.png), [`solenoid_heating_rig_schematic.svg`](solenoid_heating_rig_schematic.svg) (rig circuit; filename retained from the prior revision).

### OPP hold pattern (replicated by the test firmware)

Source: openpinballproject/opp commit c639757, `Stm32Workbench/OppGen3/Src/Common/digital.c` (`PWM_MASK`, entry 2 × step − 1); version constant 3.0.0.1. The pattern repeats every 16 ms as 32 slots of 0.5 ms; the on slots are spread through the 16 ms. Flipper hold uses step/16 (step 1–15); the drop-target pulse-power test uses step/32 (step 1–32). Source-to-image equivalence is not verified.

## Configurations and runs

Three configurations, one data tab each, three runs each (see the workbook).

| Config | Coils | Runs | Records |
|---|---|---|---|
| 1 — flipper (single solenoid) | 1 | Min hold PWM; nominal hold PWM; full-power fire | Hold current (start and at 60 s), fire current |
| 2 — two solenoids | 2 | Low PWM; mid PWM; full power | Total (CL800) and per-solenoid (Fluke) current |
| 3 — three solenoids | 3 | Low PWM; mid PWM; full power | Total (CL800) and per-solenoid current; Run 3 = worst case |

**Flipper hold (config 1):** neither MPF nor OPP imposes a maximum flipper-hold duration — the coil holds at its PWM hold power for as long as the button is active (ball trapping requires an indefinite hold). The hold is set to the minimum reliable PWM (lowest current). Because the fixed-voltage PWM drive is self-limiting (as the coil warms, resistance rises and current falls), the hold current settles to equilibrium and cannot run away. Each hold run is held **60 s** (≥ 5× an expected game-play trap); if the current stabilizes within the run, that value bounds indefinite hold. A qualitative heat check (physical touch and IR thermometer) is recorded; a formal thermal test is added only if the heat check looks questionable.

Note (bare solenoid): "holds" means the plunger stays seated, not a loaded flipper bat; the minimum hold here is a floor, and the true loaded-flipper minimum hold is confirmed with the flipper mechanism.

Config 1 Run 3 (full-power fire) is the single-coil worst-case current; it bounds the other single-coil devices (DC-02 Slingshots, DC-01 Pop bumpers, DC-03 Outlane save, DB-01 Scoop, DB-03 Ball trough) and sets the fuse trip basis.

## Fuse selection (objective 1)

Selected analytically from the measured currents and the **official Littelfuse 218 datasheet** (no fuse is destroyed):

| Side | Current | Source |
|---|---|---|
| Pass (must survive) | Worst-case simultaneous fire pulse | Config 3, Run 3 (3 coils) |
| Trip (must open) | One stuck-on coil, continuous | Config 1, Run 3 (single coil, ≈4.5 A) |

Official 218 nominal melting I²t (A²·s): 1.25 A = 12.65, 1.6 A = 23.35, 2 A = 14.45, 2.5 A = 23.25, 3.15 A = 38.15 (datasheet table is non-monotonic between 1.6 A and 2 A as published; voltage rating 250 VAC; no DC rating published). A time-lag fuse is guaranteed to open only at ≥ 210% of rating (120 s max) and guaranteed not to open below 150%.

**Candidate: 1.25 A.** It opens on one stuck coil (4.5 A = 362%) and passes three coils once the fire pulse or effective drive is bounded (3 coils fit under a 1.25 A fuse at ≤ ~30 ms fire pulse, or at ≤ ~22 V effective at 50 ms, using a 20% life-derate against the official I²t). The final rating is confirmed against the measured Config 3 pass current and Config 1 trip current.

**Tasks (recorded in this card):**

1. From Config 3 Run 3, record the worst-case total current and the fire pulse width; compute the per-event I²t.
2. From Config 1 Run 3, record the single-coil stuck current (trip basis).
3. Select the slow-blow rating that passes task 1 (≤ 20% of the official melting I²t per event) and opens on task 2 (≥ 210% of rating). Record the selected rating and part number.
4. If no single rating meets both, the design falls back to rail-current detection or a firmware max-on timer (Electrical Master, D44).

## Test firmware requirements

| Function | Requirement |
|---|---|
| Boot | All outputs off at reset and boot |
| fire | Fire 1, 2 or 3 selected outputs together at the set PWM step for fire_ms (1–255) |
| hold | After fire, hold at the set step for hold_ms (config 1: up to 60 s) |
| read | Same pattern and step for read_ms (default 1000, max 2000) so the current can be read |
| stop | All outputs off immediately |
| Guards | Output off at reset and boot; minimum refire interval; hold step capped at step_max; independent watchdog (IWDG) |

Settings over USB serial: coils (1/2/3), PWM step, fire_ms, hold_ms, read_ms, rate, count, refire_ms.

## Deviations from the final design

| Item | Rig | Final design | Reason |
|---|---|---|---|
| Build | Perf-board copy of three channels | CobraPin v2.01 board | Rig driver choice (Scott) |
| MOSFET | IRLZ44NPbF, TO-220 | LSGG10R085W3, TO-252 | No manufacturer datasheet for the CobraPin MOSFET |
| Diode | 1N4007, through-hole | 1 A 1000 V SOD-123 | Through-hole package |
| Firmware | Custom test firmware | OPP 3.0.0.1 | Test firmware choice |
| Hold pattern | Copied from the OPP source; output timing not measured | Generated by OPP | Source-to-image equivalence not verified |
| Load | Bare bench solenoid | Device mechanism (flipper lever, drop-target lifter, kicker, eject) | Current depends on the coil's electrical drive; mechanical load is not on the rig |
| Fuse | 1.25 A candidate on the rig supply | CobraPin bank fuse F1–F3, 5×20 mm slow-blow (10 A max) | Rating set by this test |
| Grounds | Star at the power-board ground | Machine single star ground | Single-supply rig |

Not deviations (mirror the CobraPin channel): low-side N-channel MOSFET; gate network (GPIO → 100 Ω → gate; 10 kΩ pulldown and 1 kΩ + LED on the GPIO side); flyback with anode at the coil output and cathode at the coil supply; coil between the output and the supply; firmware-fired.

## Test Results

Record in [test_data_log_20261208-01.xlsx](test_data_log_20261208-01.xlsx). Tables below mirror the workbook.

### Config 1 — 1 solenoid (flipper)

| Run | PWM step | Duty % | Supply V | Current @ start (A) | Current @ 60 s (A) | Held full 60 s? | Heat (touch / IR) | Notes |
|---|---|---|---|---|---|---|---|---|
| 1 Min hold | | | | | | | | |
| 2 Nominal hold | | | | | | | | |
| 3 Full-power fire | | | | — | — | — | | worst-case single-coil current |

### Config 2 — 2 solenoids

| Run | PWM step | Duty % | Supply V | Total current (A) | Per-solenoid current (A) | Notes |
|---|---|---|---|---|---|---|
| 1 Low PWM | | | | | | |
| 2 Mid PWM | | | | | | |
| 3 Full power | | | | | | |

### Config 3 — 3 solenoids

| Run | PWM step | Duty % | Supply V | Total current (A) | Per-solenoid current (A) | Notes |
|---|---|---|---|---|---|---|
| 1 Low PWM | | | | | | |
| 2 Mid PWM | | | | | | |
| 3 Full power | | | | | | worst case → objective 3 |

## Supersedes

- test_solenoid_heating.md 20261207-01 (renamed to test_solenoid_current.md; all temperature tests removed; restructured to three current-only configurations; fuse-selection tasks added).
