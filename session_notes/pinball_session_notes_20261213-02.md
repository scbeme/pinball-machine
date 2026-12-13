# Pinball Session Notes

**Revision:** pinball_session_notes_20261213-02
**Date:** 2026-12-13
**Status:** UI design session. Defined the host + monitor user interface, the cabinet control set and its USB path, the master-power and shutdown sequence, and documented both as SYSTEM-level drawings. DP-21 Exit button and DP-22 Volume control retired. Published to `main`.

## 1. Open Items

| ID | Deliverable | Owner | Status | Blocked by |
|---|---|---|---|---|
| OI-01 | Move DC-07 Drop target 4-blade (inline) Hall perf board fire LED downstream of D1 | Scott | Open | — |
| OI-03 | Record DP-28B CobraPin SweetLED pin numbers; confirm whether a processor board ships with it and a third host USB port. Open until 100% resolved | Claude | Open | Cobra Amusements pinout |
| OI-14 | Define optimum shooter plunger (ML-01) inside spring for the 22 mm ball (lighter inner spring) | Claude | Open | — |
| OI-15 | Remove DP-21 Exit button and DP-22 Volume control from the CAD / Device Registry graphic (`system/drawings/device_registry.svg`) at the next registry update | Scott | Open | — |

**OI changes this session:** OI-15 added (CAD removal of DP-21 Exit button and DP-22 Volume control from the Device Registry graphic, approved by Scott 2026-12-13). Theme accent pairs and the playfield lower-field background stay deferred to the playfield-graphic design task (a final design task); they are not Open Items (Scott).

## 2. Session scope

Settled the user interface design: the DP-27 host plus DP-25 monitor are the primary UI (MPF + GMC on-screen menus with an on-screen cursor and a button legend — nothing memorized). Reduced the cabinet UI to a joystick plus one Enter button plus two scenario-action buttons, all on one USB encoder (the EG STARTS kit). Retired the separate Exit button and Volume control. Defined the one-switch master power and the graceful host-shutdown sequence. Captured the UI as two SYSTEM-level drawings on the dashboard.

## 3. Decisions

| ID | Tag | Decision |
|---|---|---|
| D94 | UI model | The DP-27 Host computer + DP-25 Display monitor are the primary UI (MPF + GMC). Every screen shows an on-screen cursor and a button legend; nothing is memorized. |
| D95 | UI controls | DP-23 Monitor menu joystick highlights the on-screen menu choice (Control name: Joystick); DP-12 Game setup/start button enters it and acts as Start from Attract (Button-1, Enter/Select); DP-20 Programmable button are two scenario-action buttons (Button-2, Button-3). All four connect to the host through the EG STARTS kit USB encoder (one USB gamepad); the CobraPin board-0 J2 inputs for DP-12/DP-20 are the fallback. DP-09 Flipper buttons stay on DP-28 for local coil fire and are not overloaded for menus. |
| D96 | Retired controls | DP-21 Exit button deleted — quit/back is an on-screen menu choice confirmed with Button-1. DP-22 Volume control deleted — volume is an on-screen setting (GMC master level) adjusted with the joystick. |
| D97 | Master power | DP-13 Master power switch is the single machine master: one ON energizes the whole machine (DP-29 24 V, DP-30 5 V, DP-27 host, DP-25 monitor, DP-26 speakers). The host is shut down on-screen ("safe to power off") before DP-13 is turned OFF, so host storage is not cut while running. |
| D98 | Button lighting / colors | The EG STARTS kit button LEDs are constant-on (not host-controlled) — simpler; this closes the earlier lamp-control question. Button colors default to the kit's supplied colors (red / yellow / blue / green / white); no separate button-color spec. |
| D99 | BUY list | The EG STARTS 1-player arcade kit (Amazon ASIN B01M2X88QP, ~$22) is the source for DP-23 joystick + DP-12 Button-1 + DP-20 Button-2/3, kept as separate line items so a kit failure means swapping one part. DP-21 and DP-22 rows removed. |
| D100 | UI drawings | Two SYSTEM-level drawings added — `ui_functional_diagram.svg` (control-to-host architecture) and `ui_game_timeline.svg` (power-ON to power-OFF UI flow) — placed in System → Function & Design Inputs, after the Architecture block diagram. |
| D101 | Hall + opto sourcing | US5781 Hall grade for the build is **EUA** (TO-92, −40 to 85 °C) — same AAA-000 magnetic option as the bench-tested LUA, so BOP/BRP (7/12/15 and 3.5/7.5/10 mT) are identical; only the temperature range differs (ample indoors). LUA is 16-week lead at Mouser, EUA in stock. DB-03 opto confirmed Mouser-stocked: Everlight **IR204/H60** emitter + **PT204-6C** phototransistor (the earlier IR204/H16/L10 is a DigiKey-only line). |

