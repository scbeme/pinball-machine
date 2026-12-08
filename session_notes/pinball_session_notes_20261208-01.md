# Pinball Session Notes

**Revision:** pinball_session_notes_20261208-01
**Date:** 2026-12-08

## 1. Open Items

| ID | Deliverable | Owner | Status | Blocked by |
|---|---|---|---|---|
| OI-01 | Move DC-07 Drop target 4-blade (inline) Hall perf board fire LED downstream of D1 | Scott | Open | — |

No Open Items added this session (Scott). OI-02 (test-card revision) and the fuse-selection task were completed this session, not tracked; fuse selection is now a task inside the solenoid current test card.

## 2. Session scope

Scope and simplify the solenoid testing to three objectives, drop temperature measurement, and build a data-recording workbook. Revise the solenoid test card to the current-only plan.

## 3. Decisions

| ID | Tag | Decision |
|---|---|---|
| D55 | Test scope | Solenoid testing limited to three objectives: (1) slow-blow fuse selection for safe operation, (2) PWM parameters (min to max) for reliable operation, (3) worst-case solenoid current compatible with MPF, OPP and CobraPin. Temperature measurement deleted; solenoid current is the measured parameter. Structure: three configurations (1, 2, 3 solenoids), three tables, three runs each, bare bench solenoids on the rig |
| D56 | Fuse | Slow-blow bank fuse selected analytically from measured currents and the official Littelfuse 218 datasheet I²t (no destructive fuse test). Working candidate 1.25 A: opens on one stuck coil (362%) and passes three coils once the fire pulse (≤ ~30 ms) or effective drive (≤ ~22 V at 50 ms) is bounded |
| D57 | Flipper hold | No firmware max-hold timer — MPF and OPP impose none, and ball trapping requires an indefinite hold. Use the minimum reliable hold PWM; characterize with a 60 s hold run (≥ 5× an expected game-play trap) plus a qualitative touch / IR heat check. Fixed-voltage PWM is self-limiting (no thermal runaway). Formal thermal measurement reserved only if the heat check is questionable |

## 4. Work done

| Item | Detail |
|---|---|
| Solenoid test card | `test_solenoid_heating.md` renamed to `test_solenoid_current.md` (20261208-01); all temperature tests removed; restructured to three current-only configurations; fuse-selection tasks added; metering clarified (CL800 clamp = total on the +24 V feed, Fluke 177 in series in one coil lead = per-solenoid) |
| Data log workbook | `test_data_log_20261208-01.xlsx` created (Setup tab + 1/2/3-solenoid tabs); committed beside the test card; also saved to the Air project folder and delivered to Scott |
| README | System common components tests table updated for the renamed card and the workbook |
| Fuse analysis | Official Littelfuse 218 I²t values verified from the Littelfuse datasheet; the published table is non-monotonic between 1.6 A and 2 A; 1.25 A candidate established |

## 5. Limits and deferred items

| Item | Detail |
|---|---|
| Rig | Not built; test firmware not written |
| Bare solenoid | Config 1 "hold" = plunger seated, not a loaded flipper bat; true loaded-flipper minimum hold needs the flipper mechanism |
| Fuse rating | 1.25 A is a candidate; confirmed against measured Config 3 (pass) and Config 1 (trip) currents |
| DC-05 card | Its "total coil current ≤ 10 A" result is superseded in principle by the worst-case current approach; DC-05 lift card not rewritten this session |
| Fuse DC rating | The Littelfuse 218 datasheet lists no DC voltage rating (open safety item, Electrical Master) |

## 6. Next session

Open items in section 1. Build the rig (three driver boards) and test firmware; run the three configurations and record currents; finalize the fuse rating.
