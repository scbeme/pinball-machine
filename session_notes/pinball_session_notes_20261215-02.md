# Pinball Session Notes

**Revision:** pinball_session_notes_20261215-02
**Date:** 2026-12-15

## 1. Open Items

| ID | Deliverable | Owner | Status | Blocked by |
|---|---|---|---|---|
| OI-01 | Move DC-07 Drop target 4-blade (inline) Hall perf board fire LED downstream of D1 | Scott | Open | — |
| OI-15 | Remove DP-21 Exit button and DP-22 Volume control from the CAD / Device Registry graphic (`system/drawings/device_registry.svg`) at the next registry update | Scott | Open | — |

**OI changes this session (Scott):** OI-03 DP-28B CobraPin SweetLED pin numbers closed; OI-14 ML-01 shooter plunger inside spring deleted. OI-16 to OI-18 remain proposed in notes 20261215-01, not yet approved.

## 2. Work

- DP-28B CobraPin SweetLED board photo and silkscreen image added to `devices/controllers_power/dp-28_controller_board/drawings/`; pin numbers recorded in the DP-28 Controller board README; OI-03 references removed from the Electrical Master and DB-03 Ball trough README.
- DP-27 Host computer connections and selected part names added to the System architecture diagram; DP-28B inputs (DB-03 Ball trough, DP-03 Spinner, DP-04 Tilt sensor) matched to the Electrical Master; DP-28B USB and power TBDs closed in the system electrical schematic and DP-28 Controller board README.
- Added a permanent self-powered maintenance USB hub on the DP-27 host's 4th USB-A port (carries the EG STARTS encoder plus a free maintenance port); the three OPP serial links stay on direct host ports. Documented in the System architecture diagram, DP-27 Host computer README and Electrical Master. (Approved by Scott in chat.)
- Registered the maintenance hub as DP-42 USB hub (System tier, qty 1) in the Device Register and dashboard (data.json), with a device README in devices/display_audio_host/dp-42_usb_hub/ and a buy_list row; architecture diagram box and DP-27/Electrical Master references updated to the DP-42 name. (Approved by Scott in chat; name "USB hub".)
