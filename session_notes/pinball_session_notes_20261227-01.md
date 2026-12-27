# Pinball Session Notes

**Revision:** pinball_session_notes_20261227-01
**Date:** 2026-12-27
**Status:** The coil tests ran: Test A (current) and Test B (PWM settings) on one JF-1039B at 24 V. All pass/fail tests passed. The coil bank fuse test is next.

## 1. Open Items

| ID | Deliverable | Owner | Status | Blocked by |
|---|---|---|---|---|
| OI-01 | Move DC-07 Drop target 4-blade (inline) Hall perf board fire LED downstream of D1 | Scott | Open | — |
| OI-15 | Remove DP-21 Exit button and DP-22 Volume control from the Device Registry graphic (`system/drawings/device_registry.svg`) at the next registry update | Scott | Open | — |
| OI-16 | Supply the remaining Hall perf board CAD files as `dc-06_drop_target_hall_perf_bd.<ext>` and `dc-07_...` (DC-05 supplied) | Scott | Open | — |

No items added or removed. Scott declined the proposed OI-25 (fuse test) and OI-26 (plunger release on mechanisms).

## 2. Scope

Run the coil tests and record the results.

## 3. Decisions

| ID | Tag | Decision |
|---|---|---|
| D159 | Spring fitted | Scott: the plunger return spring and C-clip stay fitted. Without them the plunger stuck retracted after power was removed; a slight tap on the solenoid frame dropped it |
| D160 | Supply voltage | Scott: the supply voltage is read from the bench supply display; the Klein CL800 is not used in the coil tests |
| D161 | Test A at 24 V | Scott: current measured directly at 24 V with Fluke 177 MIN MAX, one 1 s shot, replacing the 12 V scaled value |

## 4. Results

| Item | Result |
|---|---|
| One coil at 24 V | 4.247 A measured (2, 3, 4 coils calculated: 8.49, 12.74, 16.99 A) |
| Fire | Minimum step 12, setting step 15 of 32, 32 ms |
| Hold | Minimum step 2, setting step 3 of 16; 0.668 A at start, 0.666 A at 60 s |
| Highest usable fuse rating (one coil ÷ 2.1) | 2.02 A |

Full record: `test_solenoid_current.md` 20261227-01 and `test_data_log.xlsx`.

## 5. Work this session

- `test_solenoid_current.md`, `electrical_master.md` (Bench columns) and `test_data_log.xlsx` updated (PR #120).
- `CLAUDE.md`: Claude Code window layout on the MacBook Air (PR #119).

## 6. Next session

| Step | Action |
|---|---|
| 1 | Coil bank fuse test (`test_coil_bank_fuse.md`), one-coil current 4.247 A, T1.6A first |
| 2 | Before the test: decide the Tests 2 and 3 current reading (supply display or Klein CL800) and update the card and `~/projects/pinball-machine/claude_code_task_fuse_tests_20261223-03.md` to match |
| 3 | Review the fuse report: set the CobraPin F1 to F3 rating and choose 10 A or 15 A for the DP-29 24 V coil supply |
| 4 | Carried from notes 20261223-01: confirm BUY list unit-price estimates; select the C14 inlet module and set F_AC; draft the CobraPin F4 bench test card (new file; needs Scott's approval); set F_5V_LED and F_5V_LOGIC fuse ratings after the F4 test |

## 7. Limitations

- One solenoid, one set of shots; multi-coil currents are calculated, not measured.
- Test B settings apply to a solenoid with its return spring and no mechanism.
- Match between the fitted spring and the device return springs is not verified.
- The JF-1039B has no manufacturer datasheet.
