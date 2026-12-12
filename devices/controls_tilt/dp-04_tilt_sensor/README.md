# DP-04 Tilt sensor

**Revision:** 20261212-01 · **CAD base name:** controls-tilt · Approach: compact tapered-bob pendulum (2026-12-12)

## 1. Requirements

| Tier | Qty | Requirements |
|---|---|---|
| Primitive | 1 | **Function:** Detect excessive cabinet movement (tilt) during play |

## 2. Mechanical

Plumb-bob pendulum: a tapered conductive metal bob hangs from a metal rod through a conductive ring. Cabinet movement swings the bob so its tapered surface touches the ring, closing the switch. Raising or lowering the bob on the rod changes which diameter of the taper sits in the ring plane, which sets the gap and the sensitivity. 3D-printed mount per CAD.

Length and bob weight are sized to the cabinet; the COTS 7 in assembly is oversized for this build.

### Pendulum length (sets the swing period / feel)

| Length | Period | Verdict |
|---|---|---|
| COTS pinball bob wire 90–127 mm (3.5–5 in) | 0.60–0.72 s | Commercial reference |
| 127 mm (5 in) | 0.72 s | Normal (long end) |
| 90 mm (3.5 in) | 0.60 s | Normal (short end) |
| 75 mm (3 in) | 0.55 s | Close to normal |
| 65 mm (2.5 in) | 0.51 s | Borderline |
| <60 mm | — | Twitchy; departs from normal |

Target: the longest the cabinet interior allows, about 90 mm (3.5 in); 65 mm floor. Available vertical drop set by CAD.

### Bob weight (sets contact authority and vibration immunity, not sensitivity)

| Bob mass | Effect | Verdict |
|---|---|---|
| ~60 g+ (2.1 oz+) | Very firm contact, robust; unnecessary for a light tabletop, more rod/pivot stress | Heavy (works, not needed) |
| ~40–45 g (1.4–1.6 oz) | COTS proven; clean contact | Normal (commercial reference) |
| ~25–35 g (0.9–1.2 oz) | Enough contact authority, suits the lighter cabinet | Recommended for scaled |
| ~15–20 g (0.5–0.7 oz) | Marginal; contact chatter / vibration false-trigger risk | Borderline |
| <~10 g (<0.35 oz) | Flaky contact, buzz chatter | Too light |

Target: ~25–35 g (0.9–1.2 oz). Sensitivity is set by the gap and length, not the weight.

## 3. Electrical

| Item | Design solution |
|---|---|
| Sensor | Tapered conductive metal bob and ring; dry contact, digital closure to ground |
| Contact path | Metal rod carries the signal; the bob taper contacts the metal ring (ground). Brass or nickel-plated contact surfaces (avoid aluminium oxide and bare-steel rust) |
| Interface | CobraPin digital input (DP-28B SweetLED expansion or a board spare), internal pull-up |
| Accelerometer | Not used. MPF accelerometer tilt is supported only on P3-ROC and the MMA8451 platform, not the CobraPin / OPP path; it would require an added MCU |
| Pin assignments | [Electrical Master I/O map](../../../system/electrical_master.md#io-map) (pin TBD) |

## 4. Software

Bob-to-ring closure = tilt event; MPF applies the GP-07 tilt-warning count and penalty, and the warnings / settle behaviour.

## 5. Acceptance Criteria

| Item | Requirement |
|---|---|
| Sensitivity | Adjustable by raising / lowering the tapered bob (gap), toward the GP-08 tilt-sensitivity tiers |

## Parts

| Part | Number | Supplier |
|---|---|---|
| Tilt switch assembly: tapered bob + thumb screw, hanger bracket, contact ring, wire with hook | Pinball Life 500-5023-00 (~$14.95) | Pinball Life |
| Adaptation: shorten the wire toward ~90 mm, lighten the bob toward ~30 g, 3D-printed cabinet mount | DIY | DIY |

Consolidated quantities and sourcing: `system/buy_list.xlsx`.
