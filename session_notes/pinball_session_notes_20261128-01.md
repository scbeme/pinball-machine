# Pinball Session Notes

**Revision:** pinball_session_notes_20261128-01
**Date:** 2026-11-28

## 1. Open Items

| ID | Deliverable | Owner | Status | Blocked by |
|---|---|---|---|---|
| OI-01 | Move DC-07 Drop target 4-blade (inline) Hall perf board fire LED downstream of D1 | Scott | Open | — |
| OI-02 | Update the DC-06 Drop target (single) schematic to match the perf board (LED1 + R5, connector names, J3, J2 daisy-chain pin), after bench testing the perf board | Claude | Open | DC-06 Drop target (single) perf board bench test |

## 2. Session scope

Revise the DC-06 Drop target (single) perf-board coil-driver cell, audit it against the approved schematic and part footprints, and publish the revised layout.

## 3. Decisions (salient design changes)

| ID | Tag | Decision |
|---|---|---|
| D34 | DC-06 board · J3 and size | J3 2-pin 5.08 mm power terminal added on the left edge (+24 V, GND★; daisy-chain connections). One column added: board is 22.9 × 43.2 mm. Replaces the 20.3 mm width in D30. |
| D35 | DC-06 board · layout | J1, J2, resistors, LED1, D2 and Q1 rearranged (Q1 one column inboard, tab to the right; LED1 rotated). Row 0 and column 0 holes are not used. R3 connects GATE to GNDREF, matching the schematic. 21 bottom-side jumpers with no crossings. |
| D36 | DC-06 board · mounting | Two 2.0 mm mounting holes for M2 hardware with heat-set inserts (replaces 3 mm). Clear zones: 6.8 mm at the J2 end; 5.5 mm between J3 and Q1. Drain wire route unchanged; Scott confirms clearance at the second hole during assembly. |

## 4. Work done

| Item | PR / Release |
|---|---|
| DC-06 Drop target (single) perf-board layout revised: draft_board_layout.svg (top) and draft_board_layout_bottom.svg (bottom) | PR #64 · v2026.11.28.1 |
| DC-06 Drop target (single) README 20261128-01: board size, J3, daisy-chain connections, mounting holes | PR #64 · v2026.11.28.1 |
| Layout audit: board nets match the schematic nets; no jumper crossings; polarity of Q1, D2 and LED1 correct | — |
| Files committed through the GitHub web editor (repository attach with push access was denied in this session) | PR #64 |

## 5. Limits and deferred items

| Item | Detail |
|---|---|
| Schematic differences (OI-02) | LED1 + R5 and the daisy-chain connections are not on the schematic; connector names differ; board J1 and LED1 reuse Hall-board names; R4 is shown at the Q1 pins but sits two columns away on the board |
| Footprints not verified | J1 and J3 pin-to-face offset rests on the hardware only; J2, J3, resistor and LED part numbers not recorded; Q1 not checked against an Infineon package drawing |
| Drawing fixes not applied | D2 must stand upright (recommended over R4C5; drawn between columns 5 and 6); J1 and J3 drawn depth 8.07 mm against 8.15 mm datasheet |
| Mounting holes | A 2.0 mm hole gives an M2 screw no clearance (ISO 273 close fit 2.2 mm); heat-set inserts need a thermoplastic mount |
| Second mounting hole | Wire-side hardware 5.5 mm maximum (across corners if hex); no margin to a 2.1 mm (assumed) drain wire jacket |
| Board edges | J3 overhangs the left edge and J1 the bottom edge by about 0.8 mm |
| DC-06 cell | Draft; design is iterative, not frozen |
| Multi-coil boards | DC-05 Drop target bank (side-by-side) and DC-07 Drop target 4-blade (inline) daisy-chained boards not yet laid out |
| RDS(on) at 3.3 V gate | IRLZ44N datasheet does not specify it; fire current and MOSFET heating to be confirmed by bench test (carried over) |
| Architecture diagram | system/drawings system-architecture diagram still not redrawn for co-located drivers (carried over) |

## 6. Next session

Bench test the DC-06 Drop target (single) perf board (including the RDS(on) and heating check), then OI-02. Compose the DC-05 Drop target bank (side-by-side) 2-coil + 1-coil boards from the DC-06 cell.
