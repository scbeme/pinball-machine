# Pinball Session Notes

**Revision:** pinball_session_notes_20261210-01
**Date:** 2026-12-10

## 1. Open Items

| ID | Deliverable | Owner | Status | Blocked by |
|---|---|---|---|---|
| OI-01 | Move DC-07 Drop target 4-blade (inline) Hall perf board fire LED downstream of D1 | Scott | Open | — |
| OI-02 | Verify all O-ring sizes against CAD circumferences (DC-02 Slingshots 1173N227 + any others) | Claude | Open | Scott's CAD circumferences |
| OI-03 | Verify CobraPin Satellite input count + NEO-wing outputs vs the Satellite design files; confirm SweetLED deletion and DP-28B pin numbers | Claude | Open | Satellite design files |
| OI-04 | DC-03 Outlane save: verify JF-1039B kickback force | Scott | Open | Bench |
| OI-05 | DP-03 Spinner: verify ITR9606-F slot vs flag thickness | Claude | Open | CAD |
| OI-06 | DP-09 Flipper buttons: choose switch element (leaf vs microswitch) | Scott | Open | — |
| OI-07 | Leaf switches: cable tie is 0.4 mm vs the 0.46 mm assumed (~0.66× stiffness); confirm leaf geometry/force | Scott | Open | Bench/CAD |
| OI-08 | Confirm best-match placeholders: DP-12/20/21 buttons, DP-22 volume, DP-23 joystick, DC-01 pop-bumper ring size, DC-04 flipper bearing/hex-shaft sizes | Scott | Open | CAD/selection |
| OI-09 | DB-02 Ball lock: decide inclusion (0–1 desired) | Scott | Open | — |

Open Items OI-02 through OI-09 added this session with Scott's approval (BUY-list audit). OI-01 carried forward.

## 2. Session scope

Build a consolidated BUY list (spreadsheet) by stepping through the Device Register one group at a time, identifying or proposing the parts and quantities per device. Covered Batch 1 (Ball-state devices), Batch 2 (Composite mechanisms) and Batch 3 (Playfield switches/controls). Batch 4 (Lights) and Batch 5 (System) deferred to next session. Several design decisions were made and captured below.

## 3. Decisions

| ID | Tag | Decision |
|---|---|---|
| D65 | BUY-list format/home | 3-tab Excel workbook — Parts Master (source of truth, one row per part×device), Purchase List (consolidated/aggregated, with inventory, qty-to-order, 2 sources, price), By Device (device-page view). Home: `system/buy_list.xlsx` (stable name). `github_workflow.md` §5 updated to record it, superseding "Bill of materials: None" |
| D66 | DB-03 trough sensing | Changed from single inductive to **optical** through-beam IR break-beam, **5 positions** (4 balls + 1 jam). Discrete per position: Everlight IR204/H16/L10 emitter + PT204-6C phototransistor, 180 Ω emitter resistor, 10 kΩ pull-up, on an 8×12 in perfboard. Needs 5 DP-28B inputs (OI-03). EBD baseline is single-ball; 5 supports multiball scenarios |
| D67 | Drop-target Hall sensor | **US5781** (Melexis US5781LUA-AAA-000-BU) — matches the repo's preferred design; D1 = 1N4007 |
| D68 | Hall board J1 | 0.1 in (2.54 mm) pitch, **10-position** terminal (9 used), replacing the repo's 5.08 mm 9-position |
| D69 | DC-01 Pop bumpers | Design: 3D-printed body + **JF-1039B** coil ×3 + DIY cable-tie leaf switch + COTS rubber ring (size TBD) |
| D70 | DC-03 Outlane kickback | Solenoid = **JF-1039B** (from stock); kickback force to be bench-verified (OI-04) |
| D71 | Cable tie actual spec | Houocon AB001, 600 mm × 9.5 mm × 0.4 mm, 600 lb, 30-pack (ASIN B0CMCBM963); 0.4 mm vs 0.46 mm = ~0.66× leaf stiffness (OI-07) |
| D72 | DP-03 Spinner | **Everlight ITR9606-F** slotted optical (alt TCST2103); slot/flag CAD check pending (OI-05) |
| D73 | DP-04 Tilt | **DIY plumb-bob** (digital contact); no analog accelerometer (no analog wing) |
| D74 | Cabinet/host controls | DP-12/20/21 = COTS lighted arcade pushbuttons; DP-22 = USB volume encoder; DP-23 = nav joystick (to host). Best-match placeholders pending cabinet/host design (OI-08) |
| D75 | Board architecture | Delete the **SweetLED** board (RGB-LED driver only); use the **CobraPin Satellite** for switch-input expansion; drive the ~103 WS2812 LEDs from the CobraPin NeoPixel outputs J11/J12. Pending Satellite verification (OI-03) |
| D76 | Inventory captured | GoHz M12 sensor: 4 on hand @ ~$4.98 (NPN NO confirmed, ASIN B0DCMWDJ85, sold in 4-packs). JF-1039B: 24. 1N4007: 50. 180 Ω: 20. Hall board J1 terminal: 10. Flipper rubber 8780N116: 1. Return spring 9665K84: 2. Perfboard: 1 (8×12) |

