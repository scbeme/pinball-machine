# Test Card — Solenoid Fire Modes and Heating (JF-1039B Bench Rig)

**Revision:** 20261207-01

**Supersedes:** 20261130-02

## Header

| Field | Value |
|---|---|
| Test ID / name | Solenoid fire modes and heating |
| Device ID and name | DC-04 Flipper assembly; DC-05 Drop target bank (side-by-side); DC-06 Drop target (single); DC-07 Drop target 4-blade (inline); DC-02 Slingshots; DC-01 Pop bumpers; DC-03 Outlane save gate/deflector; DB-01 Scoop/hole; DB-03 Ball trough |
| Date | 2026-12-07 |
| Tester | Scott |
| Status | Planned. Rig not built; firmware not written. No results recorded. |
| Step 0 | Upload this test's firmware before every run ([USB bootloader card](test_bluepill_usb_bootloader.md), USB upload procedure) |

## Test Setup

One perf board copy of a CobraPin v2.01 coil channel (power board plus one solenoid driver board) and one device-selectable test firmware (Blue Pill) test the JF-1039B at the fire parameters of each device. All solenoid firing runs through firmware (no hardware autofire), as in the final machine; the final machine runs OPP firmware and the rig runs custom test firmware. The coil is the same JF-1039B for every mode, so the thermal characterization (T3) runs once and each mode maps its average power onto it. All measurements use the Fluke 177.

### Fire categories and modes

| Category | Mode | Devices | Fire | Hold | Inputs not yet defined in the device docs |
|---|---|---|---|---|---|
| A: pulse + PWM hold | A1 | DC-04 Flipper assembly | Full power to end of stroke, 24 V | OPP hold pattern while the button is held; ends on release | Fire pulse width, hold step, max-on timer, refire limit (this card sets them) |
| A: pulse + PWM hold | A2 | DC-05 Drop target bank (side-by-side); DC-06 Drop target (single); DC-07 Drop target 4-blade (inline) | Full power to end of stroke (plunger fully retracted), 24 V | OPP hold pattern for a 25–30 ms dwell, then release; hold step bench-tuned | Hold step, reset rate |
| B: pulse only | B | DC-02 Slingshots; DC-01 Pop bumpers; DC-03 Outlane save gate/deflector; DB-01 Scoop/hole; DB-03 Ball trough | One firmware pulse per trigger, 24 V (DB-01 and DB-03: full-power eject) | None | Pulse width and maximum rate per device |

Coil per device: JF-1039B for DC-04, DC-05, DC-06, DC-07, DC-02, DB-01, DB-03. DC-01 and DC-03: coil part TBD, so their rows run only if the part is a JF-1039B or the rig coil is changed. DB-02 Ball lock: design TBD, excluded.

### OPP hold pattern (replicated by the test firmware)

Source: openpinballproject/opp commit c639757, `Stm32Workbench/OppGen3/Src/Common/digital.c` (`PWM_MASK`, entry 2 × step − 1); version constant 3.0.0.1. The pattern repeats every 16 ms as 32 slots of 0.5 ms; the on slots are spread through the 16 ms, not one block per period. Equivalence of this source to the prebuilt OPP image is not verified.

| Step | Duty (step / 16) | On pulses per 16 ms | Longest on, ms | Longest off, ms |
|---|---|---|---|---|
| 1 | 6.25 % | 2 | 0.5 | 9.5 |
| 2 | 12.50 % | 4 | 0.5 | 6.0 |
| 3 | 18.75 % | 6 | 0.5 | 4.0 |
| 4 | 25.00 % | 8 | 0.5 | 3.0 |
| 5 | 31.25 % | 9 | 1.0 | 2.0 |
| 6 | 37.50 % | 10 | 1.5 | 2.0 |
| 7 | 43.75 % | 10 | 1.5 | 1.5 |
| 8 | 50.00 % | 11 | 1.5 | 1.5 |
| 9 | 56.25 % | 10 | 1.5 | 1.5 |
| 10 | 62.50 % | 10 | 2.0 | 1.5 |
| 11 | 68.75 % | 9 | 2.0 | 1.0 |
| 12 | 75.00 % | 8 | 3.0 | 0.5 |
| 13 | 81.25 % | 6 | 4.0 | 0.5 |
| 14 | 87.50 % | 4 | 6.0 | 0.5 |
| 15 | 93.75 % | 2 | 9.5 | 0.5 |

