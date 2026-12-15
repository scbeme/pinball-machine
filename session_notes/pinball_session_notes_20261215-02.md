# Pinball Session Notes

**Revision:** pinball_session_notes_20261215-02
**Date:** 2026-12-15
**Status:** Second session of the day. Closed OI-03 (DP-28B SweetLED pin numbers recorded from photos); deleted OI-14. Added the DP-27 host USB connection map and part names to the architecture diagram, matched DP-28B inputs to the Electrical Master, and added a permanent self-powered maintenance USB hub, registered as DP-42. Published as PRs #101 to #104 and this session's notes; Release v2026.12.15.5.

## 1. Open Items

| ID | Deliverable | Owner | Status | Blocked by |
|---|---|---|---|---|
| OI-01 | Move DC-07 Drop target 4-blade (inline) Hall perf board fire LED downstream of D1 | Scott | Open | — |
| OI-15 | Remove DP-21 Exit button and DP-22 Volume control from the Device Registry graphic (`system/drawings/device_registry.svg`) at the next registry update | Scott | Open | — |
| OI-16 | Supply the remaining Hall perf board CAD files as `dc-06_drop_target_hall_perf_bd.<ext>` and `dc-07_...` (DC-05 supplied; Claude reminds Scott to fix names on submit) | Scott | Open | — |

**OI changes this session (approved by Scott):** OI-03 closed; OI-14 deleted; OI-16 carried from last session's proposal (now approved); OI-18 approved with the 2 × 4.7 kΩ parallel solution and closed this session (drawing uploaded, D116); OI-17 (bench test 1/7-blade Hall boards) not added — bench-test items are not tracked as Open Items.

## 2. Scope

Recorded the DP-28B CobraPin SweetLED pin numbers from supplied photos, documented the DP-27 host USB connection map and selected part names, and added a permanent maintenance USB port (registered device DP-42).

## 3. Decisions

| ID | Tag | Decision |
|---|---|---|
| D111 | OI-03 / OI-14 | DP-28B CobraPin SweetLED pin numbers recorded from a pinside board photo and a silkscreen image (stored in `devices/controllers_power/dp-28_controller_board/drawings/`); processor and USB-C are on the board. OI-03 closed, OI-14 deleted. (PR #101) |
| D112 | Architecture diagram | DP-27 host USB connections (4 USB-A, HDMI, 3.5 mm audio) and selected part names (Beelink Mini S12 N95, CobraPin Controller, CobraPin SweetLED, EG STARTS encoder) added. DB-03 Ball trough, DP-03 Spinner and DP-04 Tilt sensor shown on DP-28B per the Electrical Master; host OS marked TBD; Power box corrected to DP-13 feeding host, monitor and speakers. SweetLED USB-C / host-powered TBDs closed. (PR #102) |
| D113 | Maintenance USB | Permanent self-powered USB hub on host USB-A port 4, carrying the EG STARTS encoder plus a free maintenance port, so a keyboard/mouse/flash drive can be connected for setup and service without unplugging a proven link. The three OPP serial links (DP-28A boards 0/1, DP-28B) stay on direct host ports so the hub does not reorder their serial device paths. A passive USB Y-splitter will not run two data devices; a hub controller is required. (PR #103) |
| D114 | DP-42 | The maintenance hub is registered as DP-42 USB hub (System tier, qty 1) with a device README and a `system/buy_list.xlsx` row. (PR #104) |
| D115 | R2 on rig drawing | R2 (2.2 kΩ, D1 power-on LED, ~0.22 W across the 24 V rail) exceeds a 1/4 W part. It will be built as 2 × 4.7 kΩ 1/4 W in parallel (2.35 kΩ, ~0.10 W each, LED current ~9.3 mA). Scott applies this to the rig drawing (OI-18). |

| D116 | OI-18 closed | Rig drawing rev 20261215-01 uploaded: R2 power-on LED resistor replaced by R2 ‖ R9, two 4.7 kΩ 1/4 W in parallel (2.35 kΩ, ~0.10 W each), so no 1/2 W part is needed and the R8 designator (100 kΩ gate-to-source) is no longer duplicated. Test card updated to rev 20261215-05. OI-18 closed. |

## 4. Limitations

- With all four host USB-A ports assigned (two CobraPin processors, SweetLED, and the maintenance hub carrying the encoder), the maintenance hub's free port is the only path for a keyboard/mouse during setup. A self-powered hub is specified so hub current does not load the host port.
