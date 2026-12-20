# DP-13 Master power switch

**Revision:** 20261220-01 · **Date:** 2026-12-20

## 1. Requirements

| Item | Requirement |
|---|---|
| Function | Single machine master: one mains-rated switch energizes the entire machine — DP-29 24 V coil supply, DP-30 5 V supply, DP-27 Host computer, DP-25 Display monitor, DP-26 Speakers and DP-42 USB hub. Accessible, visible shutoff |
| Mains input | Fused (F_AC). Rating TBD, pending the DP-29 24 V coil supply AC rating and measured inrush |
| Mains entry | Detachable cordset; no captive cord. Equipment side is the male inlet, cord end the female connector |
| Earth | Protective earth from the inlet to the chassis bond, then to the FG terminals of DP-29 24 V coil supply and DP-30 5 V supply and to the outlet ground pins. One bond only |
| Live parts | No exposed mains terminal inside the cabinet. All AC terminal blocks and outlets covered or enclosed |
| Power-off sequence | DP-27 Host computer is shut down on-screen ("safe to power off") before this switch is turned OFF, so host storage is not cut while running |
| Power-on | Switching ON restores AC from a fully de-energized machine; DP-27 Host computer boots unaided (DP-27 README, Power-on) |

## 2. Mechanical

Panel-mount inlet module in the cabinet, positioned for access with the machine assembled. Cutout and retention per the selected part. Final location by CAD.

## 3. Electrical

AC entry chain and distribution are drawn on the [system electrical schematic](../../../system/drawings/system_electrical_schematic.svg) (left column) and listed in its net and parts tables.

**Selected approach:** a single C14 inlet module combining the EMI filter, the F_AC fuse drawer and the rocker switch, replacing three separate parts.

| Attribute | Requirement | Status |
|---|---|---|
| Inlet type | C14 (equipment inlet, male blades) | Selected |
| Integrated functions | EMI filter, fuse drawer, DPST rocker | Selected |
| Current rating | ≥ machine total AC draw with margin | TBD |
| F_AC rating | Slow-blow; set after DP-29 24 V coil supply inrush is measured | TBD |
| Part | Not selected. Candidate class is a filtered C14 inlet module with fuse drawer and switch; the specific part needs a datasheet check against the ratings above | TBD |
| Cordset | C13 to NEMA 5-15P, 18 AWG | TBD part |
| GFCI | Plug-in GFCI at the wall outlet (portable use) | TBD part |

**Commercial basis:** production machines use a fused, switched IEC inlet with a line filter and an 18 AWG detachable cord, and provide switched outlets inside the cabinet for accessory supplies. Cabinet AC distribution is kept enclosed because an AC terminal set is live across all positions once any one is wired.

## 4. Software

N/A

## 5. Acceptance Criteria

| # | Criterion |
|---|---|
| 1 | Switch OFF removes AC from DP-29 24 V coil supply, DP-30 5 V supply and both cabinet outlets |
| 2 | No exposed mains terminal with the cabinet open |
| 3 | Chassis earth continuity from the inlet earth pin to the chassis bond and to both outlet ground pins |
| 4 | F_AC does not open on normal power-on inrush |
| 5 | Switch ON boots DP-27 Host computer with no button press (DP-27 README, burn-in) |
