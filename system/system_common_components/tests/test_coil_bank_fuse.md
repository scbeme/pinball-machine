# Test Card — Coil Bank Fuse Test

**Revision:** 20261227-07

**Supersedes:** 20261227-05

## Header

| Field | Value |
|---|---|
| Test ID / name | Coil bank fuse test |
| Device ID and name | DP-28A CobraPin Pinball Controller, bank fuses F1, F2 and F3 |
| Date | 2026-12-27 |
| Tester | Scott |
| Status | Run 2026-12-27; results accepted at this stage; re-verification required on the machine prototype |

## Maximum current scenarios

The fuse must accommodate both.

| Item | 1. Normal play maximum | 2. Single coil failure maximum |
|---|---|---|
| Coils | 4 firing together | 1 stuck on |
| Voltage | 24 V, full power | 24 V, full power |
| Duration | One 32 ms fire pulse | Continuous until the fuse opens |
| Current | 16.99 A (4 × 4.247 A) | 4.247 A cold, about 3.8 A warm (estimate) |
| Fuse requirement | Does not open | Opens in 4 s or less |

Fire pulse time is a per-coil software setting and is not yet fixed. Reduced fire power (PWM) may lower scenario 1 on the finished machine.

## Fuse under test

**T1.6AL250V** slow-blow, 5×20 mm (BOJACK kit). **One fuse**: it runs test 1, cools for 5 minutes, then is blown in test 2.

Bench supply for both tests: 30 V / 10 A.

## Test 1 — Normal play maximum (fuse survives)

2 coils for 130 ms heat the fuse at least as much as 4 coils for 32 ms (calculated equal at 128 ms). This also covers the 3-coil rig case. 3 coils (12.74 A) exceed the bench supply limit.

| Item | Setting |
|---|---|
| Bench supply | 24.0 V, current limit 10 A, OCP off |
| Solenoids | 2 × JF-1039B, return spring and C-clip fitted, mounted as in the [Solenoid current and PWM test](test_solenoid_current.md) |
| Fuse under test | F1 holder |
| Blue Pill | Solenoid test firmware, USB-C to the MacBook Air |
| Meters | None |
| Safety | Eye protection |

| # | From (supply off, USB unplugged) | To |
|---|---|---|
| 1 | Supply + through the inline ON-OFF switch | Power board, "Pwr Supply +24V" screw |
| 2 | Supply − | Power board, "Pwr Supply GND" screw |
| 3 | Each solenoid, lead 1 | Its driver's +24 V screw (bottom of the 3-position block), drivers 1 and 2 |
| 4 | Each solenoid, lead 2 | Its driver's coil screw (middle) |
| 5 | Blue Pill A8, A9 | GPIO IN screw of drivers 1, 2 |
| 6 | Blue Pill G | Power board, GNDREF screw |

No solenoid on driver 3 (A10).

| Step | Action |
|---|---|
| 1 | New fuse in F1. Plug in USB-C, press RESET, upload the firmware |
| 2 | Inline switch ON, supply output on. D1 green LED lights |
| 3 | Send 10 pulses, 10 s apart: `coils` 2, `fire_step` 32, `read_ms` 130, command `read fire` |
| 4 | Pass: D1 stays lit after all 10, and both solenoids pull on each pulse |

## Test 2 — Single coil failure maximum (fuse opens)

The bench supply in constant current takes the place of the stuck coil.

**Setup:** supply 24.0 V, constant current 3.8 A, OCP off. Solenoid and USB disconnected. Phone video showing the fuse glass and the supply display. Eye protection.

![Setup for Test 2](test_coil_bank_fuse_setup.png)

| Step | Action |
|---|---|
| 1 | Supply leads off the rig and clipped together: set 3.8 A, output off |
| 2 | Supply + (through the inline switch) to "Pwr Supply +24V". Supply − to driver 1 **+24 V** screw (bottom) |
| 3 | The test 1 fuse, cooled 5 minutes, in F1. Inline switch ON. Start video. Supply output on |
| 4 | Output off when the fuse opens, or after 10 s. Read the time from the video |

