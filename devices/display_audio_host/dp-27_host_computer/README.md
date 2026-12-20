# DP-27 Host computer

**Revision:** 20261220-01 · **Date:** 2026-12-20

## Role

Runs MPF (Mission Pinball Framework) and Godot Media Controller (GMC). Drives [DP-25 Display monitor](../../../system/machine_master.md) and [DP-26 Speakers](../../../system/machine_master.md). Communicates with [DP-28 Controller board](../../controllers_power/dp-28_controller_board/README.md) over USB (one link per processor board).

## 1. Requirements

| Item | Requirement |
|---|---|
| USB-A ports | 4, all used. Direct ports: DP-28A processor board 0, DP-28A processor board 1, DP-28B SweetLED (OPP serial, one each). The 4th port feeds a permanent self-powered USB hub carrying the EG STARTS encoder plus a free maintenance port, so a keyboard, mouse or flash drive can be connected for setup and service without unplugging a proven link |
| Display output | Dual HDMI, 4K@60 Hz capable (DP-25 monitor + development display) |
| CPU | Intel N95 class or better (4C/4T, ≥ 3.0 GHz turbo) |
| RAM | ≥ 8 GB (16 GB recommended for MPF + GMC headroom) |
| Storage | ≥ 256 GB SSD |
| Ethernet | ≥ 1 GbE |
| Form factor | Mini PC; VESA mount preferred (cabinet-mounted) |
| OS | TBD — Windows 11 Home (as installed) or Linux (Ubuntu lightweight variant, or Linux Mint). Final selection pending installation and MPF+GMC integration testing |
| Audio | 3.5 mm jack to DP-26 Speakers chain |
| Power | OEM 12 V / 3 A wall-wart (fixed AC blades, barrel plug on the DC lead) into cabinet outlet A, a covered NEMA 5-15R duplex fed from the switched AC bus. AC mains switched by DP-13 Master power switch (whole-machine master). Barrel size 5.5 × 2.5 mm per retail listings, not yet verified on the unit |
| Shutdown | Provides an on-screen "Shut down" command (MPF/GMC) that halts the OS and shows "safe to power off"; DP-13 Master power switch is switched OFF only after the host is fully down. Selected from the cabinet with DP-23 Monitor menu joystick. No separate shutdown signal from DP-28A CobraPin controller board |
| Power-on | Boots unaided when DP-13 Master power switch restores AC from a fully de-energized machine. BIOS setting `State After G3` = `S0 State` (AMI Aptio, Chipset > PCH-IO Configuration). Not verified on this unit; see burn-in test below |
| Service access | The host power button stays reachable with the machine assembled. The on-screen command is unavailable if MPF/GMC hangs or the OS fails to boot, and a host left in S5 with AC still applied starts only from its own button |
| UI input | Receives the cabinet UI controls — DP-23 Monitor menu joystick and DP-12 / DP-20 buttons — as one USB gamepad through the EG STARTS kit encoder, connected via the maintenance hub (USB-A ports row) |

## 2. Selected part

