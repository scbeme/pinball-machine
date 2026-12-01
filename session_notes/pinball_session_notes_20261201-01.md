# Pinball Session Notes

**Revision:** pinball_session_notes_20261201-01
**Date:** 2026-12-01

## 1. Open Items

| ID | Deliverable | Owner | Status | Blocked by |
|---|---|---|---|---|
| OI-01 | Move DC-07 Drop target 4-blade (inline) Hall perf board fire LED downstream of D1 | Scott | Open | — |
| OI-03 | Submit the SweetLED expansion board documentation request on the Pinside forum, 2026-12-02 | Scott | Open | — |

No Open Items changes this session. OI-01 and OI-03 carried forward unchanged; OI-08 was closed 2026-11-30. The rig diagram work is bench tooling (admin), not a machine form-fit-function change.

## 2. Session scope

Solenoid bench-rig diagrams: a common-components perf board, the single-coil driver board (rev16), and the common-to-board-1 interconnect. Drafts for the solenoid bench rig; no machine design change.

## 3. Decisions (rig tooling, draft)

| ID | Tag | Decision |
|---|---|---|
| D49 | Test rig | Modular solenoid driver bench rig: one common-components perf board feeds repeated single-coil driver boards (rev16 DC-06 cell), daisy-chained. Common board holds the fused +24 V supply entry (F1: 10 A for 3 boards, 6.3 A for 2, 4 A for 1), C1 2200 µF 50 V bulk, a fuse-good LED (R11 2.2 kΩ + green D5), the JT_T Fluke 177 total-coil-current jumper (jumper fitted normally, replaced by the Fluke A leads to read total current), and a single-point GND★ star. 24 V terminals are 0.2″/5.08 mm; the logic-GND (J_LG, Blue Pill GND + GNDREF) terminal is 0.1″/2.54 mm. C1 and the fuse-good LED tap +V before JT_T so the Fluke reads coil current only. |
| D50 | Test rig | Common board J_OUT connects to driver board-1 J1: coil-common +24 V → J1 C2, GND★ → J1 C8. Solenoid-1 (JF-1039B) connects to J1 coil+ (C4) and coil DRN (C6). Netlist verified: +24 V → C2 → board +24 V rail → coil+ (C4) → Solenoid-1 → coil DRN (C6) → Q1 drain → Q1 source → GND★ (C8) → common GND★; D2 flyback across the coil; gate from the Blue Pill at J2. |

## 4. Work done

| Item | PR / Release |
|---|---|
| Three solenoid-rig diagrams added to `system/system_common_components/tests/`: common-components board (`draft_solenoid_rig_common_board_top.svg`), single-coil driver board rev16 (`draft_solenoid_rig_driver_board_top.png`), and the common-to-board-1 interconnect (`draft_solenoid_rig_interconnect.svg`) | PR / Release recorded at publish |

## 5. Limits and deferred items

| Item | Detail |
|---|---|
| Rig diagrams | Drafts; not bench tested |
| Fuse ratings | F1 values (10 A / 6.3 A / 4 A for 3 / 2 / 1 boards) are starting values, bench-confirmed later; 6.3 A is the standard 5×20 mm value between the 4 A and 10 A points |
| Driver board image | rev16 is an existing PNG export (no SVG source on hand); committed as PNG per Scott |
| Bleed-down | R11 + D5 incidentally bleed C1 but only to the LED forward voltage (~1.8 V), τ ≈ 5 s; at 24 V C1 is not a shock hazard. No dedicated C1 bleeder added (would be a circuit change) |

## 6. Next session

Open items in section 1. OI-03 is dated 2026-12-02.
