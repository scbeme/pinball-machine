# DP-29 24 V coil supply

**Revision:** 20261227-01 · **Source:** PMDD Table 5.3-3 (P-02, P-04, P-05, P-10), Table 5.3-4

## 1. Requirements

| Item | Requirement |
|---|---|
| Function | 24 V DC to the coils through F_MAIN and CobraPin coil power input J9, and to the 24 V inductive proximity sensors through fused feed F_SENS |
| Supply rating | TBD (current rating). Measured basis: 16.99 A four-coil fire peak, cap-buffered, and 2.00 A with three flipper coils holding (one coil 4.247 A fire, 0.668 A hold; [solenoid current and PWM test](../../../system/system_common_components/tests/test_solenoid_current.md)) |
| Overload protection | Constant-current limiting, confirmed on the datasheet of the exact model. A supply that shuts down or hiccups on overload is not used |
| Bulk filter | CobraPin on-board 2 × 10,000 µF; no external capacitor bank |
| Discharge | Bleeder resistor across J9 +24 V and GND; LED driven from capacitor voltage (on = charged); posted wait-time label. Value and discharge time TBD |
| Fusing | F_MAIN on the coil rail, ahead of J9. F_SENS on the sensor feed: slow-blow, rated above operating current and below sustained-fault level. Ratings TBD. Coil bank fuses F1–F3 are on the CobraPin board |
| Distribution | Supply output to F_MAIN, then J9 pins 3 and 4; return from J9 pins 1 and 2. Supply output to F_SENS, then the sensors. Fuse holders and terminals TBD |
| Wiring | Wire gauge for the coil-rail trunk (supply to J9) and the F_SENS feed TBD. Coil wire: Electrical Master |
| Fuse and bank table | [Electrical Master](../../../system/electrical_master.md#safety-architecture) |

## 2. Mechanical

TBD, defined by CAD.

## 3. Electrical

TBD

## 4. Software

N/A

## 5. Acceptance Criteria

TBD
