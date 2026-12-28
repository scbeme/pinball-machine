# Test Card — Solenoid Current and PWM Test (JF-1039B Bench Rig)

**Revision:** 20261228-01

**Supersedes:** 20261227-02

## Header

| Field | Value |
|---|---|
| Test ID / name | Solenoid current and PWM test |
| Device ID and name | DC-04 Flipper assembly; DC-05 Drop target bank (side-by-side); DC-06 Drop target (single); DC-07 Drop target 4-blade (inline); DC-02 Slingshots; DC-01 Pop bumpers; DC-03 Outlane save gate/deflector; DB-01 Scoop/hole; DB-03 Ball trough |
| Date | 2026-12-28 |
| Tester | Scott |
| Status | Test A and Test B run 2026-12-27; all pass/fail tests passed. Test C run 2026-12-28: pass, with one deviation (late hot reading). Driver channel verification passed 2026-12-21; build order steps 1 to 3 passed 2026-12-23 |
| Data log | [test_data_log.xlsx](test_data_log.xlsx): Setup tab and 1 Solenoid tab. The 2 Solenoids and 3 Solenoids tabs are not used |
| Step 0 | Upload this test's firmware before every test session ([USB bootloader card](test_bluepill_usb_bootloader.md), USB upload procedure), with the solenoid supply off |

## Objectives

| Test | Objective |
|---|---|
| A. Current | Full-on current of one JF-1039B solenoid at 24 V. Totals for more coils are calculated by multiplying |
| B. PWM settings | Minimum and optimum fire and hold steps that reliably seat and hold the plunger |
| C. Hold endurance | Steady-state coil temperature with one solenoid held at the optimum hold step at 24 V, and the time to reach it |

The fuse rating and blow test are in the [Coil bank fuse test](test_coil_bank_fuse.md), which uses the results of this card.

## Hardware setup

One solenoid on driver 1. Same wiring for Tests A, B and C; only the supply setting changes.

![Coil test rig wiring](test_solenoid_current_rig_interconnect.png)

### Equipment

| Item | Setting |
|---|---|
| Bench supply, Jesverty SPS-3010X, 30 V / 10 A | Test A and Test B: 24.0 V, limit 6 A. OCP function off. Supply voltage is read from the supply display |
| F1 measuring fuse | 4 A slow-blow, 5×20 mm (BOJACK kit, marked T4AL250V) |
| Fluke 177 | DC amps, 10 A input, in series with the coil. Test A uses MIN MAX (MAX) |
| Solenoid | One JF-1039B, plunger return spring and C-clip **fitted** (see Plunger return spring) |
| Blue Pill | STM32F103C8T6, powered by USB-C from the MacBook Air |

### Connections (make with the supply off and USB unplugged)

| # | From | To |
|---|---|---|
| 1 | Supply + through the inline ON-OFF switch | Power board, "Pwr Supply +24V" screw |
| 2 | Supply − | Power board, "Pwr Supply GND" screw |
| 3 | Driver 1, +24 V screw (bottom of the 3-position block) | Fluke 177, 10 A input |
| 4 | Fluke 177, COM | Solenoid lead 1 |
| 5 | Solenoid lead 2 | Driver 1, coil screw (middle of the 3-position block) |
| 6 | Blue Pill **A8** | Driver 1, GPIO IN screw |
| 7 | Blue Pill **G** | Power board, GNDREF screw |

| Leave as is | Leave disconnected |
|---|---|
| CL800 test loop jumper; GND* wire from each driver to the power board; Blue Pill A9 and A10 wires to drivers 2 and 3 | Solenoid positions on drivers 2 and 3; 5 V gate supply; 1 kΩ and 180 Ω resistors |

### Solenoid mounting

Vertical, plunger hanging below on a block at the start position. Plunger start gap 10 mm, unchanged with and without the spring.

### Plunger return spring

The return spring and C-clip are fitted. Without them the plunger stayed stuck in the retracted position after power was removed (driver off, supply about 0 A); a slight tap on the solenoid frame dropped it. With the spring it drops by itself. Residual magnetism is the likely cause (not confirmed). The fitted spring is also likely a closer match to the devices, which include return springs (match not verified).

