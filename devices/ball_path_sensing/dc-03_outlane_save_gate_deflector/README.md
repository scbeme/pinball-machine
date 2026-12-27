# DC-03 Outlane save gate/deflector

**Revision:** 20261227-01 · **CAD base name:** ball-path-sensing · Kickback solenoid set to JF-1039B (session 2026-12-10)

## 1. Requirements

| Tier | Qty | Requirements |
|---|---|---|
| Composite Mech | 2 (1 per outlane) | **Function:** Automatic ball-save: a sensor detects the ball in the outlane, MPF logic (enable/grace-period) enables a solenoid kickback to return the ball to play; no player control (replaces the earlier player-button gate concept) |

## 2. Mechanical

Geometry and positions: CAD (`ball-path-sensing`). Mounting and bracket parts: TBD.

## 3. Electrical

| Item | Design solution |
|---|---|
| Sensor | Triggers from the two outlane DP-18 Rollover sensors, DP-18D (left) and DP-18G (right); no separate sensors. Both are wired to CobraPin processor board 0, the board that drives the coils; see [DP-18](../dp-18_rollover_sensor/README.md) |
| Actuator | **JF-1039B** solenoid (your stock), kickback-style; fires on sensor trigger, subject to MPF ball-save enable/grace-period logic. Kickback force with JF-1039B to be verified on the bench (Open Item OI-04); a stronger coil is the fallback if the scaled kick is inadequate |
| Driver | CobraPin on-board MOSFET LSGG10R085W3 (TO-252), one per coil output; 3.3 V gate drive through 100 Ω, 10 kΩ gate pulldown. Ratings not verified against a manufacturer datasheet |
| Protection | CobraPin on-board flyback diode per coil output; coil supply (HV) pin wired |
| Fusing | Bank fuse CobraPin F2 (DC-03A, DC-03B), T1.6A slow-blow (Littelfuse 218), provisional |
| Coil terminals | Two connections per coil: coil output and bank coil supply (HV). Connector type TBD |
| Pin assignments | [Electrical Master I/O map](../../../system/electrical_master.md#io-map) |
| Reference | Daniele Tartaglia commercial-build reference (sensor + solenoid outlane save) |

## 4. Software

See [control_logic.md](control_logic.md).

## 5. Acceptance Criteria

| Item | Requirement |
|---|---|
| Qty | 2 (1 per outlane) |
| Solenoid part | JF-1039B (kickback force bench-verify, OI-04) |
| Fire pulse width and rate | TBD |
| Bank fuse rating (CobraPin F2) | T1.6A, provisional |
