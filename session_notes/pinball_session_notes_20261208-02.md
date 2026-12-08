# Pinball Session Notes

**Revision:** pinball_session_notes_20261208-02
**Date:** 2026-12-08

## 1. Open Items

| ID | Deliverable | Owner | Status | Blocked by |
|---|---|---|---|---|
| OI-01 | Move DC-07 Drop target 4-blade (inline) Hall perf board fire LED downstream of D1 | Scott | Open | — |

No Open Items added this session (Scott). Phase B (solenoid test firmware, rig build, test runs, fuse rating) is tracked in section 6, Next session.

## 2. Session scope

Phase A of the solenoid current test: design the test firmware specification, the real-time test method, and the data-recording workbook, ready for Phase B firmware creation by Claude Code on the Air. No firmware written this session.

## 3. Decisions

| ID | Tag | Decision |
|---|---|---|
| D58 | Firmware I/O and control | Solenoid test firmware is controlled over USB serial only (USB CDC virtual COM port); no switches added to the rig. The Blue Pill RESET button is the hardware abort. Any character except CR/LF stops a live output and cancels repeats. Outputs PA8/PA9/PA10 active high, `coils` = N drives channels 1..N; onboard PC13 is the status LED |
| D59 | PWM method | The test firmware replicates the OPP `PWM_MASK[32]` pattern (16 ms period, 32 slots of 0.5 ms; openpinballproject/opp commit c639757) rather than a timer-generated duty cycle. `fire_step` 1–32 maps to table index N−1; `hold_step` 1–8 maps to index 2N−1 |
| D60 | USB setup / build | The solenoid firmware uses the same Blue Pill USB setup as the WS2812B dome baseline rig (same board): STM32Cube HAL + ST USB Device Library (CDC_ACM); STM32duino bootloader `generic_boot20_pc13` at 0x08000000, application at 0x08002000; env `bluepill_usb`; shared `pio-bluepill` project (firmware in `src/main.c`); DFU upload; clock 72 MHz / USB 48 MHz. Supersedes the interim Arduino/STM32duino choice |
| D61 | Test method | Three configurations (1/2/3 solenoids) x three runs. Config 1 adds a minimum-fire-step search (start 32, down by 2, confirm 10 seated) and a minimum-hold-step search (start 8, down by 1). Linear high-to-low search. Solenoid mounted vertical; gravity pulls the plunger out for the hold test and resets it after each shot. The workbook auto-identifies the minimum fire step (MINIFS) as runs progress. 60 s hold characterization per D57; Claude Code prompts Scott in real time (single-key / click responses, optional note per prompt) and the host writes the answers into the workbook |

## 4. Work done

| Item | Detail |
|---|---|
| Solenoid test card | Revised to `test_solenoid_current.md` 20261208-02: full firmware specification added (state-machine diagram, outputs, settings, commands, reply protocol, build order), test procedure with real-time prompts, run map, and search rules. USB setup aligned to the WS2812B rig (D60) |
| Firmware state machine | `test_solenoid_current_state_machine.svg` added (Reset/boot, Idle, Fire, Hold, Read, Cooldown; LED behavior; stop/repeat/reset semantics) |
| Data log workbook | Revised to `test_data_log_20261208-02.xlsx`: per-run PWM settings columns added to each config tab; Config 1 gains the minimum-fire-step and minimum-hold-step search tables with MINIFS summaries and pass/fail conditional formatting; ambient-temperature field removed; renamed from the -01 workbook |
| README | `system_common_components/README.md` workbook link updated -01 to -02 |
| Audits | Firmware-spec completeness/conflict audit (2 passes) and a USB-setup-focused audit (3 passes); problems and fixes recorded in session |

## 5. Limits and deferred items

| Item | Detail |
|---|---|
| Phase B | Firmware (`test_solenoid_current_main.c`) and host script (`test_solenoid_current_host.py`) not yet written; rig not built |
| OPP pattern | Source-to-image equivalence not verified; output timing not measured on the rig |
| Fuse rating | 1.25 A remains a candidate (D56); confirmed against measured Config 3 (pass) and Config 1 (trip) currents during Phase B |
| Host path | The repo working-copy path on the Air for the host script and workbook copy is resolved at build time |

## 6. Next session (Phase B)

Build the three-channel driver rig; create `test_solenoid_current_main.c` (STM32Cube HAL + ST CDC) and `test_solenoid_current_host.py` in the shared `pio-bluepill` project; flash over the USB bootloader; verify per the build-order steps; run the three configurations and record currents; finalize the fuse rating. Branch `dev/solenoid-test-fw-<date>`, PR, CI pass, never commit to `main`. See the next-session quick start.
