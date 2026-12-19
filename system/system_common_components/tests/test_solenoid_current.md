# Test Card — Solenoid Current Test (JF-1039B Bench Rig)

**Revision:** 20261219-01

**Supersedes:** 20261218-01

## Header

| Field | Value |
|---|---|
| Test ID / name | Solenoid current test |
| Device ID and name | DC-04 Flipper assembly; DC-05 Drop target bank (side-by-side); DC-06 Drop target (single); DC-07 Drop target 4-blade (inline); DC-02 Slingshots; DC-01 Pop bumpers; DC-03 Outlane save gate/deflector; DB-01 Scoop/hole; DB-03 Ball trough |
| Date | 2026-12-08 |
| Tester | Scott |
| Status | Approved 2026-12-08 (Scott). Rig partly built: driver channel 1 built and verified 2026-12-19 (Driver channel verification, Parts 1 and 2 pass); channels 2 and 3 not built and no solenoid fitted. Firmware and host script written 2026-12-18 (compiled, replication gate passed, independently audited; not run on hardware). No results recorded. Firmware is a standalone file (approved 2026-12-18); the multi-module `mode` command proposed 2026-12-17 does not apply |
| Data log | [test_data_log.xlsx](test_data_log.xlsx) — Setup tab + one tab per configuration |
| Step 0 | Upload this test's firmware before every run ([USB bootloader card](test_bluepill_usb_bootloader.md), USB upload procedure). A run here means one test session. 24 V off during upload. If the board holds OPP, first reinstall the USB bootloader (bench tooling card) |

## Objectives

| # | Objective |
|---|---|
| 1 | Select the slow-blow bank fuse for safe operation and verify it by a destructive blow test: the fuse must open on a stuck-on coil before a fire hazard develops, while passing all normal game actions |
| 2 | Determine the PWM parameters (minimum to maximum) for reliable solenoid operation across all pertinent game actions |
| 3 | Verify the solenoid current for worst-case game play is compatible with MPF, OPP and the CobraPin (DP-28A) controller board |

Solenoid current is the single measured operational parameter. Temperature is not measured (prior decision); see the flipper-hold note for the one qualitative check retained.

## Test Setup

One perf-board copy of the CobraPin v2.01 coil channel is built with **three** solenoid driver boards plus the +24 V power board (daisy-chain jumpers add coils). All firing runs through firmware (no hardware autofire), as in the final machine. The rig uses **bare bench solenoids** (no device mechanism); current is read for 1, 2 and 3 solenoids fired together.

### Metering

| Meter | Placement | Reads | Limit |
|---|---|---|---|
| Klein CL800 | Clamped around the main +24 V feed (test jumper stays fitted) | Total current, 1/2/3 coils | 60 A DC range, ±(2% + 8 digits); 3 samples/s — does not capture the fire pulse peak |
| Fluke 177 | In series in one coil lead (JT1) | One solenoid's current | 10 A continuous; 20 A for 30 s max |

The 3-coil total (about 13.6 A calculated) exceeds the Fluke 10 A input, so totals are read with the CL800 clamp and per-solenoid values with the Fluke.

### Supplies

| Config | Supply |
|---|---|
| 1 solenoid | Owned bench supply, 30 V / 5 A max; set 24.0 V, current limit 5 A |
| 2 and 3 solenoids | Owned 24 V / 15 A supply |

### Rig summary

| Item | Value |
|---|---|
| Build | +24 V power board + three solenoid driver boards (copies of one CobraPin v2.01 coil channel); grounding and feeds per Power path |
| Power path | Solid tinned **pure-copper** bus/jumper wire (not solder-bridged pads, not CCA). +24 V is a shared rail, 18 AWG (16 AWG optional for margin). Each coil's +24 V feed and its GND* source return are 18 AWG; the GND* return is a **home-run from each coil to the GND* bus terminal (single-star ground)**, while +24 V may share the rail. The GNDREF (Blue Pill) rail carries logic only. (CobraPin reference: 2-layer, 1 oz assumed; +24 V distributed as a copper pour, per-coil traces 2.54 mm / 0.100″.) |
| Controller | Blue Pill STM32F103C8T6 (USB-C board), powered from USB; custom test firmware |
| Driver / flyback | Per the rig drawing (IRLZ44NPbF low-side MOSFET, gate network, and the D2 ‖ D4 flyback pair) |
| Solenoid | JF-1039B, 5.2–5.4 Ω bench resistance (no manufacturer datasheet); plunger return spring and C-clip removed (default drop-target configuration; record configuration per run) |
| Mounting | Solenoid vertical, plunger hanging below on a block at the start position. Gravity pulls the plunger out for the hold test and resets it after each shot. Record the plunger start gap (mm) in the Setup tab and keep it unchanged |
| Measuring fuse | 5×20 mm slow-blow, 10 / 6.3 / 4 A for 3 / 2 / 1 driver boards (protects the bench while reading) |
| Machine bank fuse | Rating TBD, determined from the solenoid firing data (see Fuse selection); candidate Littelfuse 218 series |