## 4. Document revisions

| Document | Revision / action |
|---|---|
| `system/machine_master.md` | 20261213-01 — Electrical items 6 (System power) and 7 (User interface) added; UI drawings referenced under System architecture; DP-21 and DP-22 removed from the Device Register |
| `system/electrical_master.md` | 20261213-01 — DP-21/DP-22 removed from inputs and budget; User-interface-inputs note (kit USB path + CobraPin fallback); AC feeds switched by DP-13; pin-count totals updated (expansion 14, direct inputs 47, spare 19) |
| `system/system_common_components/README.md` | 20261213-01 — DP-21 removed from the generic switch-input list |
| `system/color_palette.md` | 20261213-02 — Button colors deferred row set to kit default colors |
| `devices/controls_tilt/dp-23_monitor_menu_joystick/README.md` | 20261213-01 — joystick nav to host via kit encoder |
| `devices/controls_tilt/dp-12_game_setup_start_button/README.md` | 20261213-01 — Button-1 Enter/Select; kit USB primary, CobraPin fallback |
| `devices/controls_tilt/dp-20_programmable_button/README.md` | 20261213-01 — Button-2/3 scenario actions; kit USB primary, CobraPin fallback |
| `devices/controllers_power/dp-13_master_power_switch/README.md` | 20261213-01 — single machine master; power-off sequence |
| `devices/display_audio_host/dp-27_host_computer/README.md` | 20261213-01 — on-screen shutdown; UI input via kit encoder |
| `devices/controls_tilt/dp-21_exit_button/` | Folder deleted (device retired) |
| `devices/controls_tilt/dp-22_volume_control/` | Folder deleted (device retired) |
| `system/drawings/ui_functional_diagram.svg` | New |
| `system/drawings/ui_game_timeline.svg` | New |
| `system/drawings/draft_system_architecture.svg`, `draft_system_electrical_schematic.svg` | DP-21/DP-22 labels removed |
| `dashboard/data.json`, `dashboard/scan.py` | DP-21/DP-22 device rows removed; sw-schematic label updated; two UI items added to System → Function & Design Inputs (new SYSTEM_ITEMS rules) |
| `system/buy_list.xlsx` | DP-23/DP-12/DP-20 sourced from the EG STARTS kit (separate line items); DP-21/DP-22 rows removed. Marked ordered: EG STARTS kit (×1); Pinball Life order 2026-12-13 — flipper button ×3 (black), pal nut ×3, tilt switch, 1-1/16 in ball, 1"/1-1/4"/2" rings. Purchase List: the two Source columns merged into one Source column. Mouser order marked ordered (US5781 Hall ×15 as EUA grade, IR204/H60 ×7, PT204-6C ×7, ITR9606-F ×3); green LED/330 Ω/10 kΩ inventories updated (now stocked); corrected flipper/pal-nut unit prices |
| `devices/drop_targets/common_components/README.md` | 20261213-01 — Hall grade set to US5781EUA (in-stock; magnetically identical to the bench-tested LUA) |

## 5. Limits and carry-forward

| Item | State |
|---|---|
| Device Registry graphic | `system/drawings/device_registry.svg` is CAD-derived; it still shows DP-21 Exit button and DP-22 Volume control in its ID labels and legend counts. CAD controls geometry and counts, so this is flagged, not reconciled here — Scott removes them in the CAD at the next registry update |
| Firmware / UI build | The MPF menu modes and GMC screens (on-screen cursor, button legend, pause/quit, shutdown command, on-screen volume, high-score initials) are later software work |
| Host OS | TBD (Windows vs Linux); the on-screen shutdown command is OS-dependent but does not block the UI design |
| Dashboard | Two System → Function & Design Inputs items (UI functional diagram, UI game timeline) added under Scott's close-session direction; this is a dashboard-matrix + scan-script change |
