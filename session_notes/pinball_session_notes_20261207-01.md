# Pinball Session Notes

**Revision:** pinball_session_notes_20261207-01
**Date:** 2026-12-07

## 1. Open Items

| ID | Deliverable | Owner | Status | Blocked by |
|---|---|---|---|---|
| OI-01 | Move DC-07 Drop target 4-blade (inline) Hall perf board fire LED downstream of D1 | Scott | Open | — |

Change approved by Scott: OI-03 (SweetLED documentation request) closed.

## 2. Session scope

Verification of the solenoid test rig boards and wiring (one driver), and review of the Cobra Amusements SweetLED reply.

## 3. Decisions

| ID | Tag | Decision |
|---|---|---|
| D53 | Controller board | DP-28B Expansion board is the CobraPin SweetLED board; the CobraPin Satellite board is kept as backup. Replaces the preferred / documentation condition in D37 |
| D54 | Test rig | Scott's 2026-12-07 drawing (power board, one driver board, daisy-chain wires) is the rig drawing. It replaces the common board, driver board and interconnect drafts |

## 4. Work done

| Item | Detail |
|---|---|
| Rig drawing | `draft_solenoid_rig_interconnect.png`; three older rig drawings removed |
| Solenoid heating test card | Matches the perf boards: R8 100 kΩ, designator cross-reference, coil current read in a coil lead; schematic updated |
| SweetLED | DP-28 controller board, Electrical Master, OPP README and two system drawings updated |

## 5. Limits and deferred items

| Item | Detail |
|---|---|
| Rig | Wiring checked from the drawing only; hole positions not checked; not bench tested |
| Rig drawing labels | 1N4007 is labeled C1; gate label reads "GATE OUT > GPIO IN" |
| R2 2.2 kΩ (power board) | ½ W recommended |
| Test firmware | Not written |
| SweetLED not answered | J7 data voltage, board power and USB, processor board included, size and mounting holes. Follow-up drafted in chat; not recorded as sent |
| SweetLED inputs | Count (30) is from a search excerpt of the seller listing; the listing page was not opened |
| ai_share | Not connected this session |

## 6. Next session

Open items in section 1.
