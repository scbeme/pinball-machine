# Pinball Session Notes

**Revision:** pinball_session_notes_20261228-01
**Date:** 2026-12-28
**Status:** Test C flipper hold endurance run: pass, with one deviation. DC-04 Flipper assembly max-on timer set to 2 minutes. Next: Scott's flipper CAD design and prototype. Session closed.

## 1. Open Items

| ID | Deliverable | Owner | Status | Blocked by |
|---|---|---|---|---|
| OI-01 | Move DC-07 Drop target 4-blade (inline) Hall perf board fire LED downstream of D1 | Scott | Open | — |
| OI-15 | Remove DP-21 Exit button and DP-22 Volume control from the Device Registry graphic (`system/drawings/device_registry.svg`) at the next registry update | Scott | Open | — |
| OI-16 | Supply the remaining Hall perf board CAD files as `dc-06_drop_target_hall_perf_bd.<ext>` and `dc-07_...` (DC-05 supplied) | Scott | Open | — |

No items added or removed.

## 2. Scope

Run Test C flipper hold endurance and record the result.

## 3. Decisions

| ID | Tag | Decision |
|---|---|---|
| D169 | Test C | Scott: record Test C as a pass with the late hot reading noted |
| D170 | Max-on timer | Scott: keep a firmware maximum hold time as a backup; 2 minutes for DC-04 Flipper assembly |
| D171 | Flipper hold use | Scott: a flipper is unlikely to be held more than 5 s, so hold heat is not a mounting concern for PLA or PETG; no spacer or heat plate added |
| D172 | Flipper material | Scott: the flipper device uses PETG (as already in the DC-04 Flipper assembly README) |

## 4. Results

Test C, one JF-1039B solenoid, 24 V, hold step 3: 68.9 °C calculated machine temperature (limit 90 °C); current levelled off by 25:00; no smell or discoloration; fires normally. Hot reading 3 min 32 s late. The solenoid buzzed during hold, louder while resting on wood. Full record: `test_solenoid_current.md` 20261228-01.

## 5. Work this session

- `test_solenoid_current.md` 20261228-01: Test C results, buzz observation, Fluke 177 steps.
- DC-04 Flipper assembly `control_logic.md` 20261228-01: max-on timer 2 minutes.
- `electrical_master.md` 20261228-01: safety table max-on timer text.

## 6. Next session

Scott: DC-04 Flipper assembly CAD design and prototype build for testing.

| Then needs the prototype or design work | Item |
|---|---|
| Fire pulse width and hold step | Set on the built mechanism |
| Hold buzz | Judge on the flipper mount |
| Max-on timer method | OPP/MPF implementation; a host (MPF) timer is a candidate, not verified |
| Coil connector type | TBD |

Carried: functional test of the DC-05 Drop target bank (7 blades) with 3 solenoids; choose 10 A or 15 A for the DP-29 24 V coil supply; confirm BUY list unit-price estimates; select the C14 inlet module and set F_AC; draft the CobraPin F4 bench test card (new file; needs Scott's approval); set F_5V_LED and F_5V_LOGIC fuse ratings after the F4 test.

## 7. Limitations

- One solenoid with its return spring and no mechanism. The 40 °C cabinet temperature is assumed.
- Coil temperature is an average winding figure; the hot spot is higher.
- Normal play survival of the T1.6A bank fuse is not verified.
- A coil left on at hold level is not protected by the fuse, and the max-on timer is not implemented. OPP watchdog behaviour is not verified.