### Power-up and power-down

| Step | Power up | Power down |
|---|---|---|
| 1 | Supply output off: set voltage and current limit | Inline switch OFF |
| 2 | Plug in USB-C, press RESET, upload firmware (step 0) | Supply output off |
| 3 | Inline switch ON, then supply output on | Wait until the D1 green LED is out |
| 4 | Check: D1 green LED on, driver 1 D3 LED off, solenoid off | Unplug USB-C |

**Stop at any time:** inline switch OFF, or Blue Pill RESET.

## Test A — Current (24 V)

| Step | Action | Record |
|---|---|---|
| A1 | Fluke 177 on DC amps, solenoid cold (not fired in the last 10 minutes) | — |
| A2 | Press MIN MAX on the Fluke 177, then full on for 1 s, once | Coil current (Fluke 177 MAX), supply display voltage, touch check |
| A3 | Multiply the one-coil current | × 2, × 3 and × 4 coils |

One shot only, from a cold coil.

## Test B — PWM settings (24 V)

All fire pulses are 32 ms, two full 16 ms PWM patterns, so every pulse at a given step is identical. "Seated" means the plunger is fully retracted against its stop.

| Step | Action | Rule |
|---|---|---|
| B1 Find the minimum fire step | One shot per step. Start at fire step 16 (50 %) and go up by 2 until the plunger seats, then test the step below. If step 16 seats on the first shot, go down by 2 until it fails, then test the step above | Lowest step that seats goes to 10 shots. Any miss: raise by 1 and restart the 10 |
| B2 Optimum fire step | Minimum × 1.25, rounded up, maximum 32 | — |
| B3 Find the minimum hold step | Fire at the optimum step to seat the plunger, then drop to low hold power for 5 s. Start at hold step 1 and go up by 1 | Minimum = first step that stays seated for 5 s |
| B4 Optimum hold step | Minimum + 1 | — |
| B5 Confirm fire | 10 shots at the optimum fire step | 10 of 10 seated |
| B6 Confirm hold | Optimum fire step, then optimum hold step for 60 s | Stays seated. Read current at the start and while the PC13 LED blinks; touch check afterwards |

**Stop and ask the tester:** the plunger does not seat at fire step 32, or does not hold at hold step 4.

These settings are for one solenoid with its return spring and no mechanism. Each mechanism adds load, so its settings are set on the mechanism.

### Run map (host script)

All runs: `coils` 1, `refire_ms` 1000. Press RESET before each recorded run so no old setting is copied into the workbook. The host presets hold the earlier values (30 ms, fire step 32), so settings are sent explicitly with `run --set`.

| Run | Settings | Command | Workbook, 1 Solenoid tab |
|---|---|---|---|
| A2 Current | `fire_step` 32, `read_ms` 1000 | `read fire` | Row 3 Full-power fire (24 V in Supply V) |
| B1 Minimum fire step | `fire_step` N, `fire_ms` 32, `hold_ms` 0, `count` 1 | `fire` | Fire search table |
| B1 and B5, 10 shots | Same, `count` 10 | `fire` | Fire search table, one row per shot |
| B3 Minimum hold step | `fire_step` optimum, `fire_ms` 32, `hold_step` N, `hold_ms` 5000 | `fire` | Hold search table |
| B6 Confirm hold | `fire_step` optimum, `fire_ms` 32, `hold_step` optimum, `hold_ms` 60000 | `fire` | Row 2 Nominal hold |

### Tester prompts

Claude Code on the MacBook Air runs the test and prompts the tester in real time, using the Blue Pill silkscreen labels (A8, G). Outputs are sent only after "Ready".

| Prompt | Choices |
|---|---|
| Action done | Ready · Note · Stop |
| Fire result | Seated · Not seated · Repeat · Note |
| Hold result | Held · Dropped · Repeat · Note |
| Touch check | Normal · Too hot to touch · Note |
| Voltage, current | Typed number |

