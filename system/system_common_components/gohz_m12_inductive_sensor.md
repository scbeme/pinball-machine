# GoHz M12 inductive proximity sensor (common component)

**Revision:** 20261129-01 · **Used by:** DP-18 Rollover sensor (including the outlane sensors that trigger DC-03 Outlane save gate/deflector), DB-01 Scoop/hole, DB-03 Ball trough, DB-04 Shooter lane ball-present sensor

Common electrical interface: 24 V supply; NPN NO (sinking) output to a CobraPin direct switch input (J1–J5); sensor 0 V to the connector ground pin (pin 5). Inductive sensing is immune to magnetic fields from nearby solenoids and magnets, so no shielding or magnetic keep-out distance is required.

| Spec | Value |
|---|---|
| Model | M12 inductive proximity, unshielded, NPN NO, 3-wire DC |
| Output | NPN NO (sinking) |
| Housing / material | Unshielded, M12 thread; nickel-plated brass body, ABS sensing face |
| Sensing distance, Sn | 4 mm ±10% |
| Standard detection object | Iron 15×15×1 mm |
| Detection object | Magnetic/ferrous metal; detection distance decreases for non-magnetic metal |
| Hysteresis (delay distance) | ≤10% of Sn |
| Supply voltage | 6–36 VDC (12–24 VDC nominal) |
| Output (control) current | ≤300 mA |
| Supply (consumption) current | ≤13 mA |
| Response frequency | 1 kHz (DC) |
| Operating temperature / humidity | −30 to +65 °C; 35–95% RH (no freeze, no dew) |
| Temperature influence | ±15% of Sn over −30 to +65 °C |
| Supply-voltage influence | ±10% of Sn over ±15% supply |
| Protection (loop) | Reverse polarity, load short circuit, surge absorption |
| Protection class | IP67 |
| Withstand voltage / insulation | AC 1000 V 50/60 Hz 1 min; ≥50 MΩ (charging part to housing) |
| Cable length | 1.2 m (47 in) |
| Wire count and color code | 3-wire DC; industry-standard NPN colors (brown +V, blue 0 V, black output) — not stated in datasheet |
| Detection distance, 22 mm ferrous ball | Not recorded (bench-measure; the 4 mm Sn is for the 15×15×1 mm target) |
| On-state residual voltage | Not recorded |
| Off-state leakage current | Not recorded |
| Body length | Not recorded |
| Thread length | Not recorded |
| Minimum sensor-to-sensor spacing | Not recorded |
| Metal-free zone around sensing face | Not recorded |

## Input interface (24 V sensor to CobraPin 3.3 V input)

The NPN output only sinks to ground when a target is present. No external components are fitted: each input uses the CobraPin on-board circuit and the processor pull-up, so the HIGH level is set by the 3.3 V rail.

| Element | Location | Purpose |
|---|---|---|
| Resettable fuse, in series | CobraPin | Limits fault current |
| Clamp diodes to 3.3 V and ground | CobraPin | Holds the processor pin within the 3.3 V rail |
| Pull-up to 3.3 V | STM32 internal (weak), enabled by OPP firmware (setting not verified) | Sets HIGH |

Wiring: output (black) to the input pin; sensor 0 V (blue) to the ground pin (pin 5) of the same input connector; 24 V sensor supply return to the star ground. Firmware logic is active-LOW (target present = 0).

## Bench checks

| Check | Pass criterion | Result |
|---|---|---|
| Output voltage, measured before the first connection to CobraPin | Output sources no voltage, with and without a target | Not run |
| Full cable run connected to a CobraPin input | No false triggers | Not run |
