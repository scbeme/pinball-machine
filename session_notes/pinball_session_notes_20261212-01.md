# Pinball Session Notes

**Revision:** pinball_session_notes_20261212-01
**Date:** 2026-12-12
**Status:** Open Items table approved by Scott 2026-12-12 (OI-13 closed). Session-close publish: Electrical Master Power budget, DP-04 Tilt sensor, ML-01 Shooter plunger, BUY list.

## 1. Open Items

Approved table (changes from 20261211-02 listed under the table):

| ID | Deliverable | Owner | Status | Blocked by |
|---|---|---|---|---|
| OI-01 | Move DC-07 Drop target 4-blade (inline) Hall perf board fire LED downstream of D1 | Scott | Open | — |
| OI-03 | Record DP-28B CobraPin SweetLED pin numbers; confirm whether a processor board ships with it and a third host USB port. Open until 100% resolved | Claude | Open | Cobra Amusements pinout |

**OI changes this session (approved by Scott 2026-12-12):**
- OI-13 (BUY list Batch 5 System) closed — rows logged and published.

## 2. Session scope

Logged BUY list Batch 5 System (DP-25 to DP-30) and added DP-19 and DP-24 rows; added an Electrical Master Power budget (5 V and 24 V rails); redesigned the DP-04 Tilt sensor (tapered-bob mechanism) and selected the Pinball Life tilt assembly; documented the ML-01 Shooter plunger COTS vs scaled design.

## 3. Decisions

| ID | Tag | Decision |
|---|---|---|
| D87 | Power budget | Added to the Electrical Master. **5 V rail (DP-30): ~6.43 A of 10 A** (103 WS2812B full-white, Hall boards, trough IR, spinner). **24 V rail (DP-29): continuous ~0.137 A; coil average ~3 to 5 A of 15 A; peak single-ball 13.5 A (3 coils) / multiball 18 A (4 coils), cap-buffered.** Coil Est is a coil-only upper bound (24 V / 5.3 ohm measured; 1.5 A at 8 V direct, no driver); in-circuit current is lower (MOSFET, TH1, wiring in series); test_solenoid_current fills the Bench columns. DP-28A and DP-28B are explicit rows; board logic is host-USB powered; MOSFET loss is in-line with coil current; power-on cap inrush ~16 A (TH1-limited) sets the constant-current supply requirement. F_SENS corrected to 9 inductive sensors (DB-03 is a 5 V IR trough). **15 A / 360 W supply is adequate with margin, pending the through-driver coil test.** |
| D88 | 24 V supply | Scott's owned supply is an S-360-24 (24 V, 15 A). Overload type is unconfirmed (generic model number; makers ship hiccup, foldback or shutdown). DP-29 requires constant-current / recover-automatically. Plan: power-on test the S-360-24 against the CobraPin bulk caps (JP9 open) when the board arrives; keep it if it does not latch off, else a Mean Well HRP-300-24 (14 A, constant current) is the fallback. No DP-29 requirement change made. |
| D89 | DP-04 Tilt sensor | Compact tapered-bob pendulum. Contact is the tapered conductive metal bob to the ring; sensitivity set by raising/lowering the bob (gap); brass/nickel contact surfaces. Length ~90 mm (3.5 in) target, 65 mm floor; bob mass ~25 to 35 g (0.9 to 1.2 oz). Length and weight reference tables added. Selected part: Pinball Life 500-5023-00 Tilt Switch Assembly ($14.95), weight and length adjusted. Accelerometer not used (MPF accelerometer tilt is P3-ROC / MMA8451 only, not the CobraPin / OPP path). BUY list updated. |
| D90 | ML-01 Shooter plunger | COTS vs scaled design documented. Keep the 3/8 in shaft (ecosystem standard; shaft diameter does not drive feel), low-tension inner spring, near-commercial ~200 mm length with full ~1.5 to 2 in travel (kept for release-modulation feel; a slightly shorter ball lane is accepted), 3D-printed scaled housing to the 22 mm lane, comfortable ~1 in knob (ergonomic, not scaled). Feel is set by spring tension; the final rod and spring are left open — Scott will spend to get the one touch-sensitive part right, tuning the spring via a swappable spring assortment. FOYTOKI Amazon unit ($17) evaluated but not selected (fixed/unknown integral spring, unverified shaft diameter). |

## 4. Document revisions

| Document | Revision |
|---|---|
| `system/electrical_master.md` | 20261212-02 |
| `devices/controls_tilt/dp-04_tilt_sensor/README.md` | 20261212-01 |
| `devices/ball_handling/ml-01_shooter_plunger/README.md` | 20261212-02 |
| `system/buy_list.xlsx` | 20261212-04 |

Post-close addendum (same day, release v2026.12.12.4): ML-01 kept at commercial length / full travel (scale only the spring, tip and lane); generic full-size shooter added to the BUY list (part TBD).

Earlier the same day (separate publishes): BUY list Batch 5 System (buy_list 20261212-01, PR #81, release v2026.12.12.1); DP-19 and DP-24 BUY list rows (buy_list 20261212-02, PR #82, release v2026.12.12.2); Power budget v1 (electrical_master 20261212-01, PR #83, merged, no release).

## 5. Next session

1. Record the SweetLED pinout when Cobra replies (OI-03).
2. OI-01 (DC-07 fire LED downstream of D1).
3. Run test_solenoid_current to fill the Power budget Bench columns (through-driver coil current).
4. Power-on test the S-360-24 against the CobraPin caps when the board arrives (D88).
5. ML-01 shooter rod and spring final selection (open; spring tuned by assortment).
