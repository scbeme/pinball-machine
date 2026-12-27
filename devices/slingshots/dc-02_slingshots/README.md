# DC-02 Slingshots

**Revision:** 20261227-01 · **CAD base name:** slingshot

## 1. Requirements

| ID | Device | Tier | Qty | Requirements |
|---|---|---|---|---|
| DC-02 | Slingshots | Composite Mech | 2 | **Function:** Ball strikes stretched o-ring → either integrated leaf switch closes → board firmware fires the solenoid → solenoid drives kicker arm → kicker pushes ring segment outward → ring deflection kicks ball back into play. All solenoid firing runs through the controller board's STM firmware; no hardware autofire |

## 2. Mechanical

Geometry and positions: CAD (`slingshot`).

| Sub-component | Specification |
|---|---|
| Posts | 3-post equilateral triangle, DIY 3D print, bolt-mount through playfield |
| O-ring | McMaster-Carr 1173N227: dash 227, 2.109" free ID × 2.387" OD × 1/8" (0.139") CS, 50A silicone (VMQ), red, ASTM D2000 / SAE AS568. Qty needed: 2 |
| O-ring installed stretch (static) | +35%, inside the 30–50% commercial slingshot band. Selected: 1173N227 at the CAD installed circumference. Rejected: 1173N223 (+77%) and 1173N23 (+15%), both outside the band |
| O-ring installed inside circumference | 227.149 mm (R-flipper side, MD-01Q-R) / 227.272 mm (L-flipper side, MD-01P-R). Ring and post IDs are tracked under MD-01 (see MD-01 Section 2.2) |
| Kicker arm | DIY; travel 5–8 mm (linear scale of the commercial 6–10 mm per the 0.8148 playfield scale factor) |
| Linkage lever ratio | About 1.5:1 (solenoid plunger stroke 10 mm → kicker arm travel about 6.67 mm). Uses the full solenoid stroke; gives 1.5× force advantage at the kicker. Lever ratio, kicker arm length and pivot location TBD per CAD |
| Leaf switch | Two per slingshot: DIY leaf-switch assemblies, same construction as the DP-01 Standup targets leaf switches. Mounted so ring deflection on ball impact closes the contacts |
| Switch position | Behind the ring segment opposite the kicker arm, so ball impact on the ring front face deflects the ring into the switches. Individual switch positions TBD per CAD |

## 3. Electrical

| Sub-component | Design solution |
|---|---|
| Switch | Two integrated DIY leaf switches per slingshot (see Section 2), DC-02A-sw1/-sw2 and DC-02B-sw1/-sw2, wired in parallel to ground on one input per slingshot on CobraPin processor board 0, the board that drives the coil; the board firmware fires the solenoid on either switch (no hardware autofire) |
| Actuator | Heyiarbeit JF-1039B DC push-pull solenoid (nominal 12 V, 25 N, 10 mm stroke; coil resistance 5.2–5.4 Ω, bench-measured). Operating voltage: **24 V DC**. 12 V is inadequate for the scaled dynamic kick (ball Δv 0.9 m/s vs scaled target 1.8–2.7 m/s) |
| Driver | CobraPin on-board MOSFET LSGG10R085W3 (TO-252), one per coil output; 3.3 V gate drive through 100 Ω, 10 kΩ gate pulldown. Ratings not verified against a manufacturer datasheet |
| Protection | CobraPin on-board flyback diode per coil output; coil supply (HV) pin wired |
| Fusing | Bank fuse CobraPin F2 (DC-02A, DC-02B), T1.6A slow-blow (Littelfuse 218), provisional |
| Coil terminals | Two connections per coil: coil output and bank coil supply (HV). Connector type TBD |
| Pin assignments | [Electrical Master I/O map](../../../system/electrical_master.md#io-map) |

## 4. Software

One MPF `autofire_coils` entry per slingshot. OPP firmware on processor board 0 fires the solenoid on closure of either switch; MPF receives the event for scoring. See [control_logic.md](control_logic.md).

## 5. Acceptance Criteria

| Item | Requirement |
|---|---|
| O-ring installed stretch | +35% |
| Kicker arm travel | 5–8 mm |
| Linkage lever ratio | About 1.5:1 |
| Actuator supply | 24 V DC |
| Ball Δv | Scaled target 1.8–2.7 m/s |
| Fire pulse width and rate | TBD |
| Bank fuse rating (CobraPin F2) | T1.6A, provisional |
