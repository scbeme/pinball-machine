# DC-04 Flipper assembly — Control logic

**Revision:** 20261228-01

**Status:** In Progress

| Item | Definition |
|---|---|
| Drive sequence | Fixed-duration fire pulse, then PWM hold while the button is held; drive ends on release. Hold PWM pattern: 16 ms pattern: 32 × 0.5 ms spread on-off slots, duty = step/16 (step 1–15), fixed by OPP; not bench tested. Fire pulse width, hold duty and hold voltage: TBD |
| Max-on timer | Firmware limit on continuous drive time: 2 minutes, a backup for a stuck button or software fault. OPP 3.0.0.1 source has no time limit on a button-driven hold; OPP/MPF implementation TBD |
| Max-duty clamp | Firmware limit on commanded hold duty. Value and OPP/MPF implementation TBD |
| Stuck-on detection | No coil current sensing on CobraPin. A coil stuck on at full current is cleared by the bank fuse (T1.6A slow-blow (Littelfuse 218), provisional); a coil left on at hold level is not |
| IWDG | Independent watchdog: a firmware hang must end drive. OPP watchdog behaviour not verified |
| Gate pulldown | CobraPin 10 kΩ gate pulldown holds the MOSFET off when the processor output floats |
| Shorted driver | Not covered by firmware. Covered by the CobraPin bank fuse (T1.6A slow-blow (Littelfuse 218), provisional; see [Electrical Master](../../../system/electrical_master.md#safety-architecture)) |