| Attribute | Value |
|---|---|
| Model | Beelink Mini S12 N95 |
| CPU | Intel 12th Gen Alder Lake N95 (4C/4T, up to 3.4 GHz, 6 MB cache) |
| iGPU | Intel UHD Graphics (16 EU) |
| RAM | 8 GB DDR4-3200 SO-DIMM (1 slot, max 16 GB) |
| Storage | 480 GB M.2 2280 SATA3 SSD (expandable, 2.5" SATA bay) |
| USB-A | 4× USB 3.2 Gen2 (10 Gbps) — 2 front + 2 rear |
| Display | 2× HDMI 2.0 (4K@60 Hz) |
| Network | Gigabit Ethernet (1000M RJ45); Wi-Fi 5 (802.11ac); Bluetooth 4.2 |
| Audio | 3.5 mm combo jack |
| Size / weight | 115 × 102 × 39 mm / 280 g |
| Power | 12 V / 3 A external brick |
| Mount | VESA bracket (included) |
| Pre-installed OS | Windows 11 Home |
| Warranty | 1 year (channel-dependent; Beelink direct lists 3-year on product pages) |

**Vendor history reference:** identical Beelink Mini S12 N95 model has been in service by Scott as a PVR media server for ~2 years without issue — basis for selection over GMKtec G3S N95 despite the G3S's stronger iGPU (24 EU), NVMe SSD, Windows 11 Pro, and $20 lower price. Known-good reliability on 24/7 appliance duty outweighed GMKtec's paper advantages, which are not performance-defining for the pinball role.

## 3. Procurement

| Field | Value |
|---|---|
| Vendor | eBay |
| Price | $220 delivered |
| Condition | Brand New, sealed |
| Includes | Mini PC, OEM power cable, VESA mount, HDMI cable, original retail box |
| Order date | 2026-11-30 |
| Warranty start | Date of receipt |

**Networking (corrected 2026-12-11 from Beelink and retail specs):** the N95 DDR4 Mini S12 is Wi-Fi 5 (802.11ac) and Bluetooth 4.2 (the N100 Mini S12 Pro variant is the one with Wi-Fi 6 / BT 5.2). LAN is Gigabit (1000M) on the DDR4 builds per the manufacturer; the "2.5 GbE" seen on some retail listings belongs to the 12 GB LPDDR5 build, not this one. Worth a quick check at the RJ45 port on receipt, but Gigabit / Wi-Fi 5 / BT 4.2 is the correct N95 DDR4 spec.

## 4. Operating system

**Status:** TBD, deferred to installation phase.

**Candidates** (in evaluation order, pending integration testing):

1. **Ubuntu lightweight variant** (e.g., Xubuntu or Lubuntu) — reduced desktop overhead for appliance duty; strong MPF+Godot Linux support; no forced reboots. CLI required for MPF install and systemd autostart.
2. **Linux Mint** — Scott's prior Linux experience; GUI-first distribution; same MPF+Godot Linux path as Ubuntu. CLI required for MPF install and autostart.
3. **Windows 11 Home (as installed)** — fallback if Linux integration proves difficult. Windows Update interruption risk must be mitigated; Home edition limits update deferral tools vs Pro.

**Decision criteria** (to be evaluated at integration):
- MPF + GMC install cleanliness
- Autostart reliability (appliance boots directly into the game)
- Idle power / thermal behavior
- Long-term unattended stability

## 5. Burn-in test (on receipt, within 14-day eBay return window)

| Step | Pass criterion |
|---|---|
| Power-on / BIOS reach | Unit posts; BIOS reports 8 GB RAM, 480 GB SSD, N95 CPU |
| BIOS `State After G3` | Setting exists under Chipset > PCH-IO Configuration and can be set to `S0 State`; re-enter BIOS after a full Windows boot and confirm it persisted |
| Power cycle from S5 | Shut down from Windows (host reaches S5), remove AC for 10 s, restore AC — host boots with no button press. This is the sequence the machine uses; testing by pulling AC while the unit is running does not prove it |
| Windows boot | OS loads, settles at idle without errors |
| Memory test | Runs clean for ≥ 30 minutes (Windows Memory Diagnostic or memtest86 USB) |
| CPU stress | Sustained load ≥ 30 minutes without thermal throttling or crash |
| SSD check | SMART attributes nominal; sequential read ≥ 400 MB/s |
| Dual HDMI | Both HDMI outputs drive 4K@60 Hz simultaneously |
| USB ports | All 4 host USB-A ports enumerate a known device (port 4 through the maintenance hub); the hub's free port enumerates a test device |
| Ethernet / Wi-Fi | Both connect to a known network |

Any failure → return via eBay within window.

## 6. Open items

None in session notes. Burn-in on receipt and OS selection carried in this document only.
