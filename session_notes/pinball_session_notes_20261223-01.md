# Pinball Session Notes

**Revision:** pinball_session_notes_20261223-01
**Date:** 2026-12-23
**Status:** The solenoid test firmware ran on hardware for the first time (24 V off): all 21 checks pass. The coil testing was simplified to one solenoid and split into a coil test card and a new fuse test card. Claude Code scripts for both are ready for the next session. No solenoid has been powered yet.

## 1. Open Items

| ID | Deliverable | Owner | Status | Blocked by |
|---|---|---|---|---|
| OI-01 | Move DC-07 Drop target 4-blade (inline) Hall perf board fire LED downstream of D1 | Scott | Open | — |
| OI-15 | Remove DP-21 Exit button and DP-22 Volume control from the Device Registry graphic (`system/drawings/device_registry.svg`) at the next registry update | Scott | Open | — |
| OI-16 | Supply the remaining Hall perf board CAD files as `dc-06_drop_target_hall_perf_bd.<ext>` and `dc-07_...` (DC-05 supplied) | Scott | Open | — |

No items added or removed this session.

## 2. Scope

Bench test the solenoid test firmware with 24 V off, then define the powered coil tests and the fuse test.

## 3. Decisions

| ID | Tag | Decision |
|---|---|---|
| D151 | Test purpose | Scott: the bench tests determine the coil current, reliable PWM settings and no fire hazard. The CobraPin board is a proven design that handles several coils firing together, so that is not tested on the rig |
| D152 | One solenoid | Scott: one solenoid is tested and totals are multiplied. The 2- and 3-solenoid runs are dropped. Supersedes the 3-coil test and 4-coil derivation of D149 Coil current worst case |
| D153 | Test A Current | One 2 s full-on reading at 12 V, scaled to 24 V |
| D154 | Test B PWM settings | 24 V, 32 ms pulses (two full 16 ms patterns). Step up from low: fire from step 16, hold from step 1. Optimum fire = minimum × 1.25; optimum hold = minimum + 1 step; one 60 s hold |
| D155 | Worst-case play | Scott: left flipper button, right flipper button and a pop bumper together. 4 coils: 3 on CobraPin F1, 1 on CobraPin F2 |
| D156 | Fuse test | Separate test card. Test 1 worst-case play uses the solenoid. Test 2 stuck coil uses the bench supply in constant current at 4.4 A straight through the fuse (Scott: no coil needed when its current is known); pass is 4 s or less. Test 3 compares the opening times with the Littelfuse 218 limits at 275 % and 400 % of rating |
| D157 | Test fuses | BOJACK 5×20 mm slow-blow kit on hand. Start with 1.6 A; 2 A or 1.25 A only if 1.6 A fails. Supersedes the 1.25 A Littelfuse 218 working estimate |
| D158 | Bench supply | Jesverty SPS-3010X, 30 V / 10 A, for all solenoid tests. The 24 V / 15 A supply is not used |

## 4. Work this session

- Firmware bench check (build order steps 1 to 3, Claude Code and Scott): upload, USB commands, outputs on drivers 1 to 3, stop command, RESET and host script all pass. Gate drive, G to S: 3.22 V on all three drivers.
- `test_solenoid_current.md` 20261223-01: rewritten for Test A and Test B with the hardware setup; firmware check results added; fuse sections moved out.
- `test_coil_bank_fuse.md` 20261223-03 and `test_coil_bank_fuse_setup.png` (new files, approved by Scott).
- `electrical_master.md` 20261223-01: flipper button to coil mapping in the peak current rows corrected to match the I/O map; the 24 V peak is shared by the capacitors and the supply, not carried by the capacitors alone; 4-coil current is multiplied from one coil.
- DP-28 Controller board README 20261223-01 (fuse rating link), System common components README 20261223-01 (test list) and test firmware README 20261223-01 (hardware status).

## 5. Next session

| Step | Action |
|---|---|
| 1 | Coil tests: Claude Code on the Air runs `~/projects/pinball-machine/claude_code_task_coil_tests_20261223-01.md` |
| 2 | Fuse tests, same session if time allows: `~/projects/pinball-machine/claude_code_task_fuse_tests_20261223-03.md` |
| 3 | Review both reports in Cowork: record results, set the CobraPin F1 to F3 bank fuse rating, and choose 10 A or 15 A for the DP-29 24 V coil supply |
| 4 | Carried from notes 20261221-01: confirm BUY list unit-price estimates; select the C14 inlet module and set F_AC; draft the CobraPin F4 bench test card (new file; needs Scott's approval); set F_5V_LED and F_5V_LOGIC fuse ratings after the F4 test |

## 6. Limitations

- No solenoid current, PWM or fuse result exists yet.
- PWM timing at the pins was not measured with a scope.
- IRLZ44NPbF MOSFET on-resistance is not specified at a 3.22 V gate (lowest datasheet point is 4.0 V).
- The stuck-coil time limit (5 s, tested at 4 s) is an estimate; the JF-1039B has no manufacturer datasheet.
- The BOJACK fuses have no datasheet on hand and no DC rating. Results apply to that brand and rating, and to a stuck coil, not a hard short. The Littelfuse comparison covers two currents and is not an IEC 60127-2 compliance test.
- Workbook tabs "2 Solenoids" and "3 Solenoids" in `test_data_log.xlsx` are not used by the revised card.
