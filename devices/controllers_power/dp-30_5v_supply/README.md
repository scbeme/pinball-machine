# DP-30 5 V supply

**Revision:** 20261219-01 · **Source:** PMDD Table 5.3-3 (P-06); Mean Well LRS-50 series datasheet (file LRS-50-SPEC, 2026-12-15)

## 1. Requirements

| Item | Requirement |
|---|---|
| Part | Mean Well LRS-50-5 (5 V, 10 A, 50 W), one supply feeding both fused rails below (Scott, 2026-12-19) |
| Function | Separate fused 5 V DC supply. Lighting rail: F_5V_LED to CobraPin NeoPixel 5 V input J10 (CobraPin fuse F4 to J11, J12, J14). Logic rail: F_5V_LOGIC to the Hall sensor boards (DC-05, DC-06, DC-07) and switch inputs |
| Processor boards | Powered over USB from the host, not from this supply |
| Light group 3 | 5 V feed TBD (expansion board) |
| Regulation | 5.0 V (WS2812B maximum 5.3 V); the supply is trimmed to 5.0 V with a meter, since its adjust range reaches 5.5 V |
| Rail | No series diodes on the rail |
| Rating | 10 A (LRS-50-5). Load 6.43 A, 64% (full-white worst case, [Electrical Master](../../../system/electrical_master.md) 5 V rail) |
| Grounds | 5 V return to the single star ground at the CobraPin board ground; connection point and routing TBD |

## 2. Mechanical

Placement and mounting: TBD, defined by CAD. Part: 99 × 82 × 30 mm (L × W × H), 0.21 kg, M3 mounting on the bottom and one side per the Mean Well drawing (case 239A), free-air convection cooling.

## 3. Electrical

Values are from the Mean Well LRS-50 series datasheet (2026-12-15); none is bench verified.

| Item | LRS-50-5 datasheet value | Note |
|---|---|---|
| Output | 5 V, 0 to 10 A, 50 W | Load 6.43 A is 64% |
| Adjust range, tolerance | 4.5 to 5.5 V; ±2.0% (includes setup, line and load) | Trim to 5.0 V |
| Ripple and noise | 80 mVp-p (20 MHz, 0.1 µF and 47 µF at the output) | Note 7: below 50% load (under 5 A) burst operation can exceed this; amount not specified |
| Input | 85 to 264 VAC, 47 to 63 Hz; 0.95 A at 115 VAC; efficiency 83% typical | About 6.6 W dissipated at 6.43 A (calculated) |
| Inrush | 45 A cold start at 230 VAC | 115 VAC value not given; relevant to F_AC and DP-13 Master power switch |
| Setup, rise, hold-up | 2000 ms and 30 ms at 115 VAC; hold-up 12 ms at 115 VAC (full load) | Relevant to the LED data driven while 5 V is off (Electrical Master note) |
| Derating | 100% to 40 °C, falling to 60% at 70 °C (115 VAC curve) | 6.43 A holds to about 67 °C ambient (read from the graph) |
| Overload | 110 to 150% of rated power (11 to 15 A), hiccup, auto-recovers | Above the CobraPin F4 holder (10 A) |
| Overvoltage | 5.9 to 7.3 V, shuts down, recovers after re-powering | Above the WS2812B absolute maximum VDD of 5.3 V (Worldsemi datasheets); chip in the BTF-LIGHTING disk not identified |
| Terminals | Screw terminals: L, N, FG, −V, +V (one screw each for −V and +V) | Wire size, torque and current rating are not on the datasheet; split to the two rails at a distribution point (TBD) |
| Safety | UL 62368-1, IEC 62368-1; O/P to FG withstand 1.25 kVAC | |

Open: LED feed-point fusing and the F_5V_LED and F_5V_LOGIC ratings (TBD, with the LED firmware brightness cap); overvoltage margin against the 5.3 V limit; light-load ripple; group 3 5 V feed; 5 V return routing to the star ground.

## 4. Software

N/A

## 5. Acceptance Criteria

TBD
