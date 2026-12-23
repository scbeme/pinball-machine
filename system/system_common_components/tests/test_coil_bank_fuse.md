# Test Card — Coil Bank Fuse Test

**Revision:** 20261223-02

## Header

| Field | Value |
|---|---|
| Test ID / name | Coil bank fuse test |
| Device ID and name | DP-28A CobraPin Pinball Controller, bank fuses F1, F2 and F3 |
| Date | 2026-12-23 |
| Tester | Scott |
| Status | Not run. Runs after the [Solenoid current and PWM test](test_solenoid_current.md), with the same wiring and solenoid |

## Objective

Confirm on the bench that the slow-blow bank fuse survives worst-case play and opens on one stuck-on coil.

## Worst cases

| Case | Coils | On one fuse |
|---|---|---|
| Worst-case play: left flipper button, right flipper button and a pop bumper together | 4: DC-04A upper-left, DC-04B lower-left and DC-04C lower-right Flipper assembly coils, one DC-01 Pop bumpers coil | 3 on CobraPin F1 (DC-04A, DC-04C, DC-01); 1 on CobraPin F2 (DC-04B) |
| Fault | One coil stuck fully on | 1 |

## Fuses to test

BOJACK 5×20 mm slow-blow glass fuse kit, 5 pieces per rating. I1 = one-coil current at 24 V from Test A.

| Order | Fuse marking | Use | Condition |
|---|---|---|---|
| 1 | **T1.6AL250V** | Test first | I1 at least 3.4 A |
| 2 | T2AL250V | Only if 1.6 A opens in Test 1 | I1 at least 4.2 A |
| 3 | T1.25AL250V | Only if 1.6 A does not open within 5 s in Test 2 | — |

Condition: a time-lag (T) fuse must open at 210 % of its rating, so I1 must be at least 2.1 × the rating. A replacement rating must pass both tests.

## Hardware setup

Same wiring as the Solenoid current and PWM test, with two changes: the fuse in F1, and a jumper for Test 2.

![Fuse test setup](test_coil_bank_fuse_setup.png)

### Equipment

| Item | Setting |
|---|---|
| Bench supply, Jesverty SPS-3010X, 30 V / 10 A | 24.0 V, limit 6 A. OCP function off, so the fuse opens and not the supply |
| Solenoid | JF-1039B on driver 1, the one used for the coil test |
| Fluke 177 | DC amps, 10 A input, in series with the coil |
| Jumper (J) | 18 AWG, driver 1 **coil** screw (middle) to driver 1 **GND*** screw (top). Test 2 only. It bypasses the MOSFET, as if the MOSFET had failed shorted |
| Phone | Video of the D1 green LED, with a running timer in view |
| Blue Pill | Solenoid test firmware, A8 and G wired as in the coil test |
| Safety | Eye protection. Solenoid on a non-flammable surface |

## Test 1 — Worst-case play (fuse must survive)

One 290 ms pulse through one coil heats the fuse about as much as 3 coils firing together for 32 ms.

| Step | Action |
|---|---|
| 1 | Supply off, no jumper. Record the cold coil resistance. New T1.6 A fuse in F1 |
| 2 | Inline switch ON, supply output on. D1 green LED lights |
| 3 | Send 10 pulses, 10 s apart: `coils` 1, `fire_step` 32, `read_ms` 290, command `read fire` |
| 4 | Pass: D1 stays lit after all 10 |

## Test 2 — Stuck coil (fuse must open within 5 s)

| Step | Action |
|---|---|
| 1 | Supply output off, inline switch OFF. Fit the jumper (J). New fuse in F1. Solenoid cooled to room temperature |
| 2 | Inline switch ON, supply output still off. Start the video with D1 and the timer in view |
| 3 | Supply output on. D1 lights and the solenoid pulls in. Read the Fluke 177 |
| 4 | D1 goes out when the fuse opens. **If D1 is still lit at 5 s, turn the inline switch OFF:** the fuse fails |
| 5 | Supply output off, inline switch OFF. Time to open = time D1 was lit in the video |
| 6 | Cool the solenoid to room temperature, at least 15 minutes. Repeat for 3 fuses in total |
| 7 | After the last run and cooling, remove the jumper and record the coil resistance |

Stop for smoke, smell or a solenoid too hot to approach.

## Results

| Test | Requirement | Result | Pass / Fail |
|---|---|---|---|
| Fuse rating tested | — | | — |
| 1 Worst-case play, 10 pulses | Fuse does not open | | |
| 2 Stuck coil, fuse 1: current / time to open | 5 s or less | | |
| 2 Stuck coil, fuse 2: current / time to open | 5 s or less | | |
| 2 Stuck coil, fuse 3: current / time to open | 5 s or less | | |
| Coil resistance, cold: before / after | Within 0.2 Ω; no smoke or burning | | |

## Deviations from the final design

| Item | Rig | Final design | Reason |
|---|---|---|---|
| Play test pulse | One coil for 290 ms | 3 coils for 32 ms | Same fuse heating (approximate) with one solenoid |
| Fuse holder | Power board F1 | CobraPin F1–F3 holders | Rig |
| Supply | Bench supply | DP-29 24 V coil supply with CobraPin 2 × 10,000 µF | Machine supply not selected |
| Fuse | BOJACK, marked 250 V, no DC rating | DC-rated part not selected | On hand. Results apply to this brand and rating; another brand is retested. Tests a stuck coil only, not a hard short |

## Supersedes

None (new card). Replaces the fuse sections of test_solenoid_current.md 20261221-01.
