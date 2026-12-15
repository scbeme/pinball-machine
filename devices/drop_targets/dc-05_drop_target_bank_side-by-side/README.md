# DC-05 Drop target bank (side-by-side)

**Revision:** 20261215-02 · Hall perf board layout added

**Common design:** see [Drop Targets — Common Components](../common_components/README.md) (supply, sensor, actuator, drive, lifter, blade, mounting, spring attachment, forward bias, protection, coil termination, controller connections, schematics).

## Functions, constraints, parameters

| Item | Value |
|---|---|
| Function | Bank of targets, side-by-side, right side of playfield (EBD reference layout); drops on hit; resets via solenoid-driven lifter arm |
| Targets (blades) | 7 |
| Magnet | SRENMSMT 6×2 mm |
| Solenoid count | Determined by bench testing of the 7-blade prototype; solenoids lift through one common rod |
| Return spring | McMaster-Carr 9665K84 (catalog data in common components); cut to 38 mm (1.5") free length; end loops formed from the straight-cut ends; ~5 mm extension at flush (43 mm spring length); 27 mm additional extension from flush to full lift (70 mm spring length); housing accepts up to 60 mm end to end at flush |
| Hall board | 7 channels (common design; [Hall board schematic](../common_components/hall_board_schematic.svg); [perf board layout](dc-05_drop_target_hall_perf_bd.png)) |
| Coil terminals | One output terminal per solenoid plus the shared supply terminal (common design) |
| Pin assignments | [Electrical Master I/O map](../../../system/electrical_master.md#io-map) |
