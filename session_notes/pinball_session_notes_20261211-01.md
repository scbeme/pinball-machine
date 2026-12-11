# Pinball Session Notes

**Revision:** pinball_session_notes_20261211-01
**Date:** 2026-12-11

## 1. Open Items

| ID | Deliverable | Owner | Status | Blocked by |
|---|---|---|---|---|
| OI-01 | Move DC-07 Drop target 4-blade (inline) Hall perf board fire LED downstream of D1 | Scott | Open | — |
| OI-02 | Verify all O-ring sizes against CAD circumferences (DC-02 Slingshots 1173N227 + any others) | Claude | Open | Scott's CAD circumferences |
| OI-03 | Verify CobraPin Satellite input count + NEO-wing outputs vs the Satellite design files; confirm SweetLED deletion and DP-28B pin numbers | Claude | Open | Satellite design files |
| OI-04 | DC-03 Outlane save: verify JF-1039B kickback force | Scott | Open | Bench |
| OI-05 | DP-03 Spinner: verify ITR9606-F slot vs flag thickness | Claude | Open | CAD |
| OI-06 | DP-09 Flipper buttons: choose switch element (leaf vs microswitch) | Scott | Open | — |
| OI-07 | Leaf switches: cable tie is 0.4 mm vs the 0.46 mm assumed (~0.66× stiffness); confirm leaf geometry/force | Scott | Open | Bench/CAD |
| OI-08 | Confirm best-match placeholders: DP-12/20/21 buttons, DP-22 volume, DP-23 joystick, DC-01 pop-bumper ring size, DC-04 flipper bearing/hex-shaft sizes | Scott | Open | CAD/selection |
| OI-09 | DB-02 Ball lock: decide inclusion (0–1 desired) | Scott | Open | — |
| OI-10 | MD-01 o-ring bounce tests before ordering any missing o-ring size (proposed, Scott to approve criteria): Test A: 1173N223 on the 3-post fixture at +17% (spacing 40.5 mm, MD-01N). Test B: 1173N213 on a 2-post fixture at +24% (spacing 31.2 mm, MD-01L). Same ball, slope and 200 mm release as test_1173n223_resilience; 10+ trials; compare rebound with the +35% result (about 100 mm). Proposed pass: rebound within 10% of 100 mm. If a test fails, change the marginal rings (MD-01I, L, H, O, N) to the next smaller dash (209, 212, 217, 221) and order those sizes. Optional Test C: 1173N202 on a single post at +53% | Scott | Open | Bench |

OI-10 added this session with Scott's approval. OI-02 closure (all MD-01 o-ring sizes verified against CAD circumferences, PR #76) is proposed and not yet applied.

## 2. Session scope

MD-01 o-ring verification: CAD installed circumferences logged for 17 o-ring assemblies (MD-01A to MD-01Q), McMaster free IDs verified, buy list updated, Device Register corrected, stretch criteria restated from bench data.
