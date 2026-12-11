# DB-03 Ball trough

**Revision:** 20261210-01 · **CAD base name:** ball-handling · Trough sensing changed from single inductive to optical multi-position (session 2026-12-10)

## 1. Requirements

| Tier | Qty | Requirements |
|---|---|---|
| Ball-State Device | 1 | **Function:** Hold/stage balls not in play; feed one ball at a time to the shooter lane<br>**Structural:** Guide dead ball to pre-load position<br>**Sensor:** Detect a ball at each trough position (per-ball), modern optical practice<br>**Actuator:** Eject ball to shooter lane |

## 2. Mechanical

Geometry and positions: CAD (`ball-handling`).

| Item | Description |
|---|---|
| Housing | TBD. Configuration-specific (ball count, trough length); CAD-driven sizing once the trough layout is finalized |
| Sensor board | 8×12 in perfboard, cut to the trough; mounts one through-beam IR emitter/detector pair per position |
| Ball complement | 4 balls + 1 jam/stacked position = **5 optical positions** (set 2026-12-10; a faithful EBD is single-ball, but 5 supports multiball game scenarios) |

## 3. Electrical

Trough sensing is **through-beam IR break-beam**, one emitter/detector pair per position — modern commercial-trough practice, replacing the earlier single inductive sensor. The enclosed trough blocks ambient IR, so un-modulated DC detection is used.

| Item | Design solution |
|---|---|
| Sensor (per position) | IR emitter **Everlight IR204/H16/L10** (940 nm, 3 mm) + phototransistor **Everlight PT204-6C** (940 nm, 3 mm); 5 pairs (4 balls + 1 jam). Alt detector: Osram SFH309FA |
| Emitter drive | 180 Ω series resistor at 5 V (~20 mA per emitter) |
| Detector interface | Common-emitter: collector to the CobraPin input node (pulled to 3.3 V), emitter to GND; 10 kΩ pull-up to 3.3 V (or the STM32 internal pull-up). 3.3 V-safe |
| Polarity | Beam clear (no ball) = input LOW; ball present (beam broken) = HIGH. Opposite of the inductive sensors — set inverted / NC in the MPF switch config |
| Inputs | 5 switch inputs required. DP-28A is full (board 0: 0 spare, board 1: 2 spare), so the trough inputs use the **DP-28B expansion** board — pending input-board verification (Open Item OI-03). Pin assignments: [Electrical Master I/O map](../../../system/electrical_master.md#io-map) |
| Actuator | JF-1039B, 12 V-rated, 10 mm stroke, push-pull; driven at 24 V; solenoid eject to shooter lane. Ball retention in the shooter lane at full-power eject: TBD |
| Driver | CobraPin on-board MOSFET LSGG10R085W3 (TO-252), one per coil output; 3.3 V gate drive through 100 Ω, 10 kΩ gate pulldown. Ratings not verified against a manufacturer datasheet |
| Protection | CobraPin on-board flyback diode per coil output; coil supply (HV) pin wired. Bank fuse CobraPin F1, rating TBD |
| Coil terminals | Two connections per coil: coil output and bank coil supply (HV). Connector type TBD |

## 4. Software

Ball count derived from the 5 position switches (MPF `ball_devices`, inverted/NC opto switches). The jam/stacked position detects a ball resting on another so the count stays correct.

## 5. Acceptance Criteria

| Item | Requirement |
|---|---|
| Optical positions | 5 (4 balls + 1 jam) |
| Detection | Reliable break-beam on a scaled steel ball in the enclosed trough |
| Eject | One ball at a time to the shooter lane |

## Parts

| Part | Number | Supplier |
|---|---|---|
| IR emitter | Everlight IR204/H16/L10 (940 nm, 3 mm) | Mouser / DigiKey |
| Phototransistor | Everlight PT204-6C (940 nm, 3 mm); alt Osram SFH309FA | Mouser / DigiKey |
| Emitter resistor | 180 Ω ¼ W | — |
| Detector pull-up | 10 kΩ ¼ W | — |
| Sensor board | Perfboard, 8×12 in cut to size | Amazon |
| Eject solenoid | JF-1039B | — |

Consolidated quantities, part numbers and sourcing: `system/buy_list.xlsx`.
