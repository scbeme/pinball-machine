# Pinball Session Notes

**Revision:** pinball_session_notes_20261211-02
**Date:** 2026-12-11
**Status:** Open Items table approved by Scott 2026-12-11 (OI-11, OI-12, OI-14 deleted per Scott).

## 1. Open Items

Approved table (changes from 20261211-01 are listed under the table):

| ID | Deliverable | Owner | Status | Blocked by |
|---|---|---|---|---|
| OI-01 | Move DC-07 Drop target 4-blade (inline) Hall perf board fire LED downstream of D1 | Scott | Open | — |
| OI-03 | Record DP-28B CobraPin SweetLED pin numbers; confirm whether a processor board ships with it and a third host USB port. Open until 100% resolved | Claude | Open | Cobra Amusements pinout (requested by Scott) |
| OI-13 | BUY list Batch 5 System (DP-25 to DP-30): log rows | Claude | Open | — |

**OI changes this session (approved by Scott 2026-12-11):**
- OI-03 reworded: Satellite verification and SweetLED deletion removed (SweetLED restored, D83); now tracks SweetLED pin numbers. Stays open until fully resolved (Scott).
- OI-13 added (BUY list Batch 5).
- OI-11, OI-12 and OI-14 were proposed and deleted per Scott (light mounting design, LED group 3 data output design and TBD BUY prices are no longer tracked as Open Items; D85 and the BUY list rows still show them as TBD).

## 2. Session scope

Verified the CobraPin main board and SweetLED expansion meet the pin requirements; resolved the SweetLED vs Satellite question; revised the light connection to two 2-position terminals; sourced terminals; logged BUY list Batch 4 (Lights).

## 3. Decisions

| ID | Tag | Decision |
|---|---|---|
| D83 | DP-28B board | **CobraPin SweetLED restored as DP-28B; the Satellite is the backup.** Supersedes D75, which deleted SweetLED on the premise that it was an RGB driver only. Basis: Cobra Amusements reply (same processor and firmware, OPP 252, 60 V blocking diode per input, J7 data and ground only) and the Cobra shop listing (30 direct inputs). SweetLED pin numbers pending (OI-03). |
| D84 | Light connection | Each light uses **two 2-position 0.1 in (2.54 mm) screw terminal blocks**: power (5V, GND) and data (DIN, DOUT), with **22 AWG stranded** for 5V and GND (largest that fits two per opening; fit unverified until a test fit). No header connector (a header can work loose). CAD change deferred. |
| D85 | Terminal sourcing | BUY list primary: LCSC Cixi Kefa KF128-2.54-2P (C474920), from $0.115 each, 206 + 14 spares. Alternate (qty 0): Amazon VKLSVAN KF301-2P, 5.08 mm, $7.98 per 60. Choice open until the mounting design is final (mounting design). |
| D86 | BUY list Batch 4 | Logged: WS2812B disk (order 1 pack of 100), 100 nF cap (more than 120 on hand, entered as 120), #2 x 5/8 in screw McMaster 92470A101, printed bracket (103) and post stem/dome (32) as DIY print, wire and recessed cover/insert as TBD. |

## 4. Pin quantity assessment

| Resource | Required | DP-28A (main) | DP-28B (SweetLED) | Total available | Spare |
|---|---|---|---|---|---|
| Direct switch inputs | 48 | 36 | 30 | 66 | 18 |
| Coil outputs | 18 | 22 | 0 | 22 | 4 |
| NeoPixel pixels | 103 | 2 chains | 1 chain (256 RGB) | well above 103 | — |

Detail and open points: Electrical Master, Pin quantity assessment.

## 5. Document revisions

| Document | Revision |
|---|---|
| `system/electrical_master.md` | 20261211-01 |
| `devices/controllers_power/dp-28_controller_board/README.md` | 20261211-01 |
| `devices/lights/common_components/README.md` | 20261211-01 |
| `system/buy_list.xlsx` | 20261211-02 |

## 6. Next session

1. BUY list Batch 5 System (DP-25 to DP-30), including DP-28 boards and the DP-30 5 V supply.
2. Record the SweetLED pinout when Cobra replies (OI-03).
3. Finalize the light mounting design (mounting design).