Calculated from the source table.

### Rig summary

| Item | Value |
|---|---|
| Build | Two perf boards: +24 V power board and one solenoid driver board (copy of one CobraPin v2.01 coil channel); channel 2 DNP |
| Supply | Owned regulated bench supply, 30 V / 5 A maximum; constant-voltage and constant-current use (constant-current mode not verified). Run at 12 V first, then 24 V; current limit about 3 A at 12 V and about 5 A at 24 V; 1.5 A for T3. F1 stays 4 A slow-blow |
| Power path | +V, coil, drain, source and ground runs are 18 AWG wire or perf-board traces sized for 4.5 A per channel (Scott) |
| Controller | Blue Pill STM32F103C8T6 (USB-C board), powered from USB |
| Toolchain | PlatformIO on the MacBook Air |
| Upload and settings | USB bootloader upload and USB virtual serial on the same USB-C cable. An ST-Link is needed only for the one-time bootloader install |
| Trigger path | Test firmware drives the MOSFET gate (fire pulse, then hold pattern in category A; fire pulse only in category B) |
| Channel assignment | Channel 1: PA8 (final J7 pin 1, coil 0-0-1, DC-04B Flipper lower-L) with SW1 on PB12 (final J1 pin 2, switch 0-0-1, DP-09L Flipper button L). Channel 2, DNP: PA9 (final J7 pin 2, coil 0-0-2, DC-02A Slingshot L) with SW2 on PB13 |
| Solenoid | JF-1039B, 5.2–5.4 Ω bench resistance; plunger return spring and C-clip removed (default drop-target configuration; configuration per run to be recorded) |
| Meter | Fluke 177 only. DC V 6.000 V range: 1 mV, ±(0.09 % + 2 counts). DC A: 60 mA / 400 mA / 6 A / 10 A ranges, about ±(1.0 % + 3 counts), burden 37 mV/A on the 10 A input, 4 updates/s. It cannot capture the 50 ms fire peak. Current is measured on the A (10 A) jack only |

### Rig boards and wiring

![Rig boards and daisy-chain wiring](draft_solenoid_rig_interconnect.png)

Board drawing labels that differ from Figure 1 and the parts table:

| Figure 1 | Board drawing |
|---|---|
| R1 100 Ω | R7 |
| R2 10 kΩ | R1 |
| R3 1 kΩ | R6 |
| R8 100 kΩ | R8 |
| D1 1N4007 | Labeled C1 |
| C1 2200 µF | C2 |
| R11 2.2 kΩ | R2 |
| D5 fuse-good LED | D1 |

| Connection | Rule |
|---|---|
| Power board test jumper | Stays fitted. It reads supply current, which is not coil current during PWM hold |
| Coil current (JT1) | Fluke in series with one coil lead, between the coil and the driver board 2-position terminal |
| Gate signal | PA8 to the driver board 3-position terminal, pin 1 (left). The drawing label reads "GATE OUT > GPIO IN"; the signal runs from the GPIO to the gate |
| SW1 | PB12 to GND (not on the board drawing) |

### Schematic

![Figure 1 — JF-1039B solenoid bench rig](solenoid_heating_rig_schematic.svg)

[Figure 1 (standalone SVG)](solenoid_heating_rig_schematic.svg)

**Net table**

