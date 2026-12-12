# ML-01 Shooter plunger + spring

**Revision:** 20261212-01 · **CAD base name:** ball-handling

## 1. Requirements

| Qty | Requirements |
|---|---|
| 1 | Manual spring-loaded ball launch. Shooter lane walls are structural (not tracked) |

## 2. Mechanical

Geometry and positions: CAD (`ball-handling`).

Scaling basis: 22 mm ball (~44 g) vs the standard 27 mm (~80 g), playfield ~0.81x length; launch energy ~0.45x, so a lighter inner spring. Stroke and knob are ergonomic (a full-size hand) and are not scaled below usable travel.

| Spec | COTS commercial (Williams/Bally) | Scaled (this build) |
|---|---|---|
| Shaft diameter | 3/8 in (9.5 mm) steel | 3/8 in (9.5 mm), kept for COTS rod, tip, sleeve and spring compatibility |
| Shaft functional length | 200 mm (7-7/8 in) | ~160 mm (6.3 in), cut to the cabinet; keep usable stroke for a full-size hand |
| Plunger tip | rubber tip + nylon sleeve (27 mm ball) | COTS rubber tip, centered on the 22 mm ball (tip face ~11 mm above the lane floor) |
| Inner (main) spring | ~143 mm, wire .026 to .042 in by tension | Low tension (.026 to .031 in), shortened to ~115 mm; ~0.45x launch energy for the 44 g ball |
| Outer barrel spring | ~25 mm (10-149) | ~20 mm cushion |
| Knob | ball / truss knob, M8 thread | ~1 in comfortable knob, ergonomic, not scaled |
| Housing / mount | COTS ball shooter housing + mounting plate | 3D-printed scaled housing / guide set to the 22 mm lane |

Feel: pull force scales ~0.56x and travel ~0.81x versus a full machine; the spring tension sets the pull feel and is largely independent of rod length.

## 3. Electrical

N/A

## 4. Software

N/A

## 5. Acceptance Criteria

| Item | Requirement |
|---|---|
| Launch | Launches the 22 mm ball from the shooter lane to the top of the playfield |
| Control | Pull stroke modulates launch strength and is usable by a full-size hand |
