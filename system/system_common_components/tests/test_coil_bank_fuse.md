# Test Card — Coil Bank Fuse Test

**Revision:** 20261223-03

**Supersedes:** 20261223-02

## Header

| Field | Value |
|---|---|
| Test ID / name | Coil bank fuse test |
| Device ID and name | DP-28A CobraPin Pinball Controller, bank fuses F1, F2 and F3 |
| Date | 2026-12-23 |
| Tester | Scott |
| Status | Not run. Runs after the [Solenoid current and PWM test](test_solenoid_current.md) |

## Objective

| Test | Objective |
|---|---|
| 1. Worst-case play | The slow-blow bank fuse survives normal play |
| 2. Stuck coil | The fuse opens on one stuck-on coil |
| 3. Littelfuse comparison | The BOJACK fuse opens within the Littelfuse 218 time limits (IEC 60127-2 Sheet 3) |

## Worst cases

| Case | Coils | On one fuse |
|---|---|---|
| Worst-case play: left flipper button, right flipper button and a pop bumper together | 4: DC-04A upper-left, DC-04B lower-left and DC-04C lower-right Flipper assembly coils, one DC-01 Pop bumpers coil | 3 on CobraPin F1 (DC-04A, DC-04C, DC-01); 1 on CobraPin F2 (DC-04B) |
| Fault | One coil stuck fully on | 1 |

## Fuses to test

BOJACK 5×20 mm slow-blow glass fuse kit, 5 pieces per rating. I1 = one-coil current at 24 V from Test A of the solenoid card.

| Order | Fuse marking | Use | Condition |
|---|---|---|---|
| 1 | **T1.6AL250V** | Test first. Uses 4 pieces: the Test 1 fuse is reused as the first Test 2 fuse | I1 at least 3.4 A |
| 2 | T2AL250V | Only if 1.6 A opens in Test 1 | I1 at least 4.2 A |
| 3 | T1.25AL250V | Only if 1.6 A takes longer than 4 s in Test 2 | — |

Condition: a time-lag (T) fuse must open at 210 % of its rating, so I1 must be at least 2.1 × the rating. A replacement rating must pass Tests 1 and 2.

## Equipment

| Item | Test 1 | Tests 2 and 3 |
|---|---|---|
| Bench supply, Jesverty SPS-3010X, 30 V / 10 A, OCP function off | 24.0 V, limit 6 A | 24.0 V, limit = test current (constant current) |
| Fuse under test | F1 holder | F1 holder |
| Solenoid JF-1039B, Fluke 177 | As in the solenoid card | Disconnected |
| Blue Pill | Solenoid test firmware, USB-C to the MacBook Air | USB unplugged |
| Klein CL800 | — | DC amps, zeroed, clamped around the CL800 test loop |
| Phone | — | Video showing the fuse glass and the supply display together |
| Safety | Eye protection | Eye protection |

## Test 1 — Worst-case play (fuse must survive)

**Setup:** same wiring as the [Solenoid current and PWM test](test_solenoid_current.md), with the fuse under test in F1 in place of the 4 A fuse.

One 290 ms pulse through one coil heats the fuse about as much as 3 coils firing together for 32 ms.

| Step | Action |
|---|---|
| 1 | Supply off. New T1.6 A fuse in F1 |
| 2 | Inline switch ON, supply output on. D1 green LED lights |
| 3 | Send 10 pulses, 10 s apart: `coils` 1, `fire_step` 32, `read_ms` 290, command `read fire` |
| 4 | Pass: D1 stays lit after all 10. Keep this fuse for Test 2 |

## Tests 2 and 3 — Constant current through the fuse

The supply takes the place of the stuck coil. The fuse responds only to current, so no coil is needed.

![Setup for Tests 2 and 3](test_coil_bank_fuse_setup.png)

### Connections (supply off, USB unplugged)

| # | From | To |
|---|---|---|
| 1 | Supply + through the inline ON-OFF switch (unchanged) | Power board, "Pwr Supply +24V" screw |
| 2 | Supply −, **moved** from the "Pwr Supply GND" screw | Driver 1, +24 V screw (bottom of the 3-position block), in place of the Fluke 177 lead |

Disconnect the solenoid and Fluke 177. Nothing is connected to the "Pwr Supply GND" screw. Current flows only through F1 and the CL800 test loop.

### Test currents (1.6 A fuse)

| Test | Current | % of rating | Littelfuse 218 opening time | Fuses |
|---|---|---|---|---|
| 2. Stuck coil | 4.40 A | 275 % | 0.6 to 10 s | 3 |
| 3. Littelfuse comparison | 6.40 A | 400 % | 0.15 to 3 s | 1 |

4.40 A stands for a stuck coil when I1 is 4.4 to 4.9 A. Outside that range, stop and set the Test 2 current again. For another fuse rating, Test 2 stays at 4.40 A and Test 3 is not run.

### Procedure

| Step | Action |
|---|---|
| 1 | Set the current: disconnect both supply leads from the rig and clip them together. Set 24.0 V, output on, adjust to the test current, output off. Reconnect |
| 2 | Fit the fuse. Inline switch ON, supply output still off |
| 3 | Start the video, then supply output on. Read the CL800 |
| 4 | The fuse opens: current drops to 0 and the display rises to 24 V. **If it has not opened after 10 s, supply output off** |
| 5 | Supply output off, inline switch OFF. Time to open = output on to current 0, from the video |
| 6 | Next fuse. No cooling wait |

First Test 2 fuse: the fuse that survived Test 1, cooled for 5 minutes.

## Results

| Test | Requirement | Result | Pass / Fail |
|---|---|---|---|
| Fuse rating tested | — | | — |
| 1 Worst-case play, 10 pulses | Fuse does not open | | |
| 2 Stuck coil, fuse 1 (from Test 1): current / time | 4 s or less | | |
| 2 Stuck coil, fuse 2: current / time | 4 s or less | | |
| 2 Stuck coil, fuse 3: current / time | 4 s or less | | |
| 3 Comparison at 275 %: the 3 times from Test 2 | 0.6 to 10 s | | |
| 3 Comparison at 400 %: current / time | 0.15 to 3 s | | |

A time under 0.6 s in Test 2 is safe, but does not match the Littelfuse limits. The 4 s limit is 5 s, the estimated safe time for a stuck coil, less a margin because a real coil's current falls as it heats.

## Limits of this test

| Item | Note |
|---|---|
| Comparison | Shows whether the BOJACK fuses open within the Littelfuse time limits at two currents. It is not an IEC 60127-2 compliance test and does not measure melting I²t |
| Hard short | Not tested |
| Brand | Results apply to BOJACK fuses of the tested rating. Another brand is retested |

## Deviations from the final design

| Item | Rig | Final design | Reason |
|---|---|---|---|
| Play test pulse | One coil for 290 ms | 3 coils for 32 ms | Same fuse heating (approximate) with one solenoid |
| Stuck coil | Supply in constant current | JF-1039B coil | No risk to a solenoid; steady current |
| Fuse holder | Power board F1 | CobraPin F1–F3 holders | Rig |
| Fuse | BOJACK, marked 250 V, no DC rating | DC-rated part not selected | On hand |

## Supersedes

- 20261223-02 (Test 2 used a solenoid and a jumper; comparison test added).
