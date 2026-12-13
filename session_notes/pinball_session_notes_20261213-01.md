# Pinball Session Notes

**Revision:** pinball_session_notes_20261213-01
**Date:** 2026-12-13
**Status:** Session-close publish: system color palette (palette J, cream and navy) and an illustrative example playfield. Open Items table carries OI-01 and OI-03; OI-14 added (pre-approved 2026-12-12). Button colors and the controls/menu interaction model deferred to the next (UI design) session.

## 1. Open Items

| ID | Deliverable | Owner | Status | Blocked by |
|---|---|---|---|---|
| OI-01 | Move DC-07 Drop target 4-blade (inline) Hall perf board fire LED downstream of D1 | Scott | Open | — |
| OI-03 | Record DP-28B CobraPin SweetLED pin numbers; confirm whether a processor board ships with it and a third host USB port. Open until 100% resolved | Claude | Open | Cobra Amusements pinout |
| OI-14 | Define optimum shooter plunger (ML-01) inside spring for the 22 mm ball (lighter inner spring) | Claude | Open | — |

**OI changes this session:**
- OI-14 added (approved by Scott 2026-12-12 to add this session).

## 2. Session scope
Defined and captured the system-level color palette (10 colors, cream-and-navy scheme) with rubber-color references and color rules, and produced an illustrative example playfield applying the palette and example ball-path coloring. Button colors and the start/exit/menu interaction model were left open for the UI design session.

## 3. Decisions

| ID | Tag | Decision |
|---|---|---|
| D91 | Color palette | Adopted the 10-color cream-and-navy palette: Cream #F7EBC9 (field); Light cream #FFF8E6 (inserts/light detail); Space navy #1D3264 (secondary art, cabinet); Outline black #101014 (linework); Art orange #E17A40 (art, trim); Electric teal #00A3AE (lanes, arrows); Jackpot yellow #FFC72C (scores, inserts); Arcade magenta #D6247A (special, multiball); Flipper red #E63B2E (flipper targets/buttons); Extra ball green #4FA836 (start, extra ball). Rubber references (eye-matched): O-ring #612700, Flipper rubber #4F1B00. Captured in `system/color_palette.md`. |
| D92 | Color rules | (1) Physical part colors the same in all themes; (2) color never the only cue; (3) low-contrast pairs get a cream or black outline; (4) no magenta or red text on navy. |
| D93 | Example playfield | Illustrative example playfield captured (`system/color_palette_example_playfield.png`); not design data — the CAD controls the playfield. |

## 4. Document revisions

| Document | Revision |
|---|---|
| `system/color_palette.md` | 20261213-01 (new) |
| `system/color_palette_example_playfield.png` | new (illustrative) |

## 5. Next session — unresolved UI issues (quick start)
1. Button colors — TBD; set during UI design (flipper, start, programmable, volume, joystick; master power switch as supplied).
2. Start / exit / setup / menu interaction model — which control navigates and confirms game setup (GP-01 to GP-10), what menu DP-21 Exit button returns to, and DP-23 Monitor menu joystick target (monitor hardware OSD vs MPF/GMC setup UI).
3. DP-23 Monitor menu joystick and DP-22 Volume control host interface (OI-08).
4. Theme accent pairs — not set.
5. Playfield lower-field background / ball contrast — not set (navy vs lighter field; either acceptable so far).
