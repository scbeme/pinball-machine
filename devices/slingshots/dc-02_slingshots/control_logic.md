# DC-02 Slingshots — Control logic

**Revision:** 20261227-01

**Status:** In Progress

| Item | Definition |
|---|---|
| Trigger | Either of the two parallel leaf switches closes the processor board 0 input on ring deflection; board 0 (OPP firmware) fires the solenoid. No hardware autofire |
| MPF | One `autofire_coils` entry per slingshot; MPF receives the switch event for scoring |
| Fire pulse width and maximum rate | TBD |
| IWDG | Independent watchdog: a firmware hang must end drive. OPP watchdog behaviour not verified |
| Gate pulldown | CobraPin 10 kΩ gate pulldown holds the MOSFET off when the processor output floats |
| Shorted driver | Not covered by firmware. Covered by the CobraPin bank fuse (T1.6A slow-blow (Littelfuse 218), provisional; see [Electrical Master](../../../system/electrical_master.md#safety-architecture)) |