## Test C — Hold endurance (24 V)

A DC-04 Flipper assembly coil holds for as long as the player holds the button, and the bank fuse does not clear a coil left on at hold level. This test finds the steady-state coil temperature at hold and the time to reach it, which sets whether a firmware maximum hold time is needed for thermal reasons and what its value must be.

**Wiring:** unchanged from Tests A and B. The Fluke 177 stays in series on DC amps for the whole test; nothing is rewired. The drawing below is the Test A and Test B rig drawing marked for this test.

![Test C hold endurance wiring](test_solenoid_current_hold_endurance_wiring.png)

**Winding temperature method:** coil resistance comes from a 1 s full-on read before and after the hold, not from an ohmmeter, so no lead is moved and the hot reading can be taken within seconds of stopping. R = supply voltage / Fluke MIN MAX (MAX) current, the same method as run A2.

| Step | Action |
|---|---|
| C0 | Turn the Fluke 177 off, then hold the yellow button while turning it on: sleep mode is then disabled for the whole test |
| C1 | Coil cold, not fired for 10 minutes. Record the room temperature |
| C2 | `read fire`, `fire_step` 32, `read_ms` 1000. Record current (Fluke MAX) and supply voltage: the cold reading |
| C3 | Start the hold at once: `fire` with `fire_step` 15, `fire_ms` 32, `hold_step` 3, `hold_ms` 60000, `count` 10, `refire_ms` 1000. Start the stopwatch when the command is sent |
| C4 | Claude Code sends the same command twice more, each as the previous run reports DONE: about 30.5 minutes in all |
| C5 | Record the current at the stopwatch times in the data collection table |
| C6 | Stop when the current changes by 0.003 A or less between two consecutive 5-minute readings, at 30:00, or at once on any smell or discoloration |
| C7 | Restart MIN MAX first: hold MIN MAX about 1 s to exit, then press it once. Within 10 s of stopping: `read fire`, `fire_step` 32, `read_ms` 1000. Record current and supply voltage: the hot reading |
| C8 | Touch check; check for smell and discoloration; confirm the coil still fires normally |

**Reading the meter.** Each repeat is 32 ms fire, 60 s hold, then 1 s off, about 61 s in all. If the display reads zero or is jumping at a reading time, wait 2 to 3 seconds and read; there is no need to track the repeats. At 0.668 A the meter uses the 6.000 A range, resolution 0.001 A. If the display shows two decimals instead of three, press RANGE.

### Data collection (Test C)

Before the run:

| Item | Value |
|---|---|
| Room temperature (°C) | |
| Coil not fired in the last 10 minutes | yes / no |
| Supply voltage set (V) | 24.0 |
| C2 cold reading: current (A) / supply (V) | |

During the run, `hold_step` 3, stopwatch started at the C3 command:

| # | Stopwatch | Current (A) | Supply (V) | Note |
|---|---|---|---|---|
| 1 | 0:30 | | | |
| 2 | 1:30 | | | |
| 3 | 2:30 | | | |
| 4 | 3:30 | | | |
| 5 | 4:30 | | | |
| 6 | 5:30 | | | |
| 7 | 7:30 | | | |
| 8 | 10:00 | | | |
| 9 | 12:30 | | | |
| 10 | 15:00 | | | |
| 11 | 20:00 | | | |
| 12 | 25:00 | | | |
| 13 | 30:00 | | | |

If the current is still falling at 30:00, run a fourth command and continue at 35:00 and 40:00.

At stop:

| Item | Value |
|---|---|
| Stop time (stopwatch) | |
| C7 hot reading: current (A) / supply (V) | |
| Touch check | Normal / Too hot to touch |
| Smell | none / slight / strong |
| Discoloration | none / yes |
| Coil fires normally afterwards | yes / no |

**Winding temperature**

- R_cold = V_cold / I_cold, R_hot = V_hot / I_hot
- Rise = (R_hot / R_cold − 1) × (234.5 + room temperature)
- Coil temperature in the machine = rise + 40 °C assumed cabinet ambient

