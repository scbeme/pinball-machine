# DC-04 Flipper assembly (L/R/Upper-L)

**Revision:** 20261228-02 · **Devices covered:** DC-04 Flipper assembly, DP-09 Flipper buttons (see [DP-09](../dp-09_flipper_buttons/README.md)) · **CAD base name:** flipper

## 1. Requirements

| ID | Device | Tier | Qty | Requirements |
|---|---|---|---|---|
| DC-04 | Flipper assembly (L/R/Upper-L) | Composite Mech | 3 | **Function:** Player-controlled paddle, strikes ball to keep in play<br>**Switch:** Player pushbutton L/R + upper-L; left fires lower-left + upper-left simultaneously, right fires lower-right only<br>**Actuator:** Pull/push-pull, 12 V, 25 N, 10 mm stroke<br>**Driver:** N-channel, VDS ≥ 55 V, RDS(on) specified at VGS ≤ 4.5 V, ≥ 10 A<br>**Protection:** Flyback diode on every coil output; coil supply (HV) pin wired<br>**Coil count:** One coil per flipper; center-pinned lever arm; mechanism per CAD<br>**Body:** Player-actuated paddle, pivots to strike ball<br>**Rubber:** Resilient material along flipper paddle contact edge, replaceable |
| DP-09 | Flipper buttons (L/R) | Primitive | 2 | See [DP-09](../dp-09_flipper_buttons/README.md) |

## 2. Mechanical

Geometry and positions: CAD (`flipper`).

| Item | Design solution |
|---|---|
| Body | 3D printed PETG bat with metal shaft epoxied into receiving hole. |
| Rubber | 1/2" width x 1/8" thick (nominal sizes) rings cut from McMaster-Carr silicone tubing P/N 5236K249. Fabrication note: Custom jig used to cut precise rings. Ref. [preliminary sketch](tooling/dc-04_flipper_assembly_band_cutting_jig.svg) for initial concept. |

### Ring fabrication concept (preliminary)

| Item | Concept |
|---|---|
| Stock | McMaster-Carr 5236K249: 1-1/4" ID x 1-1/2" OD silicone tubing, 50A, opaque red |
| Support | Tube stub on a 32 mm mandrel, pinned top (drill press chuck) and bottom (base block) on 8 mm pins |
| Cut | Single-edge razor held 14.3 mm above the block; mandrel turned by hand |
| Ring width | 14.3 mm cut; about 12.4 mm when stretched on the bat (estimate) |
| Base | Screwed to a wood panel that is clamped to the drill table |

![Band cutting jig, preliminary sketch](tooling/dc-04_flipper_assembly_band_cutting_jig.svg)

## 3. Electrical

| Item | Design solution |
|---|---|
| Trigger | OPP firmware: the button closes an input on the CobraPin processor board that drives that flipper coil. The DP-09L Flipper button L contact is wired to one input on board 0 (fires DC-04B Flipper lower-L) and one on board 1 (fires DC-04A Flipper upper-L); DP-09R Flipper button R is board 0 only (fires DC-04C Flipper lower-R). That board fires a fixed-duration pulse (about 30–40 ms estimated, no end-of-stroke sensor), then PWM hold; drive ends on button release. No hardware autofire |
| Actuator | JF-1039B, 12 V-rated, 25 N, 10 mm stroke, push-pull type; coil resistance 5.2–5.4 Ω (bench-measured); driven at 24 V (2× overdrive) |
| Driver | CobraPin on-board MOSFET LSGG10R085W3 (TO-252), one per coil output; 3.3 V gate drive through 100 Ω, 10 kΩ gate pulldown. Ratings not verified against a manufacturer datasheet |
| Protection | CobraPin on-board flyback diode per coil output; coil supply (HV) pin wired. One bank fuse per flipper coil: CobraPin F1 (DC-04C), F2 (DC-04B), F3 (DC-04A), each T1.6A slow-blow (Littelfuse 218), provisional, so no fuse carries more than one flipper hold current. Firmware protections in the control logic. No separate thermal control |
| Coil terminals | Two connections per coil: coil output and bank coil supply (HV). Connector type TBD |
| Pin assignments | [Electrical Master I/O map](../../../system/electrical_master.md#io-map) |

## 4. Software

See [control_logic.md](control_logic.md).

## 5. Acceptance Criteria

| Item | Requirement |
|---|---|
| Stroke | 10 mm |
| Actuator force | 25 N |
| Coil resistance | 5.2–5.4 Ω |
| Driver | VDS ≥ 55 V; ≥ 10 A; RDS(on) specified at VGS ≤ 4.5 V (not verified for LSGG10R085W3) |
| Fire pulse width | TBD for the flipper. Bench reference (bare JF-1039B solenoid, no mechanism): 32 ms at fire step 15 of 32, 4.247 A |
| Hold PWM pattern | 16 ms pattern: 32 × 0.5 ms spread on-off slots, duty = step/16 (step 1–15), fixed by OPP. Flipper hold not bench tested; the bench reference on a bare JF-1039B solenoid is hold step 3 of 16 |
| Hold duty, hold voltage | TBD for the flipper. Bench reference (bare JF-1039B solenoid, no mechanism): hold step 3 of 16 (18.75 % duty), 0.668 A at the start and 0.666 A at 60 s, no temperature rise by touch ([solenoid current and PWM test](../../../system/system_common_components/tests/test_solenoid_current.md)) |
| Bank fuse rating (CobraPin F1, F2, F3) | T1.6A, provisional; one flipper coil per fuse |
