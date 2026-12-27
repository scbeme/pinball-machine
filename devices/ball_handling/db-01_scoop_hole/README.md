# DB-01 Scoop/hole

**Revision:** 20261227-01 · **CAD base name:** ball-handling

## 1. Requirements

| Tier | Qty | Requirements |
|---|---|---|
| Ball-State Device | 1 | TBD |

## 2. Mechanical

Geometry and positions: CAD (`ball-handling`). Mounting: 3D-printed bracket.

## 3. Electrical

| Item | Design solution |
|---|---|
| Sensor | [GoHz M12 inductive proximity sensor](../../../system/system_common_components/gohz_m12_inductive_sensor.md); 24 V; NPN output to a CobraPin direct switch input |
| Actuator | JF-1039B, 12 V-rated, 10 mm stroke, push-pull; driven at 24 V; solenoid kickout eject to playfield. Ball retention and trajectory at full-power eject: TBD |
| Driver | CobraPin on-board MOSFET LSGG10R085W3 (TO-252), one per coil output; 3.3 V gate drive through 100 Ω, 10 kΩ gate pulldown. Ratings not verified against a manufacturer datasheet |
| Protection | CobraPin on-board flyback diode per coil output; coil supply (HV) pin wired. Bank fuse CobraPin F1, T1.6A slow-blow (Littelfuse 218), provisional |
| Coil terminals | Two connections per coil: coil output and bank coil supply (HV). Connector type TBD |
| Pin assignments | [Electrical Master I/O map](../../../system/electrical_master.md#io-map) |

## 4. Software

TBD

## 5. Acceptance Criteria

TBD