### Pass criteria (Test C)

| Item | Criterion |
|---|---|
| Steady state | The current levels off within the run. Still falling at 30:00 is a fail |
| Temperature | Rise + 40 °C at or below 90 °C |
| Condition | No smell, no discoloration; the coil fires normally afterwards |

The 40 °C allowance is for a closed cabinet, so a bench result at room temperature is not read as the machine temperature. The 90 °C limit leaves margin against typical Class B magnet wire at 130 °C and against the average winding figure understating the hot spot. The JF-1039B has no manufacturer datasheet and is a 12 V-rated coil driven at 24 V, so there is no published continuous-duty rating to check against.

### What the result decides

| Outcome | Consequence |
|---|---|
| Levels off within the limit | No thermal reason for a firmware maximum hold time. The firmware timer then guards only a stuck full-on output, which the T1.6A bank fuse already clears in about 5.7 s |
| Exceeds the limit at time T | The firmware maximum hold time is set below T, and must still be longer than a player cradling the ball |

### Limitations (Test C)

- One solenoid with its return spring and no mechanism. A mechanism adds load but not hold current, which is set by the PWM duty and the coil resistance.
- The C2 cold read puts about 96 J into the coil, worth roughly 2 °C, so the measured rise is slightly understated.
- Readings are logged by Claude Code in the session folder and transcribed into the Results table. The data log workbook has no endurance tab.

## Results

| Test | Requirement | Result | Pass / Fail |
|---|---|---|---|
| A2 Voltage and current, one coil | Characterization | 24 V, 4.247 A (Fluke MAX), 1 s; touch check normal | — |
| A3 24 V current, 1 / 2 / 3 / 4 coils | Characterization | 4.247 A measured; 8.49 / 12.74 / 16.99 A calculated | — |
| B1 Minimum fire step | 10 of 10 seated | Step 12 (12/32, 37.5 %), 32 ms, 10 of 10 | Pass |
| B2 Optimum fire step | Calculated | 15 (15/32, 46.9 %) | — |
| B3 Minimum hold step | Seated for 5 s | Step 2 (2/16, 12.5 %) | Pass |
| B4 Optimum hold step | Calculated | 3 (3/16, 18.75 %) | — |
| B5 Confirm fire at optimum | 10 of 10 seated | 10 of 10 at step 15 | Pass |
| B6 Confirm hold at optimum, 60 s | Seated for 60 s | Held 60 s | Pass |
| B6 Hold current, start / 60 s | Does not rise | 0.668 A / 0.666 A | Pass |
| B6 Touch check after 60 s | Not too hot to touch | Normal | Pass |
| C Hold endurance, steady-state temperature | Rise + 40 °C at or below 90 °C | 68.9 °C (rise 28.9 °C); hot reading late | Pass, with deviation |
| C Time to steady state | Levels off within 30 minutes | 0.001 A change from 20:00 to 25:00 | Pass |
| C Condition | No smell or discoloration; fires normally | None; none; fires normally; touch normal | Pass |

### Test C record (2026-12-28)

| Item | Value |
|---|---|
| Room temperature | 23.9 °C |
| Cold reading | 4.296 A at 24.0 V (5.587 Ω) |
| Hot reading | 3.864 A at 24.0 V (6.211 Ω) |
| Stop time | about 26:00 |

| Stopwatch | 0:30 | 1:30 | 2:30 | 3:30 | 4:30 | 5:30 | 7:30 | 10:00 | 12:30 | 15:00 | 20:00 | 25:00 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| Hold current (A) | 0.666 | 0.654 | 0.646 | 0.639 | 0.633 | 0.628 | 0.623 | 0.614 | 0.611 | 0.605 | 0.598 | 0.597 |

| Observation | Detail |
|---|---|
| Deviation | Hot reading taken 3 min 32 s after the hold stopped (limit 10 s), so 68.9 °C is likely a few degrees low. Accepted by Scott |
| Cross-check (not a card method) | Fall in hold current from a curve-fit start value gives about 73 °C at 25:00 and 77 °C for an unlimited hold (estimates) |
| Audible buzz | The solenoid buzzed during hold. It was resting on a wood surface; in earlier tests it was held in a vise with rubber jaws, where the buzz was likely present but much quieter. PWM pattern suspected (not confirmed) |