Rig drawing: [`test_solenoid_current_rig_interconnect.png`](test_solenoid_current_rig_interconnect.png) (rev 20261216). The drawing is the single source of truth for the circuit, parts, terminal net assignment, flyback, grounding and the inline +24 V ON-OFF switch. To add a coil, repeat the driver circuit to the right of the yellow dashed line. The Outputs table below controls the channel assignments.

### Driver channel verification (bench check before the Blue Pill connects)

Run on each solenoid driver channel as it is built, with the Blue Pill disconnected and no solenoid fitted. Catches a reversed MOSFET, a gate short and a missing pulldown before any firmware drives a gate. Probe the IRLZ44NPbF MOSFET legs directly: G is GATE, D is DRAIN (the coil-out node), S is SOURCE (the GND* node).

**Part 1 — unpowered pin check.** Both supplies off. Readings 2, 4 and 6 differ depending on whether the channel is joined to the +24 V power board, because the C2 (2200 µF) path and the GNDREF-to-GND* trace both run through it.

| # | Meter mode | Red probe | Black probe | Channel isolated | Channel joined to the power board |
|---|---|---|---|---|---|
| 1 | Diode | S | D | About 0.5 V, the MOSFET body diode | Same |
| 2 | Diode | D | S | OL | 2 to 2.5 V, drifting up as C2 charges |
| 3 | Diode | D | +24 V rail | 0.5 to 0.8 V, D2 ‖ D4 (UF4007 flyback pair) forward | Same |
| 4 | Diode | +24 V rail | D | OL | OL after a transient of about 2 s |
| 5 | Resistance | GPIO IN terminal | G | About 100 Ω, R7 gate series | Same |
| 6 | Resistance | G | D, then S | Both above 1 MΩ | G to D above 1 MΩ; G to S about 10 kΩ through R1 gate pulldown |
| 7 | Resistance | GPIO IN terminal | GNDREF rail | About 10 kΩ, R1 gate pulldown | Same |

Readings 1 and 2 reversed means DRAIN and SOURCE are swapped. Discharge C2 before and after: 1 kΩ across its terminals for 15 s, then confirm under 0.01 V. Residual charge blocks the diode-mode source and shows as a false OL on readings 2 and 4; dielectric absorption brings a little of it back after each discharge.

Single-star ground: with the channel joined, confirm under 0.5 Ω from S to that channel's own GND* screw on the power board 5-pin block, and that no two channels share a screw.

**Part 2 — powered check at 12 V.** A 1 kΩ 1/4 W resistor replaces the solenoid. Meter in DC volts throughout.

| Wire | From | To |
|---|---|---|
| 1 | CH1 + (bench supply, 12.0 V, current limit 100 mA) | Power board 5-pin block, "Pwr Supply +24V" screw |
| 2 | CH1 − | Power board 5-pin block, "Pwr Supply GND" screw |
| 3 | 1 kΩ, 1/4 W | Across that channel's two coil terminals, where the JF-1039B solenoid lands. Fluke 177 out of the loop |
| 4 | CH2 + (gate supply) through 180 Ω | That channel's GPIO IN terminal, the Blue Pill gate-out landing |
| 5 | CH2 − | GNDREF, either point on that net |

No wire between GNDREF and GND*; the power board trace provides that tie. The 180 Ω caps a slipped-lead short when the gate supply has no current limit, and costs about 0.4 V of gate drive.

| Step | CH1 | CH2 | Red probe | Black probe | Expected | Also |
|---|---|---|---|---|---|---|
| A1 | ON, inline +24 V switch closed | OFF | D | S | About 12 V | CH1 about 4 mA; fire LED D3 off |
| A2 | ON | OFF | G | S | Under 0.1 V | R1 gate pulldown holds the gate off with the rail live |
| B1 | ON | ON | D | S | Under 0.05 V | CH1 about 16 mA; fire LED D3 on |
| B2 | ON | ON | G | S | Above 4.0 V | Gate drive reaches the pin through R7 gate series |
| C | ON | OFF | D | S | About 12 V | CH1 about 4 mA; fire LED D3 off |