| Net | Connections |
|---|---|
| VIN | Bench supply +, F1 input |
| +V (12 V / 24 V) | F1 output, C1 +, L1 top terminal (TP1), L2 top terminal (DNP), D1 cathode (band), D2 cathode (DNP), R11 |
| FUSE_LED | R11, D5 anode; D5 cathode to GND (lit while F1 is intact) |
| COIL_LO1 / COIL_LO2 | L1 (TP2) / L2 bottom terminal, JT1 / JT2 terminal 1 |
| DRAIN1 / DRAIN2 | JT1 / JT2 terminal 2, Q1 / Q2 pin 2 (D), D1 / D2 anode |
| SOL1 / SOL2 | U1 PA8 / PA9, R1 / R4 (U1 side), R2 / R5 top, R3 / R6 top |
| GATE1 / GATE2 | R1 / R4 (Q side), Q1 / Q2 pin 1 (G), R8 / R9 (other end to source) |
| LED1 / LED2 | R3 / R6 bottom, D3 / D4 anode; cathode to GND |
| SW1_IN / SW2_IN | SW1 / SW2, U1 PB12 / PB13 (internal pull-up enabled in firmware; switch closes to GND) |
| USB | U1 on-board USB-C connector (PA11 / PA12) to the MacBook Air through a USB-C to A adapter and an A to C cable |
| STAR GND | Power board ground (supply − terminal net). Q1 / Q2 source, R8 / R9, C1 −, R2, R5, D3, D4, D5, SW1, SW2 and U1 GND each return to this one point |

**Parts table and BOM** *(no prices; Scott handles procurement; Status: Required = needed for the channel-1 rig, Optional = convenience or spare, DNP = channel 2, populated for a second-coil test)*

| Ref | Part | Value | Qty | Status | Note |
|---|---|---|---|---|---|
| U1 | Blue Pill STM32F103C8T6, USB-C board | 3.3 V logic | 1 | Required | With the USB bootloader installed |
| Q1 | IRLZ44NPbF, TO-220 | 55 V | 1 | Required | Pins 1 G, 2 D, 3 S; RDS(on) max 0.035 Ω at 4 V (21 A), 0.025 Ω at 5 V, 0.022 Ω at 10 V; VGS(th) 1.0–2.0 V; RθJA 62 °C/W. Not specified at a 3.3 V gate, and not measured by this test at the fire current |
| L1 | JF-1039B solenoid | 5.2–5.4 Ω | 1 | Required | No manufacturer datasheet; reseller duty under 2 s per activation |
| D1 | 1N4007 | 1000 V, 1 A | 1 | Required | Flyback, anode at DRAIN1, cathode (band) at +V |
| R1 | Resistor | 100 Ω | 1 | Required | Gate series. A 3.3 V step across 100 Ω is about 33 mA peak; the GPIO output impedance limits it to about 20 mA, under the 25 mA per-pin absolute maximum (STM32F103x8/xB Table 37 output levels) |
| R2 | Resistor | 10 kΩ | 1 | Required | Gate pulldown, GPIO side |
| R3 | Resistor | 1 kΩ | 1 | Required | Gate LED series, GPIO side |
| R8 | Resistor | 100 kΩ | 1 | Required | Gate to source; holds the gate off if the GNDREF wire opens |
| D3 | LED, 3 mm green | — | 1 | Required | Gate indicator |
| SW1 | Pushbutton | — | 1 | Required | Fire input, PB12 |
| F1 | Slow-blow fuse, Littelfuse 218 series (004.), 5×20 mm, with holder | 4 A | 1 | Required | Nominal melting I²t 69.1 A²s (test condition not stated); the datasheet gives no DC current rating; fire-pulse I²t at most 1.0 A²s (4.5² × 0.05); about 3.2 A RMS at a 100 ms refire interval (calculated). Does not protect the coil in a stuck-on fault. Channel 2 stays DNP, so F1 stays 4 A |
| C1 | Electrolytic | 2200 µF 50 V | 1 | Required | Supply decoupling only; the 4.5 A × 50 ms fire pulse comes from the bench supply (2200 µF alone would droop about 100 V over the pulse). Candidate: Rubycon YXJ 50YXJ2200M16X35.5 — 16 mm diameter, 7.5 mm lead spacing, 37.5 mm max seated height, ripple 3150 mA rms at 105 °C / 100 kHz (Rubycon sheet RYXJ-1039-1; DigiKey) |
| — | 18 AWG wire, perf board | — | as needed | Required | All high-current paths |
| JT1 | Break point in one coil lead | — | 1 | Required | Lead connected straight in normal running; the Fluke 177 is put in series for coil current |
| — | USB-C to A adapter and A to C cable | — | 1 | Required | Power, upload and serial |
| — | Bench supply; Fluke 177 | — | — | Owned | |
| — | Thermometer (room temperature) and timer | — | 1 each | Required | T_cold and time since stop |
| D5 | LED | — | 1 | Optional | Fuse-good indicator |
| R11 | Resistor | 2.2 kΩ ½ W | 1 | Optional | D5 series |
| — | Spare 1N4007; Kapton tape | — | 1 each | Optional | |
| L2 | JF-1039B solenoid | 5.2–5.4 Ω | 1 | DNP | Second-coil test |
| Q2 | IRLZ44NPbF | — | 1 | DNP | |
| D2 | 1N4007 | — | 1 | DNP | |
| R4 / R5 / R6 | Resistors | 100 Ω / 10 kΩ / 1 kΩ | 1 each | DNP | Gate network, channel 2 |
| R9 | Resistor | 100 kΩ | 1 | DNP | Gate to source, channel 2 |
| D4 | LED, 3 mm green | — | 1 | DNP | |
| SW2 | Pushbutton | — | 1 | DNP | PB13 |
| JT2 | Break point in one coil lead | — | 1 | DNP | Same as JT1 |

