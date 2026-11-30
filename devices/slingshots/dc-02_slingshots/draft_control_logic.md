# DC-02 Slingshots — Control logic

**Revision:** 20261129-01

| Item | Definition |
|---|---|
| Trigger | Either of the two parallel leaf switches closes the processor board 0 input on ring deflection; board 0 (OPP firmware) fires the solenoid. No hardware autofire |
| MPF | One `autofire_coils` entry per slingshot; MPF receives the switch event for scoring |
| Fire pulse width and maximum rate | TBD |
| IWDG | Independent watchdog: a firmware hang must end drive. OPP watchdog behaviour not verified |
| Gate pulldown | CobraPin 10 kΩ gate pulldown holds the MOSFET off when the processor output floats |
| Shorted driver | Not covered by firmware; the bank fuse is not expected to open at about 4.5 A. Covered by the 24 V coil-rail current detect (implementation TBD; see [Electrical Master](../../../system/electrical_master.md)) opening K1 |
