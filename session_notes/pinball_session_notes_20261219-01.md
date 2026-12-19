# Pinball Session Notes

**Revision:** pinball_session_notes_20261219-01
**Date:** 2026-12-19
**Status:** Reviewed the coil test rig circuit against the CobraPin coil channel on `main` and raised four findings. Defined a driver channel verification bench check (unpowered pin check plus a powered 12 V check) and ran it on solenoid driver channel 1 (PA8); all readings pass. Procedure and channel 1 results captured in the solenoid current test card, rev 20261219-01.

## 1. Open Items

| ID | Deliverable | Owner | Status | Blocked by |
|---|---|---|---|---|
| OI-01 | Move DC-07 Drop target 4-blade (inline) Hall perf board fire LED downstream of D1 | Scott | Open | — |
| OI-15 | Remove DP-21 Exit button and DP-22 Volume control from the Device Registry graphic (`system/drawings/device_registry.svg`) at the next registry update | Scott | Open | — |
| OI-16 | Supply the remaining Hall perf board CAD files as `dc-06_drop_target_hall_perf_bd.<ext>` and `dc-07_...` (DC-05 supplied) | Scott | Open | — |

**OI changes proposed this session (awaiting Scott's approval):**

| ID | Deliverable | Owner | Status | Blocked by |
|---|---|---|---|---|
| OI-19 | Disposition the four coil test rig review findings: (a) TH1 surge thermistor and the 2 × 10,000 µF CobraPin bulk capacitors are absent from the rig and are not listed in the Deviations table; (b) add a metering note that the CL800 clamp reads supply current and the Fluke 177 reads coil current including freewheel, so the two agree only at full power; (c) CobraPin v2.01 coil channel component values are unverified against a manufacturer document; (d) UF4007 surge and average ratings unverified | Scott | Proposed | — |

Building driver channels 2 and 3 is tracked by the test card Results table, not as an Open Item.

## 2. Scope

Bench verify solenoid driver channel 1 of the coil test rig perf board before the Blue Pill connects, capture a repeatable procedure for the two channels still to be built, and set the rig build sequence.

## 3. Decisions

| ID | Tag | Decision |
|---|---|---|
| D135 | Rig build sequence | Scott: add the two remaining solenoid driver channels to the perf board and verify both before proceeding with the firmware bench steps. Claude found no disadvantage. Claude recommended running build order step 1 (bare Blue Pill over USB-C, `ver`) now in parallel, because it needs no rig and no part of the firmware's USB, clock or parser path has ever run; Scott's answer pending |

## 4. Work this session

- Reviewed the coil test rig circuit on `main` (rig drawing rev 20261216, solenoid current test card rev 20261218-01) against the CobraPin coil channel recorded in the DP-28 Controller board README and the Electrical Master. Verified correct: gate network, IRLZ44NPbF MOSFET orientation, D2 ‖ D4 (UF4007) flyback orientation, single-star ground, fuse-good LED current, and the measuring fuse ratings against worst-case current (1-board 4.6 A / 4 A fuse, 2-board 9.2 A / 6.3 A, 3-board 13.8 A / 10 A; all below the 150% no-open point, the 2-board case by about 2%). Four findings raised, no dispositions given (proposed OI-19 above).
- Defined the driver channel verification: Part 1 unpowered pin check (7 meter readings on the MOSFET legs) and Part 2 powered check at 12 V with a 1 kΩ resistor in place of the solenoid (5 steps).
- Ran both parts on driver channel 1 (PA8). All Part 1 readings pass. Part 2: A1 12 V, A2 0 V, B1 0 V, B2 4.5 V, C 12 V. Pass.
- Found that C2 (2200 µF) retains charge with no bleed path below the fuse-good LED D1 threshold, which produced false OL readings in diode mode; a discharge step is now part of the procedure.
- Captured the procedure, the channel 1 results and build order step 0a in `system/system_common_components/tests/test_solenoid_current.md`, rev 20261219-01.
- Air checks: `~/projects/stm32-bench/pio-bluepill/src/main.c` md5 462694e2 matches `system/test_firmware/test_solenoid_current_main.c` on `main`; the venv at `~/projects/pinball-machine/venv` is present; the repo clone was switched from `dev/sweetled-firmware-wording` to `main`, already at 293fb73.

## 5. Next session

| Step | Action |
|---|---|
| 1 | Build solenoid driver channels 2 (PA9) and 3 (PA10) on the perf board |
| 2 | Run Driver channel verification, Parts 1 and 2, on each new channel standalone before joining it to the shared +24 V rail, so a fault stays isolated to one board |
| 3 | Confirm each channel's GND* home-run lands on its own screw of the power board 5-pin block (single-star ground; three GND* screws, three channels) |
| 4 | Build order step 1: bare Blue Pill over USB-C, flash the firmware, host `ports` then `send --port <port> ver`. Needs no rig and can run at any time |
| 5 | Build order step 2, then step 3, once all three channels pass |

Run the host script as `~/projects/pinball-machine/venv/bin/python ~/"github repositories"/pinball-machine/system/test_firmware/test_solenoid_current_host.py [--session DIR] <command>`. The folder name has a space, so keep it quoted.

## 6. Limitations

- Channel 1 was verified with a 1 kΩ resistor in place of the JF-1039B solenoid at 12 V. No coil current, no flyback under inductive load, no 24 V operation, and the gate was driven from a 5 V supply through 180 Ω rather than the Blue Pill's 3.3 V. Build order step 2 covers the 3.3 V gate drive.
- Driver channels 2 and 3 are not built.
- The four rig review findings have no disposition.
- CobraPin v2.01 coil channel component values could not be verified: the CobraPin GitHub repository page carries no circuit detail and its KiCad files are not in this repository.
- The Air's `device_bash` shell has no network (HTTP 403 at the proxy), so the clone cannot be fetched from a Cowork session; its `main` was already current at 293fb73. Claude Code running natively on the Air can pull.