### PWM settings

| Setting | Value |
|---|---|
| Fire | `fire_step` 15, `fire_ms` 32 |
| Hold | `hold_step` 3 |

### Search shots (24 V, spring fitted)

| Search | Step | Outcome |
|---|---|---|
| Fire, 32 ms | 16, 14, 12 | Seated |
| Fire, 32 ms | 10 | Not seated |
| Fire, 32 ms | 11 | First shot unclear, repeated: not seated |
| Hold, 5 s | 1 | First trial unclear, repeated: dropped |
| Hold, 5 s | 2 | Held |

### Other observations

| Item | Value |
|---|---|
| Earlier Test A reading at 12 V, 2 s, before the spring was fitted | 2.142 A (4.284 A scaled to 24 V); coil not cold |
| Firmware | test_solenoid_current, revision string 20261218-01, built 2026-12-23, uploaded 2026-12-27 |
| USB upload | macOS "Allow accessories to connect" set to automatic while uploading; the bootloader appears for about 1 s and the upload was relaunched in a loop. Jumpers unchanged |

## Rig

| Item | Value |
|---|---|
| Build | +24 V power board and three solenoid driver boards (copies of one CobraPin v2.01 coil channel). Only driver 1 is used |
| Power path | Solid tinned **pure-copper** bus/jumper wire (not solder-bridged pads, not CCA). +24 V is a shared rail, 18 AWG (16 AWG optional for margin). Each coil's +24 V feed and its GND* source return are 18 AWG; the GND* return is a **home-run from each coil to the GND* bus terminal (single-star ground)**, while +24 V may share the rail. The GNDREF (Blue Pill) rail carries logic only. (CobraPin reference: 2-layer, 1 oz assumed; +24 V distributed as a copper pour, per-coil traces 2.54 mm / 0.100″.) |
| Driver / flyback | Per the rig drawing (IRLZ44NPbF low-side MOSFET, gate network, D2 ‖ D4 UF4007 flyback pair) |
| Solenoid | JF-1039B, 5.2–5.4 Ω bench resistance |
| Rig drawing | [`test_solenoid_current_rig_interconnect.png`](test_solenoid_current_rig_interconnect.png) (rev 20261216), the single source of truth for the circuit |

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

| Step | Pass condition | Result |
|---|---|---|
| 0 Host tools | Python `pyserial` and `openpyxl` available on the Air | Pass |
| 0a Perf board | Driver channel verification, Parts 1 to 4 | Pass 2026-12-21 |
| 1 USB serial only | `ver` answers over USB-C | Pass 2026-12-23 |
| 2 Outputs, 24 V off | Driver LEDs follow `read fire`; stop and RESET turn them off; G to S per driver recorded | Pass 2026-12-23. G to S 3.22 V on drivers 1, 2 and 3 |
| 3 All commands and host script | Every command and range check answers as the card states | Pass 2026-12-23 |

### OPP PWM pattern (replicated by the test firmware)

Source: openpinballproject/opp commit c639757, `Stm32Workbench/OppGen3/Src/Common/digital.c`, array `PWM_MASK[32]`; version constant 3.0.0.1. The pattern repeats every 16 ms as 32 slots of 0.5 ms; slot 0 is the least significant bit. Source-to-image equivalence is not verified. OPP is GPLv3; the firmware source cites the file and commit where it copies the table.

| Setting | Table entry | Duty |
|---|---|---|
| `fire_step` N (1–32) | N − 1 | N / 32 |
| `hold_step` N (1–8) | 2N − 1 | N / 16 |

## Deviations from the final design

