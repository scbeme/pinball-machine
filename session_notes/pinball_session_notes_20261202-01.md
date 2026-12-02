# Pinball Session Notes

**Revision:** pinball_session_notes_20261202-01
**Date:** 2026-12-02

## 1. Open Items

| ID | Deliverable | Owner | Status | Blocked by |
|---|---|---|---|---|
| OI-01 | Move DC-07 Drop target bank (inline) Hall perf board fire LED downstream of D1 | Scott | Open | — |
| OI-03 | Submit the SweetLED expansion board documentation request on the Pinside forum, 2026-12-02 | Scott | Open | — |

No Open Items changes this session.

## 2. Session scope

Review and publication of Scott's new solenoid bench-rig single-coil driver perf board layout.

## 3. Decisions (rig tooling, draft)

| ID | Tag | Decision |
|---|---|---|
| D51 | Test rig | Scott's layout of 2026-12-02 is the new rig driver board diagram. It replaces the rev16 image at the same path |
| D52 | Test rig | R4 100 kΩ runs from the MOSFET gate to GND★ (source), so the gate stays held off if the GNDREF wire opens. R3 10 kΩ and R5 1 kΩ + D1 return to GNDREF |

## 4. Work done

| Item | Detail |
|---|---|
| `system/system_common_components/tests/draft_solenoid_rig_driver_board_top.png` | Replaced with a PNG rendered from Scott's PDF `pinball22_coil_driver_perf_bd_20261202-01.pdf`. Scott confirmed the layout |

## 5. Limits and deferred items

| Item | Detail |
|---|---|
| Driver board diagram | Draft; not bench tested. Not compared hole by hole with rev16 |
| Interconnect drawing | `draft_solenoid_rig_interconnect.svg` still shows the rev16 board and its J1/J2 positions; D50 pin references apply to rev16 only. Not revised |

## 6. Next session

Open items in section 1.
