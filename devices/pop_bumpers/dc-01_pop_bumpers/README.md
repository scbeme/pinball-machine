# DC-01 Pop bumpers

**Revision:** 20261210-01 · **CAD base name:** pop-bumper · Initial design (session 2026-12-10)

## 1. Requirements

| Tier | Qty | Requirements |
|---|---|---|
| Composite Mech | 3 | **Function:** A ball strike on the bumper skirt closes a switch; the board firmware fires the coil to kick the ball away. No hardware autofire |

## 2. Mechanical

3D-printed body, skirt and cap (per CAD). Rubber ring: COTS pop-bumper ring or O-ring, size per the scaled body (TBD, Open Item OI-08).

## 3. Electrical

| Item | Design solution |
|---|---|
| Switch | DIY leaf switch (skirt-actuated), stainless cable-tie construction (same as the standup targets DP-01); one per bumper. CobraPin board 0 input |
| Actuator | JF-1039B solenoid at 24 V; one per bumper. Fast-repeat duty to be verified on the bench |
| Driver / Protection | CobraPin on-board MOSFET + flyback per coil output; coil supply (HV) wired. Bank fuse CobraPin F1 |
| Coil terminals | Coil output + bank supply (HV) per coil |
| Pin assignments | [Electrical Master I/O map](../../../system/electrical_master.md#io-map): DC-01A–C coils bank A (J6), switches J1 |

## 4. Software

MPF fires the coil on the bumper switch; scores the hit.

## 5. Acceptance Criteria

| Item | Requirement |
|---|---|
| Qty | 3 |
| Coil | JF-1039B at 24 V; fast-repeat duty bench-verified |
| Ring | COTS ring sized to the scaled body (OI-08) |

## Parts

| Part | Number | Supplier |
|---|---|---|
| Coil | JF-1039B | — |
| Switch leaf | Houocon SS cable tie (common component) | Amazon |
| Rubber ring | COTS pop-bumper ring / O-ring (size TBD) | Amazon / Pinball Life |

Consolidated quantities and sourcing: `system/buy_list.xlsx`.
