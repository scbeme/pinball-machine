# Pinball Session Notes

**Revision:** pinball_session_notes_20261215-01
**Date:** 2026-12-15
**Status:** Repository clean-up and rig/Hall design session. One coil test rig drawing with the coil wiring corrected; static file names everywhere (no `draft_` or `interim_` prefixes); one common Hall board schematic for DC-05, DC-06 and DC-07; dashboard status now read from an in-file line. Published as PRs #93 to #97 and Release v2026.12.15.1.

## 1. Open Items

| ID | Deliverable | Owner | Status | Blocked by |
|---|---|---|---|---|
| OI-01 | Move DC-07 Drop target 4-blade (inline) Hall perf board fire LED downstream of D1 | Scott | Open | — |
| OI-03 | Record DP-28B CobraPin SweetLED pin numbers; confirm whether a processor board ships with it and a third host USB port. Open until 100% resolved | Claude | Open | Cobra Amusements pinout |
| OI-14 | Define optimum shooter plunger (ML-01) inside spring for the 22 mm ball (lighter inner spring) | Claude | Open | — |
| OI-15 | Remove DP-21 Exit button and DP-22 Volume control from the CAD / Device Registry graphic (`system/drawings/device_registry.svg`) at the next registry update | Scott | Open | — |

**OI changes this session:** none approved. Proposed diff for Scott's approval (not applied):

| Proposed | Deliverable | Owner | Status | Blocked by |
|---|---|---|---|---|
| Add OI-16 | Supply the remaining Hall perf board CAD files as `dc-06_drop_target_hall_perf_bd.<ext>` and `dc-07_...` (DC-05 supplied and uploaded; Claude reminds Scott to fix names on submit) | Scott | Open | — |
| Add OI-17 | Bench test the 1-blade and 7-blade Hall perf boards (card `test_hall_perf_bd_bench.md`; 4-blade done) | Scott | Open | OI-16 |
| Add OI-18 | Show the R2 power rating (1/2 W) on the rig drawing | Scott | Open | — |

## 2. Session scope

Cleaned up the coil test rig drawings (one drawing only), made file names static, added the repository rules that follow from that, merged the Hall circuit drawings into one common schematic, corrected the coil wiring on the rig drawing, and brought the dashboard in line.

## 3. Decisions

| ID | Tag | Decision |
|---|---|---|
| D102 | Rig drawing | `test_solenoid_current_rig_interconnect.png` is the only coil test rig drawing. The two older rig files were removed at Scott's request (PR #93). |
| D103 | File rules | Static names, one file per item, new-file check before adding a file, and Claude never deletes repository files unless Scott requests (duplicates are reported). A file Scott supplies with a reverse-date suffix is stored without it; the original name is recorded inside the file (`.md`, `.xlsx`, `.svg`) or in the commit message and linking document (`.png`, STEP, others). |
| D104 | No status prefix | No `draft_` or `interim_` in any file name. In Progress is a `Status: In Progress` line inside the file; revisions are annotated inside each file. 14 files renamed; `scan.py` reads the line and rejects the prefixes. |
| D105 | Hall board | One common schematic, `hall_board_schematic.svg` (CH1 to CH7, US5781 shown, A3144 + 1N5817 as an alternate-part note; the current DC-07 4-blade board uses the A3144). It is the Schematic of DC-05, DC-06 and DC-07 on the dashboard (one status; validated by Scott). Scott supplies three perf board CAD files, one per device. One test card, `test_hall_perf_bd_bench.md`, covers the 1-, 4- and 7-blade configurations; `v2` (a marker label on the 4-blade board) is dropped. |
| D106 | Rig LED | R6 stays 1 kΩ with D3 (green-dome LED, 1 kΩ worked on the WS2812B rig). No design change. |
| D107 | Rig coil wiring | Terminal 1 = MOSFET source and GND*, terminal 2 = drain, flyback anode and coil low side, terminal 3 = +24 V, flyback cathode and coil high side (the earlier drawing tied the coil across the supply). Flyback diode is D2, UF4007 (ultrafast), replacing the 1N4007. A note says to add a coil by repeating the circuit to the right of the yellow dashed line. |
| D108 | Test file names | `test_data_log_20261208-02.xlsx` renamed `test_data_log.xlsx`; the two Hall bench circuit SVGs carry their card stems (`test_us5781_hall_effect_detect_distance_circuit.svg`, `test_hall_4x4_magnet_detect_circuit.svg`). |
| D109 | DC-05 Hall perf board | Layout image uploaded as `devices/drop_targets/dc-05_drop_target_bank_side-by-side/dc-05_drop_target_hall_perf_bd.png` (supplied as `dc-05_drop_target_perf_board.png`; in-drawing rev 20261215). PR #98, Release v2026.12.15.2. |
| D110 | DC-07 Hall perf board photos | The three existing photos (4-blade board) moved from the shared test folder to the DC-07 folder as `dc-07_drop_target_hall_perf_bd_photo_top.png`, `_photo_bottom.png`, `_photo_bottom_detail.png`. The re-sent photos duplicated them and were not added. Scott said "dc-05"; the photos show the DC-07 board, so the DC-07 name was used (to confirm). |