## 4. Work done

| Item | Detail |
|---|---|
| Buy list | Built `system/buy_list.xlsx` (3 tabs); logged Batches 1–3. Grand total to order ≈ $281 (estimates where noted; GoHz, JF-1039B, spring, 1N4007, 180 Ω, J1 term, perfboard covered by on-hand inventory) |
| Design docs updated | `db-03_ball_trough` (optical), `drop_targets/common_components` (J1 0.1″ 10-pos), `dc-03_outlane_save_gate_deflector` (JF-1039B), `houocon_stainless_cable_tie` (actual spec), `electrical_master` (DP-28B architecture + pin notes, pending OI-03) |
| New device READMEs | `dc-01_pop_bumpers`, `dp-03_spinner`, `dp-04_tilt_sensor`, `dp-12_game_setup_start_button`, `dp-20_programmable_button`, `dp-21_exit_button`, `dp-22_volume_control`, `dp-23_monitor_menu_joystick` |
| Workflow | `github_workflow.md` §5 updated to record `system/buy_list.xlsx` (BOM-location conflict flagged and dispositioned by Scott) |
| Audit | Pre-upload audit confirmed decisions captured and specs documented; flagged the §5 conflict and the unverified items (OI list) |

## 5. Limits and deferred items

| Item | Detail |
|---|---|
| Batches 4 & 5 | Lights (DP-31–41) and System (DP-25–30) not yet on the buy list |
| US5781 stock | Live Mouser stock not verified (Scott had flagged out-of-stock); fallback A1104LUA-T / A3144 noted on the sheet |
| Placeholders | Cabinet buttons, host controls, pop-bumper ring, flipper bearing/shaft sizes are best-match, pending (OI-08) |
| Prices | Most unit prices are estimates calibrated high; confirmed: GoHz, flipper band, spring, Adafruit break-beam reference |

## 6. Next session (quick start)

1. **First task:** verify ALL O-ring sizes against the CAD circumferences Scott provides (OI-02) — confirm DC-02 Slingshots dash 227 (1173N227) and any other O-ring uses.
2. Resolve OI-03 (CobraPin Satellite input verification) so the DP-28B pins and the trough inputs can be finalized.
3. Continue the buy list: **Batch 4 — Lights** (DP-31–41: WS2812B count + wiring/power) and **Batch 5 — System** (DP-25 monitor, DP-26 speakers, DP-27 host, DP-28 controller boards incl. Satellite, DP-29 24 V supply, DP-30 5 V supply).
4. Work the remaining open items (OI-04 through OI-09).
5. Update `system/buy_list.xlsx` inventory / qty-ordered as parts are purchased.