| Item | Rig | Final design | Reason |
|---|---|---|---|
| Supply | Bench supply, 30 V / 10 A | DP-29 24 V coil supply | Machine supply not selected |
| Bulk capacitors, surge limiter | C2 2200 µF; none | CobraPin 2 × 10,000 µF; TH1 | One coil only; the bench supply carries the pulse |
| Programming | STM32duino USB DFU bootloader | OPP bootloader + firmware | USB programming on the bench (Scott) |
| Build | Perf-board copy of the coil channel | CobraPin v2.01 board | Rig driver choice (Scott) |
| MOSFET | IRLZ44NPbF, TO-220 | LSGG10R085W3, TO-252 | No manufacturer datasheet for the CobraPin MOSFET |
| Diode | UF4007 ×2 in parallel (D2 ‖ D4) | 1 A 1000 V SOD-123 | Through-hole package |
| Firmware | Custom test firmware, OPP PWM pattern copied | OPP 3.0.0.1 | Test firmware choice |
| Load | One solenoid with return spring, no mechanism | Device mechanism | Mechanism load is set on each device |
| Fuse | 4 A measuring fuse | CobraPin bank fuse F1–F3 | Rating set by the Coil bank fuse test |
| Grounds | Star at the power-board ground | Machine single star ground | Single-supply rig |

## Driver channel verification (perf board circuits only, before the Blue Pill connects) — passed 2026-12-21

Covers the +24 V power board and each solenoid driver board. Blue Pill disconnected. Parts 1 and 2 run with the coil terminals open: no solenoid and no 1 kΩ resistor fitted (a 1 kΩ across the coil terminals reads about 0.7 V on Part 1 readings 3 and 4 and hides a reversed D2 or D4). Measure the meter lead resistance with the probes shorted (0.2 Ω on the leads used 2026-12-21) and subtract it from low-ohm readings. Probe the IRLZ44NPbF MOSFET legs directly: G is GATE, D is DRAIN (the coil-out node), S is SOURCE (the GND* node). A driver board is "joined" when its +24 V node and its GND* home-run wire are connected to the power board (confirm: +24 V node to the power board +24 V rail near 0 Ω; S to its own GND* screw under 0.5 Ω).

**Part 1 — unpowered pin check, per driver.** Both supplies off. Discharge C2 (2200 µF 50 V) before and after: 1 kΩ across its terminals for 15 s, then confirm under 0.01 V. Residual charge blocks the diode-mode source and shows as a false OL on readings 2 and 4; dielectric absorption brings a little of it back after each discharge. Readings 2, 4, 6b differ between isolated and joined, because the C2 path and the GNDREF-to-GND* trace both run through the power board.

| # | Test | Meter mode | Red probe | Black probe | Channel isolated | Channel joined to the power board |
|---|---|---|---|---|---|---|
| 1 | IRLZ44NPbF MOSFET body diode, forward | Diode | S | D | About 0.5 V | Same |
| 2 | IRLZ44NPbF MOSFET body diode, reverse (joined: also D2 and D4 UF4007 flyback diodes into the +24 V rail, D1 green LED and C2) | Diode | D | S | OL | 2 to 2.5 V, drifting up as C2 charges |
| 3 | D2 and D4 UF4007 flyback diodes in parallel, forward | Diode | D | +24 V rail | 0.5 to 0.8 V | Same |
| 4 | D2 and D4 UF4007 flyback diodes in parallel, reverse | Diode | +24 V rail | D | OL | OL after a transient of up to 10 to 15 s |
| 5 | R7 100 Ω gate series resistor | Resistance | GPIO IN terminal | G | About 100 Ω | Same |
| 6a | IRLZ44NPbF MOSFET gate to drain | Resistance | G | D | Above 1 MΩ | Above 1 MΩ |
| 6b | IRLZ44NPbF MOSFET gate to source (joined: through R1 10 kΩ gate pulldown, the power board GNDREF-to-GND* trace and the GND* home-run) | Resistance | G | S | Above 1 MΩ | About 10 kΩ |
| 7 | R1 10 kΩ gate pulldown | Resistance | GPIO IN terminal | GNDREF rail | About 10 kΩ | Same |
| 8 | Own ground return: S to that driver's own GND* screw on the power board 5-pin block (joined only; no two drivers share a screw) | Resistance | S | That driver's GND* screw | — | Under 0.5 Ω after subtracting lead resistance |

