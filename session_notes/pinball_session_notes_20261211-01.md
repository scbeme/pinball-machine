# Pinball Session Notes

**Revision:** pinball_session_notes_20261211-01
**Date:** 2026-12-11
**PR:** #76 (branch `dev/oring-buylist-traceability-20261211`) — open, not merged

## 1. Open Items

| ID | Deliverable | Owner | Status | Blocked by |
|---|---|---|---|---|
| OI-01 | Move DC-07 Drop target 4-blade (inline) Hall perf board fire LED downstream of D1 | Scott | Open | — |
| OI-02 | Verify all O-ring sizes against CAD circumferences (DC-02 1173N227 + others) | Claude | **Done (proposed — needs Scott OK)** | — |
| OI-03 | Verify CobraPin Satellite input count + NEO-wing outputs vs the Satellite design files; confirm SweetLED deletion and DP-28B pin numbers | Claude | Open | Satellite design files |
| OI-04 | DC-03 Outlane save: verify JF-1039B kickback force | Scott | Open | Bench |
| OI-05 | DP-03 Spinner: verify ITR9606-F slot vs flag thickness | Claude | Open | CAD |
| OI-06 | DP-09 Flipper buttons: choose switch element (leaf vs microswitch). Candidate found: PBL Data East/Sega gold-contact 5 V leaf switch | Scott | Open | — |
| OI-07 | Leaf switches: cable tie is 0.4 mm vs the 0.46 mm assumed (~0.66× stiffness); confirm leaf geometry/force | Scott | Open | Bench/CAD |
| OI-08 | Confirm best-match placeholders: DP-12/20/21 buttons, DP-22 volume, DP-23 joystick, DC-01 pop-bumper ring size, DC-04 flipper bearing/hex-shaft sizes | Scott | Open | CAD/selection |
| OI-09 | DB-02 Ball lock: decide inclusion (0–1 desired) | Scott | Open | — |
| OI-10 | MD-01 o-ring bounce test (marginal rings) before ordering any replacement size. Method: 45° ramp (same fixture as test_1173n223_resilience), same ball, release distance fixed; record bounce = rebound/release vs stretch, build curve, compare to commercial reference rings. Points: 1173N223 3-post at +17% (40.5 mm spacing, MD-01N case); 1173N213 2-post at +24% (31.2 mm, MD-01L case); optional 1173N202 1-post at +53%. Run per post-count. Pass criteria: **blank — Scott to set** (needs a measured commercial reference to anchor). If a size is inadequate, re-select (reference only: next smaller dash toward +35% is 209/212/217/221) | Scott | Open | Bench; reference rings/ball ordered |

**Proposed OI diff this session (needs Scott's approval before publish):**
- OI-02 → **Done**: all 17 MD-01 o-ring assemblies' CAD installed circumferences logged, McMaster free IDs verified, every selection inside its stretch target; traceability recorded in `buy_list.xlsx` (O-Ring Traceability tab) and MD-01 README §2.2.
- OI-10 added (bounce test) — approved by Scott this session.

## 2. Session scope

MD-01 o-ring verification and documentation: logged CAD installed circumferences for all 17 o-ring assemblies (MD-01A–MD-01Q), verified McMaster free IDs, recorded on-hand inventory, corrected the Device Register, restated the stretch criteria from bench data, and added the commercial-reference bench-test parts to the BUY list.

## 3. Decisions

| ID | Tag | Decision |
|---|---|---|
| D76 | O-ring inventory | On hand per McMaster PO 1015HCARSON (del. Oct 17), 1 pack each: 1173N202 (25), N21/210 (10), N213 (10), N218 (10), N223 (5), N23/230 (5). Only **1173N227 ×2** to order (slingshots). N23/dash-230 on hand but **unused** (slingshot needs +35%, N23 gives ~+15%). |
| D77 | Slingshot ring IDs | Slingshot rings **kept as MD-01P / MD-01Q** (consistent with the MD-01 post-loop ID scheme). DC-02 card cross-references MD-01 §2.2 for ring/post IDs. |
| D78 | MD-01 Register populated | MD-01 = **17 assemblies (A–Q), 17 o-rings, 31 posts** (7 single-post, 6 two-post, 4 three-post incl. P & Q). ID scheme: assembly = `MD-01`+letter; o-ring = assembly+`-R`; post = assembly+`-`+number. Register row changed from "per CAD, not tracked" to 17 + instance rows. |
| D79 | Stretch criteria from bench data | Criteria restated from the two bench cards: bounce validated **+35% only** (1173N223), modulus characterized +17–96% (1173N21, toe <~30%). Earlier post-count bands (1-post 45–55 / 2-post 20–40 / 3-post 10–30) and the Mr Pinball chart demoted to **context only**. Five rings flagged **marginal** (<~30%, no bounce test): MD-01I, L, H, O, N. No invented upper limit; OI-10 pass criteria left blank. |
| D80 | Free IDs verified | 1173N202/21/213/223/227 free IDs confirmed on McMaster-Carr; 1173N218 (1.234") and N23/230 (2.484") per Scott. 1173N227 = pack of 5, $6.58 (1–9). |
| D81 | OI-10 test method | Simple 45° ramp drop (reuse resilience fixture), same ball, bounce-vs-stretch curve vs commercial reference rings; compare our 1/8" silicone to commercial reference at matched free ID. Note: commercial-full-size kit vs our scaled substitute — physics favors the scaled substitute (fit + scaled-force); estimated ~10–20% chance the full-size kit is closer; bench test resolves it. |
| D82 | BUY-list adds | OI-10 reference parts: PBL white Champion rings **1" (PBL-700-0051), 1-1/4" (PBL-700-0052), 2" (PBL-700-0055)** + **1-1/16" OEM ball (20-6500, $1.50)**. DP-09: PBL flipper button **PBL-100-0081-00-XX** ($1.75) + **nylon PAL nut 02-3000_n** (price to verify), 2 req + 1 spare = 3 each. |

## 4. Reference screen captures (provided by Scott this session)

Not committed to the repo — the repo is public and these contain PII / third-party copyright. Retained in the session for reuse; re-provide if needed next session.

| File (session upload) | Shows | Why not in repo |
|---|---|---|
| MM_order_1015HCARSON.png | McMaster order history (o-ring dashes, packs, prices) | PII — Scott's name, address, email, partial card no. |
| mr_pinball_oring_chart.png | Mr Pinball rubber-ring sizing chart (©1996) | Third-party copyright |
| ebd_playfield_posts_orings.png | EBD playfield posts + orange o-rings | Bally/third-party copyright |

Durable option if wanted: save to the Air project folder (non-public) — pending a device write path.

## 5. Next session — quick start

**First tasks, in order:**
1. **Verify the CobraPin controller board + expansion board combined pins meet requirements.** Confirm total switch inputs, coil drivers, and NeoPixel outputs across the CobraPin main board + Satellite expansion cover every device in the Register (map DP-28A/DP-28B). Confirm the SweetLED deletion and finalize DP-28B pin numbers (this closes OI-03).
2. **Resume the device batches from 20261210-01 to finish the BUY list:** Batch 4 (Lights DP-31–41) and Batch 5 (System DP-25–30).

**Then:** remaining Open Items (OI-01, 04–09); place the o-ring order (1173N227 ×2) and the OI-10 reference parts; run the OI-10 bounce tests once parts arrive (set the pass criteria from a measured commercial reference first).

**Session-start reminders:** verify Air ↔ ai_share; request control approvals; confirm GitHub sign-in; read the latest session notes + github_workflow.md; run dashboard/scan.py (report discrepancies only).