CH1 stays on from A1 through C; only CH2 is switched. The 4 mA baseline is the fuse-good LED D1 through R2 ‖ R9 (two 4.7 kΩ in parallel). Shut down in order: CH2 off, inline +24 V switch open, CH1 off, then discharge C2.

| Symptom | Cause |
|---|---|
| D to S about 0.6 V at A1 or C | DRAIN and SOURCE swapped |
| D to S stays at 12 V at B1 | Gate not reaching the GATE pin; recheck Part 1 reading 5 |
| D to S near 0 V at A1 | Gate floating or shorted high, or a DRAIN-to-SOURCE short; recheck Part 1 readings 1, 2 and 6 |
| CH1 above 50 mA at A1 | Short; power down |

**Results**

| Channel | Date | Part 1 | A1 | A2 | B1 | B2 | C | Verdict |
|---|---|---|---|---|---|---|---|---|
| 1 (PA8) | 2026-12-19 | All 7 readings pass | 12 V | 0 V | 0 V | 4.5 V | 12 V | Pass |
| 2 (PA9) | — | — | — | — | — | — | — | Channel not built |
| 3 (PA10) | — | — | — | — | — | — | — | Channel not built |

Channel 1 gate supply was 5 V through 180 Ω, so B2 read 4.5 V. Gate drive at the Blue Pill's 3.3 V is confirmed separately by build order step 2.

### OPP PWM pattern (replicated by the test firmware)

Source: openpinballproject/opp commit c639757, `Stm32Workbench/OppGen3/Src/Common/digital.c`, array `PWM_MASK[32]`; version constant 3.0.0.1. The pattern repeats every 16 ms as 32 slots of 0.5 ms; slot 0 is the least significant bit. Source-to-image equivalence is not verified. OPP is GPLv3; the firmware source cites the file and commit where it copies the table.

| Setting | Table entry | Duty |
|---|---|---|
| `fire_step` N (1–32) | N − 1 | N / 32 |
| `hold_step` N (1–8) | 2N − 1 | N / 16 |

## Configurations and runs

Three configurations, one data tab each, three recorded runs each. Config 1 also has two search tables (see the workbook).

| Config | Coils | Runs | Records |
|---|---|---|---|
| 1 — flipper (single solenoid) | 1 | Minimum fire step search; minimum hold step search; min hold; nominal hold; full-power fire | Hold current (start and at 60 s), fire current |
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

**Rating deferred.** The final bank-fuse rating is set once the solenoid firing data (Config 1 and Config 3) is in hand. Working estimate 1.25 A: opens on one stuck coil (4.5 A = 362%) and passes three coils once the fire pulse is bounded (≤ ~30 ms fire, 20% life-derate against the official I²t). Not finalized.

**Analytic tasks (recorded in this card):**

1. From Config 3 Run 3, record the worst-case total current; use a fire pulse width of 30 ms (`fire_ms`, not `read_ms`) and compute the per-event I²t.
2. From Config 1 Run 3, record the single-coil stuck current (trip basis).
3. Select the slow-blow rating that passes task 1 (≤ 20% of the official melting I²t per event) and opens on task 2 (≥ 210% of rating). Record the selected rating and part number.
4. If no single rating meets both, the design falls back to rail-current detection or a firmware max-on timer (Electrical Master, D44). This applies to the machine, not to this test firmware.

### Fuse blow verification (destructive)

Confirms with bench data that the selected rating actually opens on a stuck-on coil fault. A **cement (wirewound) power resistor** stands in for the coil so no solenoid is subjected to the fault — a stuck coil is a steady DC load (purely resistive), so the resistor reproduces the real fault current faithfully.

| Item | Value |
|---|---|
| Fuse under test | The selected machine bank fuse (5×20 mm slow-blow, Littelfuse 218), fitted in the F1 holder — not the measuring fuse |
| Fault load | Cement resistor ≈5.1 Ω, ≥100 W, heatsinked (≈4.6 A at 24 V, matches a stuck JF-1039B coil at 5.2 Ω) |
| Apply | Resistor from fused +24 V (downstream of the fuse) to GND*; energize with the inline +24 V ON-OFF switch at 24.0 V |
| Cutoff | Open the switch if the fuse has not blown in the safe time; that candidate then fails the trip requirement |
| Measure | Fault current (CL800); time-to-open; repeat on **3 fuses** for part-to-part spread |

