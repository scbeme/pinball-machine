# DB-04 Shooter lane ball-present sensor

**Revision:** 20261129-01 · **CAD base name:** ball-handling

## 1. Requirements

| Tier | Qty | Requirements |
|---|---|---|
| Ball-State Device | 1 | **Function:** Detect ball at the ready-to-shoot position in the shooter lane |

## 2. Mechanical

Geometry and positions: CAD (`ball-handling`). Mounting: 3D-printed bracket.

## 3. Electrical

| Item | Design solution |
|---|---|
| Sensor | [GoHz M12 inductive proximity sensor](../../../system/system_common_components/gohz_m12_inductive_sensor.md); 24 V; NPN output to a CobraPin direct switch input; at the ready-to-shoot position |
| Pin assignments | [Electrical Master I/O map](../../../system/electrical_master.md#io-map) |

## 4. Software

TBD

## 5. Acceptance Criteria

TBD
