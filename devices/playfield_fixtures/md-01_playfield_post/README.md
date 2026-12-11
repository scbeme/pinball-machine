# MD-01 Playfield post

**Revision:** 20261211-01 · **CAD base name:** playfield-fixtures

## 1. Requirements

| Qty | Requirements |
|---|---|
| 17 assemblies | Passive post-and-o-ring assemblies to deflect the ball: 17 o-rings on 31 posts (7 single-post, 6 two-post, 4 three-post assemblies, including the two DC-02 slingshot rings MD-01P and MD-01Q). MD-01 has more than one physical design (see Section 2); CAD defines the geometry |

## 2. Mechanical

Geometry and positions: CAD (`playfield-fixtures`).

### 2.1 Variants

| Variant | Construction |
|---|---|
| Tapered post | DIY 3D-printed body, mounted to the playfield by a bolt through the center hole; neck diameter sized per application; fitted with an o-ring per Section 2.2 |
| Stud post | M3 screw + silicone sleeve + top acorn nut, or M3 hex nut + top acorn nut; the top nut captures a decorative cover layer (for example the acrylic cover plate above the slingshot area). Sleeve and acorn nut part numbers: TBD |

### 2.2 O-ring selection (posts with rings)

Each assembly (an o-ring and the posts it is stretched around) has one ID, MD-01 plus a letter A–Q (for example MD-01N). Its o-ring is the assembly ID plus "-R" (MD-01N-R); its posts are the assembly ID plus "-" and a number (MD-01N-1). MD-01P and MD-01Q are the DC-02 slingshot rings; the DC-02 card specifies their operation (+35% stretch).

| Attribute | Value |
|---|---|
| Material | Silicone rubber (VMQ) |
| Durometer | 50A (soft) |
| Cross-section | 1/8" (0.139"), selected to scale ring force correctly to the 22 mm ball mass |
| Color | Red |
| Standards | ASTM D2000, SAE AS568 |
| Supplier | McMaster-Carr, 1173N series (High-Temperature Soft Silicone O-Rings) |
| Stretch — bench data | Bounce validated at +35% only (1173N223, 3-post fixture; R about 0.8, about 94% of commercial; test 2026-10-18). Modulus characterized over +17% to +96% strain (1173N21, test 2026-10-18): secant E about 0.8–0.9 MPa, stable at or above about +34%, softer toe region below about +30%. No bench data establishes an upper stretch limit |
| Slingshot rings (MD-01P, MD-01Q) | +35%, inside the 30–50% commercial slingshot band (Pinside restoration community) and equal to the bounce-tested stretch. 1173N227 only |
| Other sources (context only, not design basis) | Mr. Pinball ring sizing chart (commercial natural rubber; stretch about +36% at 15 in circ, rising to +59% at 5 in circ); earlier post-count bands (1-post 45–55%, 2-post 20–40%, 3-post 10–30%) are not used as the design basis |
| Bench verification | Every ring size is verified against the bench test cards: `test_1173n223_resilience` (ring 1173N223, free ID 1.609 in, 3-post equilateral triangle 48.2 mm center-to-center, 0.359 in posts, +35% = 173.3 mm installed, 22 mm ball, 45 degree plywood, 200 mm release: rebound about 100 mm) and `test_1173n21_modulus` (ring 1173N21, hung-weight force vs stretch, 17–96% strain). Calculation per ring: stretch = CAD installed circumference / (pi x free ID) - 1 (see table below and `system/buy_list.xlsx`, tab O-Ring Traceability) |
| Marginal rings | MD-01I (+24%), MD-01L (+24%), MD-01H (+25%), MD-01O (+28%), MD-01N (+17%) sit below about +30% (modulus toe region; no bounce test at this stretch). Pending bench test (OI-10, session notes 20261211-01) |
| Ball bounce (measured) | About 94% of commercial 3/16" natural rubber |

Ring selection per `playfield-fixtures` CAD. CAD circ is the stretched installed inside circumference; free ID is the unstretched McMaster ID (verified on McMaster-Carr 2026-12-11; 1173N218 and 1173N23 per Scott). Stretch = (CAD circ / pi) / free ID - 1.

