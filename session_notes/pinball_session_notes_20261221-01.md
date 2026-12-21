# Pinball Session Notes

**Revision:** pinball_session_notes_20261221-01
**Date:** 2026-12-21
**Status:** Validated the coil test rig perf board (+24 V power board and three solenoid driver boards) with the Blue Pill disconnected: all tests pass. Tagged 4 coils firing as the design worst case for coil current. Updated the solenoid current test card and the Electrical Master.

## 1. Open Items

| ID | Deliverable | Owner | Status | Blocked by |
|---|---|---|---|---|
| OI-01 | Move DC-07 Drop target 4-blade (inline) Hall perf board fire LED downstream of D1 | Scott | Open | — |
| OI-15 | Remove DP-21 Exit button and DP-22 Volume control from the Device Registry graphic (`system/drawings/device_registry.svg`) at the next registry update | Scott | Open | — |
| OI-16 | Supply the remaining Hall perf board CAD files as `dc-06_drop_target_hall_perf_bd.<ext>` and `dc-07_...` (DC-05 supplied) | Scott | Open | — |

No items added or removed this session.

## 2. Scope

Validate the coil test rig perf board circuits (power board and three solenoid driver boards) before the Blue Pill connects, using the test card's verification procedure, and settle which coil count is the design worst case.

## 3. Decisions

| ID | Tag | Decision |
|---|---|---|
| D149 | Coil current worst case | Scott: the design worst case for coil current is 4 coils firing (3 flipper coils plus 1 ball-struck coil, multiball, 18 A estimated, cap-buffered); single-ball stays 3 coils (13.5 A). The rig tests 3 coils. Test 3 coils, analyze the results, then decide whether the 4-coil case can be derived accurately and what it does to fuse selection (test card Fuse selection, task 1a). Electrical Master Power budget and the solenoid current test card tagged |
| D150 | Perf board validation scope | Scott: the perf board circuits are validated alone, Blue Pill excluded until they pass. New verification steps approved: a power board short check after the drivers join (rail to GND* and rail to GNDREF), and a cross-channel isolation check with all three drivers joined. The 3.3 V gate drive measurement moves to the Blue Pill phase (test card build order step 2). All three drivers are tested at once with a 1 kΩ per coil position and one 180 Ω per gate lead |

## 4. Work this session

- Located the driver channel verification in `system/system_common_components/tests/test_solenoid_current.md` (Parts 1 and 2, results for channel 1 only) and proposed the sequence for drivers 2 and 3.
- Ran the sequence on the perf board with the Blue Pill disconnected: unpowered pin check, power board short check, 12 V powered check (all gates off, then on) and cross-channel isolation. All drivers pass; baseline supply current 3 mA gates off, 40 mA all on, 15 mA for each driver on alone.
- Found a cold solder joint at R1 10 kΩ gate pulldown on driver 1 (G to S read 30 MΩ, then OL); reflowed, and G to S reads about 10 kΩ on all three.
- Noted that a 1 kΩ across the coil terminals reads about 0.7 V on Part 1 readings 3 and 4, so those two run with the coil terminals open. Noted the Fluke 177 lead resistance (0.2 Ω) is subtracted from low-ohm readings.
- Test card rev 20261221-01: Part 1 revised (component names, 6a and 6b split, own ground return), new Part 2 power board short check, Part 3 powered check for all drivers at once, new Part 4 cross-channel isolation, results table, 4-coil annotations (objective 3, Config 3, fuse selection pass case and task 1a, Survive row), build order steps 0a and 2.
- Electrical Master rev 20261221-01: 4 coils (18 A) tagged as the design worst case in the Power budget.
- `dashboard/scan.py`: clean, 0 warnings, after the changes.

## 5. Next session

| Step | Action |
|---|---|
| 1 | Blue Pill phase: build order step 1 (bare Blue Pill over USB-C, `ver`), then step 2 (outputs, 24 V off) including G to S per driver, then step 3 |
| 2 | Config 1, 2 and 3 coil runs; then the 4-coil derivation (task 1a) and its fuse impact |
| 3 | Carried from notes 20261220-01: confirm BUY list unit-price estimates; select the C14 inlet module and set F_AC; draft the CobraPin F4 bench test card (new file; needs Scott's new-file approval); set F_5V_LED and F_5V_LOGIC fuse ratings after the F4 test |

## 6. Limitations

- Part 1 readings 5 and 7 (R7 100 Ω, R1 10 kΩ at the GPIO IN terminal) were not reported and are not recorded; reading 6b about 10 kΩ on all three drivers indicates R1 is connected.
- Reading 8 values (0.1, 0.2 and 0 Ω) are meter readings that include the 0.2 Ω lead resistance.
- Powered checks ran at 12 V with a 1 kΩ load. No coil current, no flyback under inductive load, no 24 V operation and no 3.3 V gate drive is verified yet.
- No solenoid current results exist. The 4-coil current is not measured; its derivation depends on linearity and supply voltage checks in task 1a. The CL800 clamp (3 samples/s) misses the fire pulse peak, the rig has no surge thermistor or 2 × 10,000 µF bulk capacitors, and the 15 A bench supply cannot source 4 coils at full power.
- Scott's preference for solid 22 AWG on the GND* returns (runs under 10 in) was not approved for the card; the card's 18 AWG stays.
- All documents produced this session are GitHub-managed, so none was saved to the Air.