| Side | Requirement |
|---|---|
| Trip (safety) | Each fuse opens at the stuck-coil current (~4.6 A) within the **safe time-to-open** |
| Survive | With the same rating, real worst-case normal duty (Config 3, 3-coil 30 ms pulses at max rate, sustained) does not open the fuse |

**Safe time-to-open:** specified once testing is complete (basis: how long a stuck JF-1039B coil at 24 V remains below a fire/damage risk). TBD.

## Firmware specification

![Firmware state machine](test_solenoid_current_state_machine.svg)

### Outputs

| Item | Value |
|---|---|
| Channels 1 / 2 / 3 | PA8 / PA9 / PA10, active high. `coils` = N drives channels 1 to N together |
| LED | Onboard PC13: on during Fire, Hold and Read; blinks (4 Hz) in the last 5 s of a hold |
| USB | CDC on PA11 (D−) / PA12 (D+); reserved by USB, not available as outputs |
| Input control | USB serial only; no switches. Blue Pill RESET button is the hardware abort |

### Settings

| Name | Range | After reset |
|---|---|---|
| `coils` | 1–3 | Must be set |
| `fire_step` | 1–32 | Must be set |
| `fire_ms` | 1–255 | Must be set |
| `hold_step` | 1–8 (step_max = 8) | Must be set if used |
| `hold_ms` | 0–60000 (0 = no hold; starts when `fire_ms` ends) | 0 |
| `read_ms` | 1–2000 | 1000 |
| `count` | 1–10 (repeats of fire + hold) | 1 |
| `refire_ms` | 1000–60000 | 1000 |

### Commands

| Command | Needs | Action |
|---|---|---|
| `set <name> <value>` | — | Change one setting |
| `show` / `ver` | — | Print settings / name, card revision, build date |
| `fire` | `coils`, `fire_step`, `fire_ms`; `hold_step` if `hold_ms` > 0 | Fire, then hold; repeat `count` times |
| `read fire` / `read hold` | `coils` and that step | Output that step for `read_ms` |
| Any character except CR or LF while busy | — | Stop: outputs off, repeats cancelled |

| Item | Rule |
|---|---|
| Line end | LF ends a command. CR and LF never stop an output |
| Bad input | Unknown command or out-of-range value: `ERR <reason>`, nothing changes |
| CDC port | Opening or closing the virtual COM port does not reset the board or clear settings (STM32Cube CDC has no 1200-baud auto-reset). Only RESET, watchdog or USB power loss clears settings |
| Replies | `OK`, `ERR <reason>`; `RUN <command> name=value ...` when an output starts; `DONE` or `STOPPED` when back in Idle (after cooldown) |
| Pins at boot | PA8, PA9, PA10 driven low before anything else |
| LED | PC13 is active low. A hold of 5 s or less blinks for the whole hold |
| Clock | 72 MHz sysclk from the 8 MHz HSE crystal; USB 48 MHz. USB CDC depends on this clock (same as the WS2812B rig) |
| PWM timing | 0.5 ms hardware timer interrupt, free-running. Outputs and time limits are handled in the interrupt |
| Watchdog | IWDG 100 ms, started after clock, USB CDC and timer init, refreshed by the main loop only while the timer is ticking. Serial printing must not block |
| Framework | STM32Cube HAL with the ST USB Device Library (CDC_ACM, virtual COM port) for the serial command interface; application at 0x08002000. Same framework, `bluepill_usb` env, bootloader, linker script and DFU upload as the WS2812B dome baseline rig ([USB bootloader card](test_bluepill_usb_bootloader.md)) — the same Blue Pill board. The WS2812B app used no USB device (SW1 + PC13 only); this app adds the ST CDC middleware, bootloader and env unchanged |
| Files | [`system/test_firmware/test_solenoid_current_main.c`](../../test_firmware/README.md), `system/test_firmware/test_solenoid_current_host.py` (test firmware home, github_workflow section 10). Standalone firmware: characterization only, no device functional test modules. No test-specific platformio.ini: build with the shared bench `test_bluepill_usb_bootloader_platformio.ini` (env `bluepill_usb`), as the WS2812B rig does |
| PlatformIO project on the Air | Shared bench project `pio-bluepill` (the WS2812B rig project). Copy `system/test_firmware/test_solenoid_current_main.c` to `src/main.c`, build/upload env `bluepill_usb`; bootloader, linker and DFU scripts as in the USB bootloader card |