| Assembly | O-ring | Posts | Post IDs | CAD circ (mm) | Dash | McMaster P/N | Free ID (in) | Stretch |
|---|---|---|---|---|---|---|---|---|
| MD-01A | MD-01A-R | 1 | MD-01A-1 | 28.647 | 202 | 1173N202 | 0.234 | +53% |
| MD-01B | MD-01B-R | 1 | MD-01B-1 | 28.647 | 202 | 1173N202 | 0.234 | +53% |
| MD-01C | MD-01C-R | 1 | MD-01C-1 | 28.647 | 202 | 1173N202 | 0.234 | +53% |
| MD-01D | MD-01D-R | 2 | MD-01D-1, MD-01D-2 | 77.500 | 210 | 1173N21 | 0.734 | +32% |
| MD-01E | MD-01E-R | 1 | MD-01E-1 | 28.647 | 202 | 1173N202 | 0.234 | +53% |
| MD-01F | MD-01F-R | 1 | MD-01F-1 | 28.647 | 202 | 1173N202 | 0.234 | +53% |
| MD-01G | MD-01G-R | 1 | MD-01G-1 | 28.647 | 202 | 1173N202 | 0.234 | +53% |
| MD-01H | MD-01H-R | 2 | MD-01H-1, MD-01H-2 | 122.757 | 218 | 1173N218 | 1.234 | +25% |
| MD-01I | MD-01I-R | 2 | MD-01I-1, MD-01I-2 | 72.594 | 210 | 1173N21 | 0.734 | +24% |
| MD-01J | MD-01J-R | 2 | MD-01J-1, MD-01J-2 | 133.830 | 218 | 1173N218 | 1.234 | +36% |
| MD-01K | MD-01K-R | 2 | MD-01K-1, MD-01K-2 | 97.958 | 213 | 1173N213 | 0.921 | +33% |
| MD-01L | MD-01L-R | 2 | MD-01L-1, MD-01L-2 | 91.024 | 213 | 1173N213 | 0.921 | +24% |
| MD-01M | MD-01M-R | 1 | MD-01M-1 | 28.647 | 202 | 1173N202 | 0.234 | +53% |
| MD-01N | MD-01N-R | 3 | MD-01N-1, MD-01N-2, MD-01N-3 | 150.095 | 223 | 1173N223 | 1.609 | +17% |
| MD-01O | MD-01O-R | 3 | MD-01O-1, MD-01O-2, MD-01O-3 | 126.502 | 218 | 1173N218 | 1.234 | +28% |
| MD-01P | MD-01P-R | 3 | MD-01P-1, MD-01P-2, MD-01P-3 | 227.272 | 227 | 1173N227 | 2.109 | +35% |
| MD-01Q | MD-01Q-R | 3 | MD-01Q-1, MD-01Q-2, MD-01Q-3 | 227.149 | 227 | 1173N227 | 2.109 | +35% |

Notes:
- MD-01O-1 is a bare metal stud post, smaller than the 3D-printed posts, so MD-01O-R's CAD circumference is about 4.8% below the value derived from the printed post diameter.
- Single-post rings (MD-01A, B, C, E, F, G, M) are on 0.359" (9.119 mm) tapered posts.
- Order summary: 1173N202 x7, 1173N21 x2, 1173N213 x2, 1173N218 x3, 1173N223 x1, 1173N227 x2. Traceability of CAD circumference to ordered part number is in `system/buy_list.xlsx`, tab O-Ring Traceability.

## 3. Electrical

N/A

## 4. Software

N/A

## 5. Acceptance Criteria

| Item | Requirement |
|---|---|
| O-ring material | Silicone (VMQ), 50A, 1/8" cross-section, red |
| O-ring size verification | Each ring size is verified against the bench test cards (ring, setup and stretch calculation recorded in the cards). Rings outside the tested range are marginal until a bench test covers them |
| Installed stretch | Bench-validated at +35% (slingshots MD-01P, MD-01Q). Other sizes verified on CAD installed circumference and McMaster free ID; rings below about +30% are marginal pending bench test (OI-10) |
