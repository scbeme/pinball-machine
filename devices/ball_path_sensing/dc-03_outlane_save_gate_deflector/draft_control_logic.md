# DC-03 Outlane save gate/deflector — Control logic

**Revision:** 20261129-01

| Item | Definition |
|---|---|
| Trigger | Outlane DP-18 Rollover sensor (DP-18D left, DP-18G right) detects the ball; processor board 0 (OPP firmware) fires the same-side kickback solenoid while enabled. No hardware autofire |
| Rule | One MPF `kickbacks` entry per outlane; MPF ball-save logic (enable and grace period) enables or disables it; no player control |
| Fire pulse width and maximum rate | TBD |
| IWDG | Independent watchdog: a firmware hang must end drive. OPP watchdog behaviour not verified |
| Gate pulldown | CobraPin 10 kΩ gate pulldown holds the MOSFET off when the processor output floats |
| Shorted driver | Not covered by firmware; the bank fuse may not open (coil part TBD). Covered by the 24 V coil-rail current detect (implementation TBD; see [Electrical Master](../../../system/electrical_master.md)) opening K1 |
