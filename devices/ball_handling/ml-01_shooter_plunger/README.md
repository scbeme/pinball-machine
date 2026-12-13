# ML-01 Shooter plunger + spring

**Revision:** 20261212-02 · **CAD base name:** ball-handling

## 1. Requirements

| Qty | Requirements |
|---|---|
| 1 | Manual spring-loaded ball launch. Shooter lane walls are structural (not tracked) |

## 2. Mechanical

Geometry and positions: CAD (`ball-handling`).

Scaling basis: 22 mm ball (~44 g) vs the standard 27 mm (~80 g), playfield ~0.81x length; launch energy ~0.45x, met by a lighter inner spring. Travel and knob are ergonomic (a full-size hand) and are kept at commercial size for release-modulation feel; only the spring, tip and lane geometry scale. The slightly shorter ball lane that full travel leaves is acceptable (launch energy comes from the plunger, not lane roll).

| Spec | COTS commercial (Williams/Bally) | Scaled (this build) |
|---|---|---|
| Shaft diameter | 3/8 in (9.5 mm) steel | 3/8 in (9.5 mm), kept for COTS rod, tip, sleeve and spring compatibility |
| Shaft functional length / travel | 200 mm (7-7/8 in); ~1.5 to 2 in pull | Kept near-commercial ~200 mm with full ~1.5 to 2 in travel for release-modulation feel |
| Plunger tip | rubber tip + nylon sleeve (27 mm ball) | COTS rubber tip, centered on the 22 mm ball (tip face ~11 mm above the lane floor) |
| Inner (main) spring | ~143 mm, wire .026 to .042 in by tension | Low tension (.026 to .031 in), near-commercial length; ~0.45x launch energy at full travel for the 44 g ball; tuned via a swappable spring assortment |
| Outer barrel spring | ~25 mm (10-149) | ~20 mm cushion |
| Knob | ball / truss knob, M8 thread | ~1 in comfortable knob, ergonomic, not scaled |
| Housing / mount | COTS ball shooter housing + mounting plate | 3D-printed scaled housing / guide set to the 22 mm lane |

Feel: travel is kept full for fine release modulation; the lighter inner spring scales launch energy (~0.45x) for the 44 g ball and gives a lighter pull force, and the outer barrel spring adds end-of-stroke feedback. Spring tension sets the pull feel and is independent of travel.

## 3. Electrical

N/A

## 4. Software

N/A

## 5. Acceptance Criteria

| Item | Requirement |
|---|---|
| Launch | Launches the 22 mm ball from the shooter lane to the top of the playfield |
| Control | Pull stroke modulates launch strength and is usable by a full-size hand |