Readings 1 and 2 reversed means DRAIN and SOURCE are swapped. A cathode band on D2 or D4 faces the +24 V side; a reversed diode holds reading 4 at about 0.7 V.

**Part 2 — power board short check (supplies off, C2 discharged, coil terminals open).** Record the baseline once with the drivers joined, and compare after joining each added driver.

| # | Test | Meter mode | Red probe | Black probe | Expected |
|---|---|---|---|---|---|
| 9 | +24 V rail to GND* (through C2, and D1 with R2 and R9) | Resistance | +24 V rail | GND* screw (power board) | Same as baseline; drifts up as C2 charges; near 0 Ω is a short |
| 10 | +24 V rail to GNDREF rail | Resistance | +24 V rail | GNDREF rail | Same as baseline; near 0 Ω is a short |

**Part 3 — powered check at 12 V, all drivers at once.** A 1 kΩ 1/4 W resistor replaces the solenoid on each driver (coil terminals). Meter in DC volts throughout.

| Wire | From | To |
|---|---|---|
| 1 | 12 V supply + (12.0 V, current limit 100 mA) | Power board 5-pin block, "Pwr Supply +24V" screw |
| 2 | 12 V supply − | Power board 5-pin block, "Pwr Supply GND" screw |
| 3 | 1 kΩ, 1/4 W, one per driver | Across that driver's two coil terminals, where the JF-1039B solenoid lands. Fluke 177 out of the loop |
| 4 | 5 V gate supply + through a 180 Ω resistor, one 180 Ω per driver | That driver's GPIO IN terminal, the Blue Pill gate-out landing |
| 5 | 5 V gate supply − | GNDREF terminal block |

No wire between GNDREF and GND*; the power board trace provides that tie. The 180 Ω caps a slipped-lead short when the gate supply has no current limit and costs about 0.4 V of gate drive; a shared 180 Ω would drop about 1.6 V with three gates loading it.

| # | Test | Red probe | Black probe | 12 V | 5 V gate | Expected, each driver | Also |
|---|---|---|---|---|---|---|---|
| 11 | Off state: IRLZ44NPbF MOSFET drain, D1 green LED lit | D | S | ON, inline +24 V switch closed | OFF | About 12 V | 12 V supply about 4 mA total (D1 through R2 and R9 4.7 kΩ in parallel), not multiplied by the driver count; D3 fire LEDs off |
| 12 | Off state: gate held by R1 10 kΩ gate pulldown | G | S | ON | OFF | Under 0.1 V | — |
| 13 | On state: drain pulled low (all three gates on) | D | S | ON | ON | Under 0.05 V | 12 V supply about 40 mA (4 mA plus 12 mA through each 1 kΩ); all D3 fire LEDs on |
| 14 | On state: gate drive through R7 100 Ω gate series resistor | G | S | ON | ON | Above 4.0 V | — |
| 15 | Back off | D | S | ON | OFF | About 12 V | Supply back to the baseline |

Shut down in order: 5 V gate supply off, inline +24 V switch open, 12 V supply off, then discharge C2.

| Symptom | Cause |
|---|---|
| D to S about 0.6 V at 11 or 15 | DRAIN and SOURCE swapped |
| D to S stays at 12 V at 13 | Gate not reaching the GATE pin; recheck Part 1 reading 5 |
| D to S near 0 V at 11 | Gate floating or shorted high, or a DRAIN-to-SOURCE short; recheck Part 1 readings 1, 2 and 6a |
| 12 V supply above 50 mA at 11 | Short; power down |
| G to S open (OL) at Part 1 reading 6b with the driver joined | Open R1 joint, GNDREF link or GND* home-run |

**Part 4 — cross-channel isolation (all three drivers joined, 1 kΩ on each coil position, 12 V on).** Connect the 5 V gate supply (through 180 Ω) to one driver X at a time: X = 1, 2, 3.

