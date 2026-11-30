# DC-04 Flipper assembly — Control logic

**Revision:** 20261130-01

| Item | Definition |
|---|---|
| Drive sequence | Fixed-duration fire pulse, then PWM hold while the button is held; drive ends on release. Hold PWM pattern: 16 ms pattern: 32 × 0.5 ms spread on-off slots, duty = step/16 (step 1–15), fixed by OPP; not bench tested. Fire pulse width, hold duty and hold voltage: TBD |
| Max-on timer | Firmware limit on continuous drive time. Value and OPP/MPF implementation TBD |
| Max-duty clamp | Firmware limit on commanded hold duty. Value and OPP/MPF implementation TBD |
| Stuck-on detection | 24 V coil-rail current detect opens K1 (implementation TBD; see [Electrical Master](../../../system/electrical_master.md)). CobraPin has no coil current sensing |
| IWDG | Independent watchdog: a firmware hang must end drive. OPP watchdog behaviour not verified |
| Gate pulldown | CobraPin 10 kΩ gate pulldown holds the MOSFET off when the processor output floats |
| Shorted driver | Not covered by firmware; the bank fuse is not expected to open at about 4.5 A. Covered by the 24 V coil-rail current detect (implementation TBD) opening K1 |