### Deviations from the final design

| Item | Rig | Final design (reference) | Reason |
|---|---|---|---|
| Build | Perf board copy of one channel | CobraPin v2.01 circuit board | Rig driver choice (Scott) |
| R8 / R9 | 100 kΩ gate to source | None | Gate held off if the GNDREF wire opens (Scott, 2026-12-02) |
| D3 / D4 | Green LED | Yellow LED | Rig board layout (Scott) |
| Firmware | Custom test firmware | OPP 3.0.0.1 | Test firmware choice (Scott) |
| Hold pattern | Copied from the OPP source; output timing not measured | Generated by OPP | Source-to-image equivalence not verified |
| Q1 / Q2 | IRLZ44NPbF, TO-220 | LSGG10R085W3, TO-252 | No manufacturer datasheet found for the CobraPin MOSFET |
| D1 / D2 | 1N4007, through-hole | 1 A 1000 V, SOD-123 | Through-hole package |
| F1 | 4 A slow-blow on the rig supply | CobraPin F2 bank fuse, 5×20 mm slow-blow, rating TBD (10 A maximum) | Bench protection |
| C1 | 2200 µF; no surge limiter | 2 × 10,000 µF with TH1 NTC 1.5 Ω in series with J9 | Supply decoupling only |
| Switch input | Direct to PB12 / PB13 | Resettable fuse and 3.3 V clamp per input | Short bench wiring |
| SW2 on PB13 | Fires channel 2 (DNP) | PB13 is DP-09R Flipper button R, which fires coil 0-0-9 (DC-04C Flipper lower-R) | Second-coil test input |
| JT1 / JT2 | Break point in the coil lead | None | Fluke 177 current reading |
| D5 / R11 | Fuse-good LED | CobraPin on-board bank indicator LEDs | Indication; optional |
| Grounds | Star at the power board ground | Machine single star ground | Single-supply rig |
| Load | Bench coil with plunger load per run | Device mechanism (flipper lever, drop-target lifter, kicker, eject) | Heating depends on the coil's electrical power; mechanical load per device is not on the rig |

Not deviations (mirror the CobraPin channel): low-side N-channel MOSFET; gate network (GPIO → 100 Ω → gate; 10 kΩ pulldown and 1 kΩ + yellow LED on the GPIO side); flyback diode with anode at the coil output and cathode at the coil supply; coil between the output and the supply; firmware-fired; PA8 / PB12 and PA9 pin assignments.

### Test firmware requirements

| Function | Requirement |
|---|---|
| A1 | SW1 press: full on for fire_ms, then the hold pattern at the set step while SW1 stays closed; off on release, including during the fire pulse. Step settable while holding |
| A2 | SW1 press: full on for fire_ms, hold pattern for hold_ms, off |
| B | SW1 press: full on for fire_ms, off |
| Auto run | Repeats the selected mode count times at the set rate (A1 uses hold_ms); a stop command or an SW1 press ends it |
| measure | Full on for up to measure_s, then off (resistance readings at 0.50 A). Accepted only with a typed confirmation |
| cc | Full on for up to cc_s, then off (T3, supply in constant current at or below 1.5 A). Accepted only with a typed confirmation |
| stop | Output off immediately |
| Guards | Output off at reset and boot; hold step capped at step_max; total on time capped at max_on_s (A1, A2, B); minimum refire interval refire_ms; independent watchdog (IWDG) |