| # | Test | Red probe | Black probe | Expected |
|---|---|---|---|---|
| 16 | Driver X drain pulled low | D of X | S of X | Under 0.05 V |
| 17 | Other drivers' drains stay off | D of each other driver | S of that driver | About 12 V |
| 18 | Other drivers' gates held off by R1 | G of each other driver | S of that driver | Under 0.1 V |
| — | 12 V supply current | — | — | About 16 mA (baseline plus 12 mA through the 1 kΩ of driver X) |
| — | D3 fire LEDs | — | — | Only driver X lit |

**Results (2026-12-21, Scott; Fluke 177 lead resistance 0.2 Ω)**

| Test | Result | Verdict |
|---|---|---|
| Part 1, readings 1 to 3, drivers 1 to 3 | Reported in range | Pass |
| Part 1, readings 5 and 7 | Not recorded | — |
| Part 1, reading 4 | OL on all three drivers (coil terminals open) | Pass |
| Part 1, reading 6a | 2.8 MΩ | Pass |
| Part 1, reading 6b, all three joined | About 10 kΩ | Pass, after a cold solder joint on driver 1 R1 (first read 30 MΩ, then OL) was reflowed |
| Part 1, reading 8, drivers 1 to 3 | 0.1, 0.2 and 0 Ω (meter reading, lead resistance 0.2 Ω) | Pass |
| Part 2, readings 9 and 10 | OL and OL; baseline | Pass |
| Part 3, reading 11 and 12 | 12 V and 0 V | Pass |
| Part 3, readings 13 and 14 | 0 V and 4.5 V; all D3 fire LEDs on; supply 40 mA | Pass |
| Part 3, supply with gates off | 3 mA | Baseline |
| Part 3, reading 15 | 11.99 V | Pass |
| Part 4, driver 1 on | 16: 0 V; 17: 11.99 V; 18: 0 V; 15 mA; only driver 1 lit | Pass |
| Part 4, driver 2 on | 16: 0.03 V; 17: 12 V; 18: 0 V; 15 mA; only driver 2 lit | Pass |
| Part 4, driver 3 on | 16: 0 V; 17: 12 V; 18: 0 V; 15 mA; only driver 3 lit | Pass |

Driver 1 passed an earlier version of Parts 1 and 2 on 2026-12-19; the 2026-12-21 run supersedes it. The 5 V gate supply drove each gate through 180 Ω, so reading 14 read 4.5 V. Gate drive at the Blue Pill's 3.3 V is measured in build order step 2.

## Supersedes

- 20261227-02 (Test C results added; Fluke 177 sleep-mode and MIN MAX restart steps added).
- 20261227-01 (Test C hold endurance added: objective, procedure, data collection table, pass criteria; wiring unchanged from Tests A and B).
- 20261223-01 (Test A at 24 V with Fluke MIN MAX in place of 12 V scaled; return spring and C-clip fitted; CL800 not used; results added).
- 20261221-01 (reduced to one solenoid: Test A Current and Test B PWM settings; 2- and 3-solenoid runs removed; fuse selection and blow test moved to test_coil_bank_fuse.md; hardware setup added; build order steps 1 to 3 results added).
- 20261218-01 (Driver channel verification section added, with the channel 1 results; build order step 0a; status updated).
- 20261216-01 (firmware files moved to `system/test_firmware/`; standalone characterization firmware confirmed, no multi-module `mode` command).
- 20261215-05 (rig drawing rev 20261215-01: R2 power-LED resistor replaced by R2 || R9, two 4.7 kΩ 1/4 W in parallel, so no 1/2 W part is needed).
- 20261208-02 (rig drawing updated to rev 20261209-04; rev 20261215 corrects the coil terminal wiring and labels the flyback diode D2: fuse corrected in series, flyback orientation, single-star GND* home-run grounding; Power-path wiring/gauge note added — pure-copper bus wire, 18 AWG, not CCA).
- 20261208-01.
- test_solenoid_heating.md 20261207-01 (renamed to test_solenoid_current.md; all temperature tests removed; restructured to three current-only configurations; fuse-selection tasks added).
