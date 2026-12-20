# Pinball Session Notes

**Revision:** pinball_session_notes_20261220-01
**Date:** 2026-12-20
**Status:** Defined the connector-level AC power design from commercial practice and added it to the system electrical schematic. Settled how DP-27 Host computer is powered down and powered on. Updated DP-13 Master power switch, DP-27 Host computer, the Electrical Master and the BUY list.

## 1. Open Items

| ID | Deliverable | Owner | Status | Blocked by |
|---|---|---|---|---|
| OI-01 | Move DC-07 Drop target 4-blade (inline) Hall perf board fire LED downstream of D1 | Scott | Open | — |
| OI-15 | Remove DP-21 Exit button and DP-22 Volume control from the Device Registry graphic (`system/drawings/device_registry.svg`) at the next registry update | Scott | Open | — |
| OI-16 | Supply the remaining Hall perf board CAD files as `dc-06_drop_target_hall_perf_bd.<ext>` and `dc-07_...` (DC-05 supplied) | Scott | Open | — |

No items added or removed this session.

## 2. Scope

Take the power design to the connector level: for each device needing a power connection, define the physical connection type, how AC enters the cabinet, and how the OEM supplies connect. Research commercial pinball practice and propose a system-level solution rather than asking Scott to choose between options.

## 3. Decisions

| ID | Tag | Decision |
|---|---|---|
| D140 | DP-13 Master power switch | Scott: AC entry is one filtered C14 inlet module combining the EMI filter, the F_AC fuse drawer and the rocker switch, replacing three separate parts. Detachable cordset (C13 to NEMA 5-15P, 18 AWG) and a plug-in GFCI at the wall. Part not selected; ratings TBD |
| D141 | AC distribution | Scott: covered L / N / PE terminal blocks, 18 AWG minimum, feeding DP-29 24 V coil supply and DP-30 5 V supply direct to their L, N and FG screw terminals, plus two covered NEMA 5-15R duplex outlets inside the cabinet. No exposed mains terminal with the cabinet open |
| D142 | OEM bricks | Scott: DP-27 Host computer, DP-25 Display monitor, DP-26 Speakers and DP-42 USB hub keep their OEM bricks, plugged unmodified into the cabinet outlets. The DP-27 brick is a wall-wart with fixed AC blades and a barrel plug on the DC lead |
| D143 | Controller power connectors | Scott: CobraPin J9 (coil power) and J10 (NeoPixel 5 V) mate with JST VHR-4N housings and SVH-41T-P1.1 contacts, 16 AWG |
| D144 | Host shutdown | Scott: DP-27 Host computer is powered down from the on-screen menu only, which the DP-27 README already specified. The proposed HID System Power Down (0x81) long-press through DP-28A CobraPin controller board is withdrawn as redundant; no firmware work and no added hardware |
| D145 | Host power-on | Scott: base the power plan on the machine power cycle working — switching DP-13 Master power switch ON restores AC from a de-energized machine and DP-27 Host computer boots unaided via the BIOS `State After G3` = `S0 State` setting. A power-cycle test was added to the DP-27 burn-in |
| D146 | Diagram placement | Scott: add the AC connection detail to the existing `system/drawings/system_electrical_schematic.svg`; no new diagram, and no change to the block diagram or the grounding drawing |

## 4. Work this session

- Reviewed the current power design on `main`: Electrical Master, Machine Master, and the DP-13, DP-27, DP-29, DP-30, DP-28 and DP-42 READMEs.
- Researched commercial practice: Stern (IEC inlet, 8 A slow-blow US, under-cabinet switch, service outlet, 18 AWG 10 ft cord, 6 A IEC line filter), FAST (Mean Well SP-320-48 bundle), Multimorphic Power Entry (AC headers live across all positions once any is wired, so the AC distribution must be enclosed), and PC-based cabinets (power button or on-screen shutdown, master-slave strip).
- `system/drawings/system_electrical_schematic.svg`: collapsed the separate Mains AC, F_AC and DP-13 blocks into one C14 inlet module block; added cabinet outlets A and B with their loads, the brick and PE notes, L / N / FG designations on the DP-29 and DP-30 feeds, and the terminal-block description on the AC_SW bus. Added three net-table rows (AC_L, AC_N, PE) and seven parts-table rows. Canvas height 1900 to 1960; the DC side, grounding star and controller connectors were not touched.
- `devices/controllers_power/dp-13_master_power_switch/README.md` rev 20261220-01: requirements, mechanical, the inlet-module attribute table and acceptance criteria replace the TBD sections.
- `devices/display_audio_host/dp-27_host_computer/README.md` rev 20261220-01: Power row now names the OEM brick and cabinet outlet A; new Power-on and Service access rows; two new burn-in steps (BIOS `State After G3`, power cycle from S5).
- `system/electrical_master.md` rev 20261220-01: Mains tier row, Separately powered table (DP-42 USB hub added) and the switching note updated.
- `system/buy_list.xlsx` rev 20261220-01: SW-MAINS is now the C14 inlet module; FUSE-AC note points at the module fuse drawer; the stale PSU-5V10A row now carries the Mean Well LRS-50-5 approved on 2026-12-19.
- `dashboard/scan.py`: clean, 0 warnings, before and after the changes.

## 5. Next session

| Step | Action |
|---|---|
| 1 | BUY list batch for the new AC parts (cordset, C14 inlet module, 2 outlets, L / N / PE terminal blocks, GFCI, 2 JST mating sets), prompted per item |
| 2 | Select the C14 inlet module against its datasheet once the DP-29 24 V coil supply AC rating and measured inrush are known, then set F_AC |
| 3 | Draft the CobraPin F4 bench test card (new file; needs Scott's new-file approval) — carried from notes 20261219-02 |
| 4 | Set the F_5V_LED and F_5V_LOGIC fuse ratings and the LED brightness cap after the F4 test |

## 6. Limitations

- The C14 inlet module, cordset, outlets, terminal blocks and GFCI are part classes, not selected parts. No part number is recorded for any of them.
- `State After G3` = `S0 State` is documented for the Beelink Mini S12 Pro (N100), not for this N95 DDR4 build. Owners of other Beelink models report the setting reverting to `S5` after a Windows boot. The power plan assumes it works, per D145; the burn-in test is what confirms it.
- The DP-27 Host computer barrel size (5.5 × 2.5 mm) is from retail listings, not measured on the unit.
- JST VH current ratings are from the datasheet; none is bench verified.
- DP-25 Display monitor, DP-26 Speakers, DP-42 USB hub and the DP-29 24 V coil supply model are still unselected, so their AC connections are defined only as "OEM brick into a cabinet outlet".
- F_AC rating remains TBD; Stern's 8 A slow-blow is a starting point, not a selection.
- The ai_share folder was not connected this session; no files were saved to the Air.
