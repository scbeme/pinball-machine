# Pinball Session Notes

**Revision:** pinball_session_notes_20261130-01
**Date:** 2026-11-30

## 1. Open Items

| ID | Deliverable | Owner | Status | Blocked by |
|---|---|---|---|---|
| OI-01 | Move DC-07 Drop target 4-blade (inline) Hall perf board fire LED downstream of D1 | Scott | Open | — |
| OI-03 | Submit the SweetLED expansion board documentation request on the Pinside forum, 2026-12-02 | Scott | Open | — |
| OI-08 | Update the solenoid heating test rig and test card for CobraPin | Claude | Closed | — |
| OI-10 | DP-27 Host computer burn-in test on receipt (per device README section 5), within 14-day eBay return window | Scott | Open | DP-27 unit arrival |
| OI-11 | DP-27 Host computer OS selection: Windows 11 Home (as installed), Ubuntu lightweight variant, or Linux Mint. Deferred to installation phase; decision after MPF + GMC integration testing | Scott | Open | OI-10 |

## 2. Session scope

System-level design: solenoid heating test card for CobraPin, coil stuck-on protection, drive pulse power, and the DC-05 Drop target bank (side-by-side) lift and current test.

## 3. Decisions (salient design changes)

| ID | Tag | Decision |
|---|---|---|
| D42 | Test rig | Solenoid heating test: breadboard copy of one CobraPin channel, custom test firmware, Fluke 177 only, IRLZ44NPbF. Rig schematic and card updated (OI-08). |
| D43 | Flippers | Hold PWM wording: 16 ms pattern of 32 × 0.5 ms spread on-off slots, duty = step/16, fixed by OPP. Supersedes the 62.5 Hz period wording in D39. |
| D44 | Safety, fusing | Amends D38: K1 coil-rail cutoff and 24 V rail-current stuck-on detect removed. A stuck-on coil is cleared by the CobraPin bank fuse (rating TBD, not verified). Rail-current detection is added only if no bank fuse rating both opens on one stuck-on coil and passes normal fire pulses. J15 not used; JP10 and JP11 open; coil output 1-0-1 spare. |
| D45 | Controller board | Processor board serial numbers are verified with J9 unplugged and the capacitors discharged, at setup and after any processor board is replaced, reflashed or removed from its socket. |
| D46 | Drive | No PWM design change; bench testing sets the pulse and hold power values. The drop target "full-power fire" wording stays until the DC-05 results set the pulse power. |
| D47 | Test rig | DC-05 lift and current test: three MOSFET channels on perf board, Blue Pill test firmware, 24 V 15 A supply; lowest pulse power replaces lowest supply voltage (Scott's bench supply is limited to 5 A). Requirements: 7 blades raise in 20 of 20 tries; total coil current 10 A or less. |
| D48 | Host computer | DP-27 Host computer: Beelink Mini S12 N95, 8 GB DDR4, 480 GB SATA3 M.2 SSD, 4× USB 3.2 Gen2, dual HDMI, GbE + Wi-Fi 6. Selected on basis of ~2-year proven Scott-owned identical-model PVR duty. GMKtec G3S N95 declined despite stronger iGPU (24 EU vs 16 EU), NVMe SSD, and lower price — paper advantages not performance-defining for the role; vendor reliability track record decisive. Purchased from eBay, $220 delivered. OS TBD (OI-11). |

## 4. Work done

| Item | PR / Release |
|---|---|
| Electrical Master, 3 system drawings, DP-28 controller board, DP-29 24 V coil supply, control logic for DC-02, DC-03 and DC-04, and workflow descriptions: K1 removed, bank fuse protection applied | PR #66 · v2026.11.30.1 |
| Solenoid heating test card and rig drawing revised for CobraPin; DC-04 hold pattern wording | PR #66 · v2026.11.30.1 |
| DC-05 test card and circuit drawing added | PR #67 · v2026.11.30.2 |
| DP-27 Host computer: requirements, part selection (Beelink Mini S12 N95), procurement, burn-in plan, OS deferral — `devices/controllers_power/dp-27_host_computer/README.md` added; `system/machine_master.md` linked (rev 20261130-01) | PR TBD |
| Open Items: OI-04, OI-05, OI-06, OI-07 and OI-09 deleted; OI-08 closed; OI-10 and OI-11 added | — |

## 5. Limits and deferred items

| Item | Detail |
|---|---|
| Hardware | CobraPin board and wiring are not bench tested |
| Bank fuse | Datasheet analysis only (Littelfuse 218; 50 ms pulse assumed): a 1.6 A fuse would meet both conditions only with DC-05 at reduced pulse power and DC-05 and DC-07 resets not overlapping; a hot stuck coil (about 3.3 A) falls just below its 210 % opening point; the datasheet lists no DC rating. No rating is selected |
| Coil left on | No verified protection at hold level; coil output state on firmware hang or host loss not verified; no OPP maximum on-time found in the source |
| PWM in MPF and OPP | Pulse and hold power support read in source only. MPF has no OPP timed hold (`timed_enable` not implemented), affecting the DC-05, DC-06 and DC-07 fire, hold, release cycle; the method is chosen after bench test |
| DC-05 current (calculated, 5.2–5.4 Ω) | Three coils steady DC: about 6.7–6.9 A at 12 V, 10 A at about 17.3 V, 13.3–13.8 A at 24 V. Staying under 10 A at 24 V needs pulse power of about 72 % or less. J8 pin 4 rating against this current not verified |
| DC-05 test | Rig not built; firmware not written. Rig parts and values on the card beyond D47 (start pulse 50 ms, read time limit, 2 s minimum between commands, 10 A fuse, channel parts) were set by Claude |
| Coil heating at 24 V | Pulse temperature rise is an estimate (coil mass assumed); JF-1039B has no manufacturer datasheet |
| MacBook Air repository clone | Behind `main`; `git pull` from the Air shell returned HTTP 403 |

## 6. Next session

Open items in section 1. OI-03 is dated 2026-12-02.