### Build order

| Step | Pass before continuing |
|---|---|
| 0 Host tools | Python `pyserial` and `openpyxl` available on the Air |
| 0a Driver channels | Each built channel passes Driver channel verification, Parts 1 and 2, before the Blue Pill connects |
| 1 USB serial only | `ver` answers over USB-C (tester unplugs, plugs and presses RESET to load) |
| 2 Outputs, 24 V off, logic ground connected | Driver board LEDs follow `read fire`; stop and RESET turn them off |
| 3 All commands and host script | Every command and range check answers as above |

## Test procedure

Run by Claude Code on the MacBook Air in real time. The tester does the physical tasks.

| Prompt | Choices |
|---|---|
| Action done | Ready · Note · Stop |
| Fire search result | Seated · Not seated · Repeat · Note (typed `X` stops) |
| Hold search result | Held · Dropped · Repeat · Note (typed `X` stops) |
| Held 60 s | Yes · No · Note · Stop |
| Heat check | Normal · Questionable · Note · Stop |
| Voltage, current | Typed number, optional note after it |

- Claude sends an output only after "Ready" and sends all settings before each run. The host sends nothing while waiting for `DONE`.
- During a live output, stop with RESET or the supply switch.
- "Seated" = plunger fully retracted against its stop.
- Hold runs: read the meter at the start and while the LED blinks; enter both after the run.
- Claude Code shows the prompts. The host script handles serial, saves every command and reply to a log file, and writes the answers into a copy of the workbook, both under the repo working copy on the Air (actual path resolved at build time).
- "Repeat" fires the same settings again; a repeated search shot gets its own row. At a current prompt, `r` repeats the output before you enter the value.
- "Dropped" = the plunger falls before the LED goes off.
- Meter for Config 1: Fluke 177 in the coil lead.
- Workbook "PWM step" = `hold_step` on hold rows, otherwise `fire_step`; "Duty %" = step/16 or step/32 to match.

### Run map

All runs: supply 24.0 V, `count` 1, `refire_ms` 1000.

| Run (in order) | Settings | Command | Workbook |
|---|---|---|---|
| Minimum fire step search | `coils` 1, `fire_ms` 30, `hold_ms` 0 | `fire` | Tab 1, fire search table |
| Minimum hold step search | `coils` 1, `fire_step` 32, `fire_ms` 30, `hold_ms` 5000 | `fire` | Tab 1, hold search table |
| Config 1 min hold | As above, `hold_step` = minimum found, `hold_ms` 60000 | `fire` | Tab 1 row 1 |
| Config 1 nominal hold | As above, `hold_step` 3 | `fire` | Tab 1 row 2 |
| Config 1 full power | `coils` 1, `fire_step` 32, `read_ms` 2000 | `read fire` | Tab 1 row 3 |
| Config 2 / 3 low | `coils` 2 / 3, `fire_step` = minimum found, `read_ms` 2000 | `read fire` | Tab 2 / 3 row 1 |
| Config 2 / 3 mid | As low, `fire_step` = (low + 32) / 2, rounded up | `read fire` | Tab 2 / 3 row 2 |
| Config 2 / 3 full | As low, `fire_step` 32 | `read fire` | Tab 2 / 3 row 3 |

### Search rules

| Case | Fire step search | Hold step search |
|---|---|---|
| Start | 32, then down by 2 | 8, then down by 1 |
| First failure at step s | Test s + 1. Seated: confirm s + 1. Not seated: confirm s + 2 | Minimum = s + 1 |
| Confirm | 10 seated shots in total; any failure raises the step by 1 and restarts the count | The 60 s run; if it drops, raise by 1 and repeat |
| No failure | If 2 passes, test 1; confirm the lowest step that seated | Minimum = 1 |
| Stop and ask the tester | Fails at 32 | Drops at 8, or minimum above 3 (nominal hold) |

## Deviations from the final design

