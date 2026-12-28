# Pinball Session Notes

**Revision:** pinball_session_notes_20261228-02
**Date:** 2026-12-28
**Status:** DC-04 Flipper assembly rubber changed to rings cut from silicone tubing. Ring cutting jig concept frozen. OI-27 added. Session closed.

## 1. Open Items

| ID | Deliverable | Owner | Status | Blocked by |
|---|---|---|---|---|
| OI-01 | Move DC-07 Drop target 4-blade (inline) Hall perf board fire LED downstream of D1 | Scott | Open | — |
| OI-15 | Remove DP-21 Exit button and DP-22 Volume control from the Device Registry graphic (`system/drawings/device_registry.svg`) at the next registry update | Scott | Open | — |
| OI-16 | Supply the remaining Hall perf board CAD files as `dc-06_drop_target_hall_perf_bd.<ext>` and `dc-07_...` (DC-05 supplied) | Scott | Open | — |
| OI-27 | Perform the previously planned test of the 3 purchased COTS pinball bumper rings to characterize their properties, then evaluate which McMaster-Carr o-rings are required for similar game-play action | Scott | Open | — |

Added: OI-27. None removed.

## 2. Scope

Find a ring for the DC-04 Flipper assembly bat (perimeter 134 mm) and a way to cut it.

## 3. Decisions

| ID | Tag | Decision |
|---|---|---|
| D173 | Flipper rubber | Scott: rings cut from McMaster-Carr silicone tubing 5236K249 replace the 8780N116 bumper strip |
| D174 | Flipper body text | Scott: README reads "3D printed PETG bat with metal shaft epoxied into receiving hole"; other sub-parts dropped until the CAD design, then re-visit |
| D175 | Cutting jig | Scott: freeze the jig concept for now; include it in the DC-04 README Mechanical section |
| D176 | BUY list | Scott: keep the 8780N116 row, pointing to 5236K249 as the replacement |

## 4. Work this session

- DC-04 Flipper assembly `README.md` 20261228-01: Body and Rubber moved to Mechanical, ring fabrication concept and sketch added.
- New `dc-04_flipper_assembly_band_cutting_jig.svg` 20261228-01.
- `buy_list.xlsx` 20261228-01: 5236K249 added (1 ft); 8780N116 quantity set to 0 and marked replaced.

## 5. Next session

- OI-27, then one McMaster-Carr order: 1173N227 o-ring (MD-01P, MD-01Q; not ordered per the BUY list) and 5236K249 tubing.
- DC-04 Flipper assembly CAD design and prototype.

## 6. Limitations

- The ring fit, stretched width and thickness are estimates; no ring has been fitted or tested.
- The jig is a sketch only. The razor blade size is assumed (39 x 19 mm, 4 mm spine).
- The sizes of the received COTS bumper rings are not verified.
