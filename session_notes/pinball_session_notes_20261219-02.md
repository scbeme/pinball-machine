# Pinball Session Notes

**Revision:** pinball_session_notes_20261219-02
**Date:** 2026-12-19
**Status:** Selected the DP-30 5 V supply (Mean Well LRS-50-5) from the current GitHub design documents and the manufacturer datasheet, and recorded it in the DP-30 README. Added `CLAUDE.md` to the repository root. Corrected the CobraPin F4 fuse description in the DP-28 README.

## 1. Open Items

| ID | Deliverable | Owner | Status | Blocked by |
|---|---|---|---|---|
| OI-01 | Move DC-07 Drop target 4-blade (inline) Hall perf board fire LED downstream of D1 | Scott | Open | — |
| OI-15 | Remove DP-21 Exit button and DP-22 Volume control from the Device Registry graphic (`system/drawings/device_registry.svg`) at the next registry update | Scott | Open | — |
| OI-16 | Supply the remaining Hall perf board CAD files as `dc-06_drop_target_hall_perf_bd.<ext>` and `dc-07_...` (DC-05 supplied) | Scott | Open | — |

Scott deleted the items proposed this session and in notes 20261219-01 (OI-19 to OI-24). The OI-19 listed as proposed in `pinball_session_notes_20261219-01.md` is deleted; the number is not reused.

## 2. Scope

Select a 5 V supply for DP-30 5 V supply from the design documents on `main`, evaluate the proposed Mean Well LRS-50-5 against its datasheet, and fix the instructions that let the review start from frozen Project documents.

## 3. Decisions

| ID | Tag | Decision |
|---|---|---|
| D136 | DP-30 5 V supply | Scott: adopt the Mean Well LRS-50-5 (5 V, 10 A, 50 W), trimmed to 5.0 V, as the DP-30 5 V supply. One supply feeds both fused rails (F_5V_LED and F_5V_LOGIC). Load is 6.43 A, 64% of 10 A (Electrical Master). Overvoltage margin and LED fusing stay open in the DP-30 README. |
| D137 | CobraPin F4 fuse | Scott: bench test the CobraPin F4 fuse on a shorted 22 AWG LED run before adding per-feed-point fuses. No Open Item; the test card is not yet drafted. |
| D138 | Open Items | Scott: no new Open Items from the 5 V supply review. Fuse ratings, the LED brightness cap and light-load ripple stay as TBD or open text in the DP-30 README. |
| D139 | CobraPin F4 naming | Scott: the F4 naming conflict is administrative. Claude corrected the DP-28 README (F4 is the CobraPin NeoPixel 5 V fuse, per the MPF CobraPin documentation and the Pinball Makers wiki; F_SENS is a separate fuse). |

## 4. Work this session

- First 5 V answer was built on frozen Project documents (Topedal era); Scott objected. Re-read the current design documents on `main` (Electrical Master, DP-30, DP-28, DP-29, lights common components, DB-03) and redid the review.
- Datasheet review of the LRS-50 series (file LRS-50-SPEC, 2026-12-15), read from the PDF in the built-in browser: derating curve, setup, rise and hold-up times, ripple note (burst operation below 50% load), overload and overvoltage, terminals and mechanical drawing.
- Worldsemi WS2812B datasheets list 5.3 V as the absolute maximum VDD; the LRS-50-5 overvoltage trip is 5.9 to 7.3 V.
- Instruction fixes: GitHub-first rule added to the Project memory (session-start, preferences, overview) and Project Instructions item 0 (pasted by Scott).
- `CLAUDE.md` added at the repository root (PR #112, Release v2026.12.19.2, main 5c01328) with a `scan.py` exemption for its capitals; Scott approved both.
- DP-28 README rev 20261219-01 (F4 correction) and DP-30 README rev 20261219-01 (supply recorded) published in this session close.

## 5. Next session

| Step | Action |
|---|---|
| 1 | Draft the CobraPin F4 bench test card (new file; needs Scott's new-file approval) |
| 2 | Set the F_5V_LED and F_5V_LOGIC fuse ratings and the LED brightness cap after the F4 test |
| 3 | Continue the coil test rig steps in notes 20261219-01 |

## 6. Limitations

- Datasheet graph and drawing values (derating, mounting hole spacing) were read by eye from the PDF; none is bench verified.
- The 60 mA per LED figure and the BTF-LIGHTING disk chip are unverified.
- The ai_share folder was not connected this session; no files were saved to the Air.