## 4. Document revisions

| Document | Revision / action |
|---|---|
| `.github/github_workflow.md` | 20261215-04 — static names, one file per item, new-file approval, repository deletions rule, reverse-date names, no status prefix, Status in files, Revision notes in files, shared schematic rule, perf board file names |
| `README.md` | Names-are-static wording |
| `system/system_common_components/tests/test_solenoid_current.md` | 20261215-04 — one rig drawing, corrected coil wiring, UF4007 flyback, add-a-coil note |
| `system/system_common_components/tests/test_solenoid_current_rig_interconnect.png` | Replaced in place (rev 20261215); previously `draft_solenoid_rig_interconnect.png` |
| `system/system_common_components/tests/test_data_log.xlsx` | Renamed (rename only) |
| `system/system_common_components/README.md` | 20261215-01 — link fix |
| `devices/drop_targets/common_components/hall_board_schematic.svg` | Renamed from `interim_hall_board_schematic.svg` and redrawn: CH1 to CH7, 1/4/7-blade notes, A3144 + 1N5817 alternate (rev 20261215-01) |
| `devices/drop_targets/common_components/tests/test_hall_perf_bd_bench*` | Eight files moved from DC-07 tests, `v2` dropped; card revision 20261215-01 with 1-, 4- and 7-blade steps (only 4-blade results) |
| `devices/drop_targets/common_components/README.md`, `dc-05_`, `dc-06_`, `dc-07_` READMEs | 20261215-01 — link to the common Hall schematic |
| 14 files renamed without `draft_` or `interim_` | `devices/ball_path_sensing/dc-03_...`, `devices/flippers/dc-04_...`, `devices/slingshots/dc-02_...` `control_logic.md`; `schematic.svg` in DP-28, DC-06 and lights common components; DP-28 bench drawings and photo; four `system/drawings/` SVGs; links and revision IDs updated |
| `dashboard/scan.py`, `dashboard/dashboard.js`, `dashboard/data.json` | Status from the in-file line; `hall-schematic` shared item for DC-05/06/07; `draft_`/`interim_` names fail the scan |
| `devices/drop_targets/dc-05_drop_target_bank_side-by-side/README.md`, `dc-05_drop_target_hall_perf_bd.png` | README 20261215-02; layout image added |
| `devices/drop_targets/dc-07_drop_target_bank_inline/README.md`, three `dc-07_drop_target_hall_perf_bd_photo_*.png` | README 20261215-02; photos moved and renamed |
| `devices/drop_targets/common_components/tests/test_hall_perf_bd_bench.md` | 20261215-03 — DC-05 layout link, photo links |

## 5. Limits and carry-forward

| Item | State |
|---|---|
| Hall perf board CAD | DC-05 uploaded (PR #98); DC-06 and DC-07 files to be supplied by Scott (proposed OI-16) |
| Hall bench tests | 1-blade and 7-blade not run (proposed OI-17) |
| DC-06 connection drawing | `schematic.svg` still shows an inline 1-channel Hall block; the common schematic is the reference |
| Rig drawing | R2 power rating (1/2 W) not shown (proposed OI-18); the PNG is a 1682 × 1564 screenshot export; the 24 V bus runs off the right edge crossing the coil wires without a junction |
| D3 emitter | Unknown inside the green dome; R6 left at 1 kΩ by decision |
| Publish | Held PRs #94 to #97 merged at session end; Release v2026.12.15.1 |