Settings over USB serial: mode (A1, A2, B), fire_ms (1–255), step (1–15), step_max, hold_ms, rate, count, refire_ms, max_on_s, measure_s, cc_s.

### Measurement method (Fluke 177 only)

| Quantity | Method |
|---|---|
| Cold resistance R_cold | Coil at room temperature; record T_cold. Supply constant current 0.50 A (voltage setting about 6 V), measure command, Fluke volts on TP1–TP2 (V_cold). Output off, open JT1 and put the Fluke on A in series, measure command, read I. R = V / I. The coil dissipates about 1.3 W during a reading (calculated), so keep readings short |
| Hot resistance after a run | Stop the run and note the time. Set the supply as above, take timed V readings on TP1–TP2, then I at JT1 with the same supply setting. Extrapolate the readings back to the stop time |
| Winding temperature rise | ΔT = (R_hot / R_cold − 1)(234.5 + T_cold), °C |
| Live trend during hold (T6) | Fluke on A at JT1, constant supply voltage: ΔT ≈ (I_start / I_now − 1)(234.5 + T_cold). Assumes continuous coil current (not verified); diode and MOSFET voltage changes with their temperature affect it. The reported temperature is the after-run resistance value |
| Resolution | 1 mV in about 2.65 V is about 0.1 °C (calculated; excludes meter and supply stability) |

Opening JT1 or changing meter jacks is done with the output off.

### Rig limits (starting values; firmware settings)

