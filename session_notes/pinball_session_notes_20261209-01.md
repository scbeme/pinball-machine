# Pinball Session Notes

**Revision:** pinball_session_notes_20261209-01
**Date:** 2026-12-09

## 1. Open Items

| ID | Deliverable | Owner | Status | Blocked by |
|---|---|---|---|---|
| OI-01 | Move DC-07 Drop target 4-blade (inline) Hall perf board fire LED downstream of D1 | Scott | Open | — |

No Open Items added this session (Scott). Phase B (solenoid test firmware, rig build, test runs, fuse rating) stays in section 6, Next session.

## 2. Session scope

Audit the revised perf-board coil-driver rig drawing against the approved circuit, correct it through revisions, and settle the rig wiring (grounding, conductor type and gauge). Publish the corrected drawing. No design requirements changed.

## 3. Decisions

| ID | Tag | Decision |
|---|---|---|
| D62 | Rig drawing correction | Perf-board coil-driver drawing corrected and verified net-by-net against the 20261207-01 circuit, final rev **20261209-04**: (a) F1 returned to series in the +24 V feed so the coil is fused (earlier rev had the coil fed from the unfused input rail with F1 branched to C2 only); (b) 1N4007 (C1) flyback band/cathode to +24 V confirmed; (c) MOSFET source returns on a dedicated **GND\* home-run** to a multi-position GND\* bus terminal (single-star ground), removed from the GNDREF rail, so the GNDREF (Blue Pill) reference carries logic only |
| D63 | Rig conductor type/gauge | Rig power/return paths use solid tinned **pure-copper** bus/jumper wire — **not** solder-bridged perf-board pads and **not** copper-clad aluminum (CCA solders unreliably at cut/nicked ends and creeps in screw terminals). +24 V is a **shared rail** (a supply, not a reference): 18 AWG (16 AWG optional for margin). Each coil's +24 V feed and its GND\* source return are **home-run, 18 AWG**. Rationale: ground is the shared reference, so it is home-run/star; +24 V is a supply, so a sized shared rail is fine and mirrors the CobraPin +24 V plane. CobraPin reference (from `cobra18t/CobraPin` KiCad): 2-layer, 1 oz copper assumed, +24 V (HV_In) distributed as a copper pour, per-coil output traces 2.54 mm (0.100″) |
| D64 | Machine cabinet wiring | General device-to-device cabinet wiring is **stranded** tinned copper (vibration/flex, routing, crimp harness; matches commercial practice), 18 AWG general-purpose. Solid wire is only for static on-board / perf-board connections (e.g., the rig bus rail) |

## 4. Work done

| Item | Detail |
|---|---|
| Rig drawing audit | Reviewed Scott's perf-board coil-driver drawing through revisions -01, -02, -03, -04. Caught and had corrected: coil fed unfused (F1 branched), C1 band orientation, source still on the GNDREF rail, deleted drain/source wires. Final -04 verified clean at full resolution |
| Published | `draft_solenoid_rig_interconnect.png` replaced with the -04 render; `draft_solenoid_rig_interconnect_20261209-04.pdf` source added; `test_solenoid_current.md` → 20261209-01 (rig-drawing reference and Power-path wiring/grounding note updated) |
| CobraPin trace research | Cloned `cobra18t/CobraPin` KiCad PCB; confirmed 2-layer, +24 V as a pour, 2.54 mm per-coil traces; used to size the rig rail |
| Wiring guidance | Bus-wire sourcing (solid tinned pure-copper, 18 AWG; Jameco 100 ft the practical buy); CCA rejected for soldered power paths; stranded for the machine harness |

## 5. Limits and deferred items

| Item | Detail |
|---|---|
| Fuse rating | 1.25 A candidate still pending measured currents (Phase B) |
| CobraPin copper weight | 1 oz assumed (not stated in the design files); 2 oz would ~double trace capacity |
| Rig | Not yet built; solenoid test firmware (Phase B) not yet written |

## 6. Next session

Open items in section 1. Phase B: write and flash the solenoid test firmware (spec and state machine in `test_solenoid_current.md` / `test_solenoid_current_state_machine.svg`), build the rig per the 20261209-04 drawing, run the three configurations, and finalize the bank fuse rating from the measured currents.