| Item | Rig | Final design | Reason |
|---|---|---|---|
| Programming | STM32duino USB DFU bootloader (`generic_boot20_pc13`, app at 0x08002000) | OPP bootloader + firmware | USB programming on the bench (Scott) |
| Build | Perf-board copy of three channels | CobraPin v2.01 board | Rig driver choice (Scott) |
| MOSFET | IRLZ44NPbF, TO-220 | LSGG10R085W3, TO-252 | No manufacturer datasheet for the CobraPin MOSFET |
| Diode | UF4007 ×2 in parallel (D2 ‖ D4), through-hole ultrafast | 1 A 1000 V SOD-123 | Through-hole package; paired for freewheel-current margin |
| Firmware | Custom test firmware | OPP 3.0.0.1 | Test firmware choice |
| PWM pattern | Copied from the OPP source; output timing not measured | Generated by OPP | Source-to-image equivalence not verified |
| Load | Bare bench solenoid (cement resistor for the fuse blow test) | Device mechanism (flipper lever, drop-target lifter, kicker, eject) | Current depends on the coil's electrical drive; a cement resistor emulates a stuck coil for the blow test so no solenoid is destroyed |
| Fuse | 10 / 6.3 / 4 A while measuring; machine rating TBD from firing data | CobraPin bank fuse F1–F3, 5×20 mm slow-blow (10 A max) | Rating set by this test |
| Grounds | Star at the power-board ground | Machine single star ground | Single-supply rig |

Not deviations (mirror the CobraPin channel; see the rig drawing): low-side N-channel MOSFET, 100 Ω gate series, 10 kΩ gate pulldown, 1 kΩ + LED indicator, flyback across the coil (anode at the coil output, cathode at the coil supply), coil between output and supply, firmware-fired.

## Test Results

Record in [test_data_log.xlsx](test_data_log.xlsx). Tables below mirror the workbook.

### Config 1 — 1 solenoid (flipper)

| Run | PWM step | Duty % | Supply V | Current @ start (A) | Current @ 60 s (A) | Hold duration (s) | Held full 60 s OK? | Heat check (touch / IR) | Notes | fire_step | fire_ms | hold_step | hold_ms | read_ms | count | refire_ms |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 Min hold |  |  |  |  |  | 60 |  |  |  |  |  |  |  |  |  |  |
| 2 Nominal hold |  |  |  |  |  | 60 |  |  |  |  |  |  |  |  |  |  |
| 3 Full-power fire |  |  |  |  | — | — | — |  | worst-case single-coil current |  |  |  |  |  |  |  |

**Minimum fire step search**

| Shot | fire_step | Duty % | fire_ms | Supply V | Seated? | Result at this step | Notes |
|---|---|---|---|---|---|---|---|
| 1 | | | | | | | |

**Minimum hold step search**

| Trial | hold_step | Duty % | hold_ms | Supply V | Held? | Result at this step | Notes |
|---|---|---|---|---|---|---|---|
| 1 | | | | | | | |

### Config 2 — 2 solenoids

| Run | PWM step | Duty % | Supply V | Total current - CL800 (A) | Per-solenoid current (A) | Notes | fire_step | fire_ms | hold_step | hold_ms | read_ms | count | refire_ms |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 Low PWM |  |  |  |  |  |  |  |  |  |  |  |  |  |
| 2 Mid PWM |  |  |  |  |  |  |  |  |  |  |  |  |  |
| 3 Full power |  |  |  |  |  |  |  |  |  |  |  |  |  |

### Config 3 — 3 solenoids

| Run | PWM step | Duty % | Supply V | Total current - CL800 (A) | Per-solenoid current (A) | Notes | fire_step | fire_ms | hold_step | hold_ms | read_ms | count | refire_ms |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 Low PWM |  |  |  |  |  |  |  |  |  |  |  |  |  |
| 2 Mid PWM |  |  |  |  |  |  |  |  |  |  |  |  |  |
| 3 Full power |  |  |  |  |  | worst case → objective 3 |  |  |  |  |  |  |  |

## Supersedes

- 20261218-01 (Driver channel verification section added, with the channel 1 results; build order step 0a; status updated).
- 20261216-01 (firmware files moved to `system/test_firmware/`; standalone characterization firmware confirmed, no multi-module `mode` command).
- 20261215-05 (rig drawing rev 20261215-01: R2 power-LED resistor replaced by R2 || R9, two 4.7 kΩ 1/4 W in parallel, so no 1/2 W part is needed).
- 20261208-02 (rig drawing updated to rev 20261209-04; rev 20261215 corrects the coil terminal wiring and labels the flyback diode D2: fuse corrected in series, flyback orientation, single-star GND* home-run grounding; Power-path wiring/gauge note added — pure-copper bus wire, 18 AWG, not CCA).
- 20261208-01.
- test_solenoid_heating.md 20261207-01 (renamed to test_solenoid_current.md; all temperature tests removed; restructured to three current-only configurations; fuse-selection tasks added).
