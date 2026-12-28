# Pinball Session Notes

**Revision:** pinball_session_notes_20261228-03
**Date:** 2026-12-28
**Status:** Jig and fixture files moved to a device `tooling/` folder. Open Items unchanged. Session closed.

## 1. Open Items

| ID | Deliverable | Owner | Status | Blocked by |
|---|---|---|---|---|
| OI-01 | Move DC-07 Drop target 4-blade (inline) Hall perf board fire LED downstream of D1 | Scott | Open | — |
| OI-15 | Remove DP-21 Exit button and DP-22 Volume control from the Device Registry graphic (`system/drawings/device_registry.svg`) at the next registry update | Scott | Open | — |
| OI-16 | Supply the remaining Hall perf board CAD files as `dc-06_drop_target_hall_perf_bd.<ext>` and `dc-07_...` (DC-05 supplied) | Scott | Open | — |
| OI-27 | Perform the previously planned test of the 3 purchased COTS pinball bumper rings to characterize their properties, then evaluate which McMaster-Carr o-rings are required for similar game-play action | Scott | Open | — |

None added or removed.

## 2. Decisions

| ID | Tag | Decision |
|---|---|---|
| D177 | Tooling folder | Scott: jig and fixture files stay with the device they support, in a `tooling/` folder, apart from device files |

## 3. Work this session

- PR #138, release v2026.12.28.3: jig sketch moved to `devices/flippers/dc-04_flipper_assembly/tooling/`; `github_workflow.md` 20261228-01, `scan.py` and DC-04 `README.md` 20261228-02 updated. Live dashboard verified at build bedf63e.

## 4. Next session

- As listed in session notes 20261228-02, section 5.
