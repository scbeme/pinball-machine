# Pinball Session Notes

**Revision:** pinball_session_notes_20261216-01
**Date:** 2026-12-16
**Status:** Audited the coil test rig against the actual CobraPin `SOLENOID.sch` (cobra18t/cobrapin v2.01). Corrected the gate network and a 3-pin terminal short, upgraded the flyback to a UF4007 pair, re-uploaded the rig drawing (rev 20261216, same static name), revised the solenoid current test card (rev 20261216-01), and documented the on-board bank fuses in the DP-28 Controller board README. Published this session; Release v2026.12.16.1.

## 1. Open Items

| ID | Deliverable | Owner | Status | Blocked by |
|---|---|---|---|---|
| OI-01 | Move DC-07 Drop target 4-blade (inline) Hall perf board fire LED downstream of D1 | Scott | Open | — |
| OI-15 | Remove DP-21 Exit button and DP-22 Volume control from the Device Registry graphic (`system/drawings/device_registry.svg`) at the next registry update | Scott | Open | — |
| OI-16 | Supply the remaining Hall perf board CAD files as `dc-06_drop_target_hall_perf_bd.<ext>` and `dc-07_...` (DC-05 supplied; Claude reminds Scott to fix names on submit) | Scott | Open | — |

**OI changes this session:** none. The fuse blow verification and fuse-size determination are bench-test tasks and are not tracked as Open Items.

## 2. Scope

Design review of the coil test rig (`test_solenoid_current_rig_interconnect.png`) against the CobraPin controller coil channel, driven by the CobraPin KiCad schematic rather than the test card text. Rig drawing and test card corrected; DP-28 Controller board README updated for the on-board bank fuses.

## 3. Decisions

| ID | Tag | Decision |
|---|---|---|
| D117 | Gate network | Rig gate network corrected to mirror the CobraPin coil channel (`SOLENOID.sch`, v2.01): 100 Ω gate series, one 10 kΩ gate pulldown, 1 kΩ + LED indicator. The spurious 100 kΩ gate-to-source (R8) — which is not in the CobraPin design — was deleted and the 10 kΩ moved to the gate as the pulldown. |
| D118 | Terminal short | A wire bridging the 3-pin output terminal top pin (MOSFET source / GND*) and middle pin (drain / COIL−) was deleted; it shorted drain to source and would have held the coil energized regardless of the gate. Correct nets: top = source / GND*; middle = drain, COIL−, flyback anode; bottom = +24 V, COIL+, flyback cathode. |
| D119 | Flyback | Flyback upgraded to two UF4007 in parallel (D2 ‖ D4). A single UF4007 (1 A average) is under-rated at the worst-case freewheel current (~1.15 A at 50% hold duty, calculated upper bound); the pair gives margin. UF5408 (3 A) not on hand. |
| D120 | Rig drawing | `test_solenoid_current_rig_interconnect.png` re-uploaded as rev 20261216 (same static name): terminal short removed, inline +24 V ON-OFF switch added, meters labelled (Fluke 177 "Coil Current", CL800 "Supply Current"), 10 kΩ gate pulldown, D2 ‖ D4 flyback pair. |
| D121 | Test card | Test card revised to rev 20261216-01: redundant driver/flyback component text removed (the rig drawing is the single source of truth — no-redundancy rule); a destructive fuse blow verification added (cement resistor ≈5.1 Ω/≥100 W emulates a stuck coil so no solenoid is destroyed, fault applied via the inline +24 V switch, 3 fuses); machine bank-fuse rating deferred until the solenoid firing data is in hand; safe time-to-open to be specified when testing is complete. |
| D122 | DP-28 fuses | DP-28 Controller board README now documents the on-board bank fuses (5×20 mm slow-blow holders F1–F3 plus F_SENS/F4), since they are located on the CobraPin PCB; rating per the solenoid current test (TBD). |
| D123 | 18 AWG | 18 AWG re-confirmed adequate for the pulse-fire coils (existing decision, Electrical Master): the ~13.6 A 3-coil figure is a brief fire pulse at low duty, not a continuous current. No change. |

## 4. Limitations

- Machine bank-fuse rating and the safe time-to-open are set from bench data that is not yet collected.
- Worst-case flyback freewheel current (~1.15 A) is a calculated CCM upper bound; JF-1039B coil inductance is unknown, so the true value comes from the bench test.
- IRLZ44NPbF Rds(on) at the 3.3 V logic gate drive is not on the datasheet (spec'd at 4/5/10 V); exact MOSFET dissipation is estimated, not confirmed.
