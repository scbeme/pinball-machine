# Pinball Session Notes

**Revision:** pinball_session_notes_20261227-02
**Date:** 2026-12-27
**Status:** The coil bank fuse test ran on the test rig. CobraPin F1 to F3 are set to T1.6A (Littelfuse 218), provisional. Session closed.

## 1. Open Items

| ID | Deliverable | Owner | Status | Blocked by |
|---|---|---|---|---|
| OI-01 | Move DC-07 Drop target 4-blade (inline) Hall perf board fire LED downstream of D1 | Scott | Open | — |
| OI-15 | Remove DP-21 Exit button and DP-22 Volume control from the Device Registry graphic (`system/drawings/device_registry.svg`) at the next registry update | Scott | Open | — |
| OI-16 | Supply the remaining Hall perf board CAD files as `dc-06_drop_target_hall_perf_bd.<ext>` and `dc-07_...` (DC-05 supplied) | Scott | Open | — |

No items added or removed (Scott approved, 2026-12-27).

## 2. Scope

Run the coil bank fuse test and record the result.

## 3. Decisions

| ID | Tag | Decision |
|---|---|---|
| D162 | Worst case | Scott: 4 coils firing together is the worst case in every fuse, power and test calculation |
| D163 | Opening time | Scott: about 5.4 s on the stuck coil current test is accepted at this stage (the 4 s limit was Claude's assumption) |
| D164 | Re-verification | Scott: the fuse test is re-verified on the operational machine prototype with the actual power supply and CobraPin boards |
| D165 | Fire hazard | Scott: no noticeable solenoid heat by touch in the pulse tests; T1.6A meets the no-fire-hazard requirement |
| D166 | BUY list | Scott: add the Littelfuse 218 T1.6A fuse |
| D167 | Rating | Scott: CobraPin F1 to F3 are T1.6A (Littelfuse 218), provisional |

## 4. Results (BOJACK T1.6AL250V)

| Test | Result |
|---|---|
| 1: 2 coils, 10 pulses of 130 ms | Pass (fuse intact) |
| 2: fuse alone on the bench supply | Opened at about 5.4 s |
| 3: one coil stuck on through the fuse (video) | Opened at about 5.7 s; coil warm; no smell, smoke or discoloration |
| 3: first coil (no video, qualitative) | Opened about 2 s later (recollection); coil hot; slight odor; works normally afterwards |

Full record: `test_coil_bank_fuse.md` 20261227-07.

## 5. Work this session

- Coil bank fuse test card revised and results recorded (PRs #122 to #127).
- BUY list: Littelfuse 218 T1.6A, quantity 10; the earlier bank fuse line now covers F4 only (PR #128).
- Electrical Master, device READMEs, control logic and the DC-05 test card show F1 to F3 as T1.6A, provisional (PR #129).

## 6. Next session

Scott: back to design, starting with one of these.

| Option | Content |
|---|---|
| A | DC-04 Flipper assembly design focus. Check first: CobraPin F1 carries DC-04A and DC-04C (about 1.33 A total coil current with both holding; current through the fuse not measured) plus the pop bumpers, DB-01 Scoop/hole and DB-03 Ball trough coils; T1.6A survival is not verified |
| B | Functional test of the DC-05 Drop target bank (7 blades) with 3 solenoids (`test_drop_target_7blade_three_solenoid_lift.md`) |

Carried from notes 20261227-01: choose 10 A or 15 A for the DP-29 24 V coil supply; confirm BUY list unit-price estimates; select the C14 inlet module and set F_AC; draft the CobraPin F4 bench test card (new file; needs Scott's approval); set F_5V_LED and F_5V_LOGIC fuse ratings after the F4 test.

## 7. Limitations

- Rig test with a bench supply and BOJACK fuses; the Littelfuse part has not been tested.
- Normal play survival is not verified. Calculated: 4 coils at 32 ms on one fuse is 40 % of the melting value, under 1,000 firings.
- A coil left on at reduced PWM (hold level) is not protected by the fuse. OPP watchdog behaviour is not verified.
- The BUY list unit price for the Littelfuse fuse is an estimate.