| Limit | Starting value | Basis |
|---|---|---|
| Supply current limit | 3 A at 12 V; 5 A at 24 V; 1.5 A for T3; 0.50 A for resistance readings | Scott (3 A, 5 A, 1.5 A); the 24 V fire peak is about 4.5 A (calculated), so the 5 A limit leaves about 8% margin |
| Hold step cap | step_max | Prevents commanding a high continuous duty |
| Max-on timer | max_on_s | Stuck-on guard |
| Refire limit | refire_ms | Mashing guard |
| Watchdog | IWDG enabled | Hang guard |
| Stuck-on current detection | None (no current sensing) | Guards are the operator, IWDG and gate pulldown R2 |
| Shorted Q1 | Not covered by firmware; neither F1 nor the supply limit protects the winding (about 109 W; 4.5 A is 113% of 4 A and below the fuse's lowest opening-time row) | Operator switches the supply output off |
| Attendance | Operator at the bench with the supply output switch within reach for every powered run | Stuck-on guard |

### Estimates used for planning (not measurements)

| Item | Value | Basis |
|---|---|---|
| Coil inductance, plunger seated | About 24 mH | Equal-τ scaling from the Stern 090-5041-OT measured pair |
| Coil inductance, plunger withdrawn | About 8 mH | Same |
| Hold at step 3 (18.75 %), 24 V | About 0.7 A average, about 3 W | Calculation from 5.3 Ω and about 0.9 V diode drop, assuming continuous current; excludes ripple |
| Continuous dissipation allowance | About 4 W | Area scaling from Guardian T12x19 solenoid classes |
| T3 step at 1.00 A | About 5.3 W, above the 4 W allowance | Calculation |

### Datasheet-verified inputs

| Item | Result | Source |
|---|---|---|
| CobraPin channel | 100 Ω series gate; 10 kΩ pulldown and 1 kΩ + yellow LED on the GPIO side; MOSFET LSGG10R085W3; flyback 1 A 1000 V SOD-123 | CobraPin v2.01 design files (cobra18t/cobrapin commit db459d9) |
| Blue Pill pin numbers | LQFP48: PA8 29, PA9 30, PA11 32, PA12 33, PB12 25, PB13 26 | STM32F103x8/xB datasheet Table 5 (DS5319 Rev 20) |
| I/O pin current | Absolute maximum 25 mA sunk or sourced per pin; gate current through R1 about 20 mA | STM32F103x8/xB datasheet Tables 7 and 37 |
| Q1 gate drive | RDS(on) not specified at 3.3 V; 3.0 V curves in Figs 1 and 3 not read | IRLZ44NPbF datasheet PD-94831 |
| D1 | 1N4007 trr about 1.5 µs typ (Diotec) to 2 µs max (Vishay) | Diotec and Vishay 1N4007 datasheets |
| F1 | Littelfuse 218: 3.15 A I²t 38.15, 4 A 69.1, 5 A 111 A²s; opening time at least 60 min at 150%, 120 s max at 210%; no DC current rating given | Littelfuse 218 series datasheet |
| C1 candidate | Rubycon YXJ 50YXJ2200M16X35.5: ripple 3150 mA rms at 105 °C / 100 kHz; impedance 0.019 Ω at 20 °C; 10,000 h at 105 °C; 16 mm × 35.5 mm nominal | Rubycon sheet RYXJ-1039-1; DigiKey |
| JT1 | Phoenix MKDS 1,5/2-5,08: 17.5 A nominal, UL 10 A, AWG 30–14 | Phoenix Contact datasheet |
| Meter | Ranges, accuracy, burden and update rate as listed in the rig summary | Fluke 175/177/179 user manual |

Not covered by any datasheet: RDS(on) at a 3.3 V gate; LSGG10R085W3 ratings; the 24/8 mH inductance baseline; the hold and 4 W dissipation estimates.

## Test Results Table

Winding temperature limit: TBD (coil insulation class not documented for the JF-1039B). Rows that cite "limit TBD" cannot be marked PASS until the limit is set. Rows marked "Characterization" record values and have no pass/fail limit. T1, T2 and T4 are retired (they needed current-waveform, voltage-waveform and NTC logging).

| Test Title / Description | Requirement | Result | Pass / Fail |
|---|---|---|---|
| T3 Thermal resistance and time constant (all modes). Constant-current steps (0.50, 0.75, 1.00 A; limit 1.5 A) with the cc command; Fluke volts on TP1–TP2 read each minute until steady; current read at JT1 once per step | Characterization: record R_cold, R_hot, steady-state ΔT per watt, time constant | Not run | — |
| T5 Minimum hold-in and drop-out, mode A1 (DC-04 Flipper assembly). Fire, then lower the hold step until the plunger releases; raise it until it holds under a tap; 12 V then 24 V. Sets hold step and hold voltage | Record the step and average current (Fluke) at release, and with margin under tap | Not run | — |
| T6 Continuous hold heating, mode A1. Fire, then hold at the T5 step until the temperature settles; 12 V then 24 V. Sets hold step, step cap and max-on timer | Steady winding temperature at or below the limit (TBD); record average current, live trend, after-run resistance temperature, time to steady state | Not run | — |
| T7 Repeated-fire (mashing) run, mode A1. Fire pulse of fire_ms at the shortest refire interval, then hold for hold_ms, repeated for a fixed count; 24 V. Sets refire interval limit and fire pulse width | Winding temperature after the run at or below the limit (TBD); no missed or late fire (observed) | Not run | — |
| T8 Timed-hold reset cycle, mode A2 (DC-05, DC-06, DC-07). Full-power fire, hold for a 25–30 ms dwell, release; repeated at the drop-target reset rate (rate TBD) for a fixed count; 24 V. Sets hold step and reset rate limit | Winding temperature after the run at or below the limit (TBD); plunger holds through the full dwell (observed) | Not run | — |
| T9 Pulse-only repeated run, mode B (DC-02 Slingshots, DC-01 Pop bumpers). Fire pulse of the device's width at its maximum rate until the temperature settles; 24 V. Pulse width and rate TBD per device | Steady winding temperature at or below the limit (TBD); record pulse width, rate and Fluke average current (reading stability on a pulsed load not verified) | Not run | — |
| T10 Pulse-only bounding check, mode B (DC-03 Outlane save gate/deflector, DB-01 Scoop/hole, DB-03 Ball trough). Compare each device's average power (pulse width × maximum rate) with the T9 average power; run the device's own rate if higher | Device average power at or below the T9 tested average power, or its own run at or below the limit (TBD) | Not run | — |