## Test 3 — Stuck coil through the fuse

One coil on full 24 V, in series with a new fuse, until the fuse opens.

**Setup:** supply 24.0 V, current limit 10 A, OCP off. No Blue Pill, USB unplugged. Coil cold (not fired for 10 minutes), return spring and C-clip fitted, on a non-flammable surface. Phone video showing the Fluke display and the fuse. Eye protection.

```
Supply + — inline switch — "Pwr Supply +24V" — F1 — driver 1 +24 V screw — Fluke 177 (10 A) — coil — Supply −
```

| Step | Action |
|---|---|
| 1 | Inline switch OFF, supply output off. Wire as above. New T1.6AL250V fuse in F1. Fluke on DC amps |
| 2 | Start video. Supply output on, then inline switch ON |
| 3 | Inline switch OFF when the fuse opens, at 10 s, or at any smoke or smell, whichever is first |
| 4 | Check the coil by touch, with care. Check the fuse for open on the Fluke |

Pass: the fuse opens by itself within 10 s, with no smoke, smell or discoloration of the coil.

## Results

| Test | Requirement | Result | Pass / Fail |
|---|---|---|---|
| 1. 2 coils, 10 pulses of 130 ms | Fuse does not open | Fuse did not open; D1 lit and both solenoids pulled on all 10 | Pass |
| 2. Same fuse, time to open | 4 s or less, stays open, glass intact | About 5.4 s (from video); fuse verified open | Over the 4 s limit; accepted at this stage (Scott) |
| 3. Stuck coil, second coil (video) | 10 s or less; no smoke, smell or discoloration | Fuse opened at about 5.7 s; current 4.1 A at start, 3.53 A before opening; coil warm; no smell, smoke or discoloration | Pass |

Test 3, first coil (no video, qualitative): fuse opened, about 2 s later than on the second coil (tester's recollection); coil hot by touch; slight odor; no smoke or discoloration; coil works normally afterwards on a 12 V activation. The slight odor does not meet the "no smell" criterion.

Test 3 winding temperature, second coil: about 75 °C average, estimated from the current drop (assumes 25 °C start and a steady 24.0 V). The hottest spot is higher.

Test 2 time: from the supply output switching on (heard on the video) to the fuse glow starting to fade.

## Tester's assessment (Scott, 2026-12-27)

- No noticeable solenoid heat was detected by touch in the tests accomplished.
- The calculated estimates appear very conservative.
- T1.6A meets the first and mandatory requirement: no fire hazard.

Scope: this assessment was recorded before test 3. See the test 3 results for a solenoid stuck on until the fuse opens.

## Re-verification required

The fuse test must be re-verified once the machine prototype is operational, using the actual power supply and CobraPin boards, with the Littelfuse 218 T1.6A fuse (021801.6HXP). This includes normal play on each bank, in particular F1 with two flippers holding.

## If a discrepancy occurs

Stop and report. Additional tests are decided then.

| Discrepancy |
|---|
| Fuse opens in test 1, or a solenoid does not pull |
| Fuse takes longer than 4 s in test 2, or does not open within 10 s |
| Fuse does not stay open, glass cracks, or the arc continues |

## Limits of this test

| Item | Note |
|---|---|
| Fuse life | 10 pulses do not prove life. By Littelfuse 218 figures, scenario 1 at full power uses 40 % of the melting value: under 1,000 firings |
| Sample size | One fuse; fuse-to-fuse variation is not measured |
| Fuse brand | Results apply to BOJACK T1.6A only |
| 4 s limit | Estimated 5 s safe stuck-coil time, less a margin |
| Hard short | Not tested |
| Longer test 1 pulse | The fuse sheds slightly more heat in 130 ms than in 32 ms: a close estimate of 4 coils, not an exact match |
