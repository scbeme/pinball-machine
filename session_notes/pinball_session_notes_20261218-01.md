# Pinball Session Notes

**Revision:** pinball_session_notes_20261218-01
**Date:** 2026-12-18
**Status:** Verified the DP-28B CobraPin SweetLED expansion board processor and firmware against Cobra Amusements sources and corrected the conflicting statements across five documents. Reconsidered the bench test firmware structure: the solenoid characterization firmware becomes a standalone file, separate from the multi-module device functional test firmware. Documents revised and the Claude Code build brief produced. Solenoid characterization firmware and host script written (Claude Code), audited and published (release v2026.12.18.1); not yet run on hardware.

## 1. Open Items

| ID | Deliverable | Owner | Status | Blocked by |
|---|---|---|---|---|
| OI-01 | Move DC-07 Drop target 4-blade (inline) Hall perf board fire LED downstream of D1 | Scott | Open | — |
| OI-15 | Remove DP-21 Exit button and DP-22 Volume control from the Device Registry graphic (`system/drawings/device_registry.svg`) at the next registry update | Scott | Open | — |
| OI-16 | Supply the remaining Hall perf board CAD files as `dc-06_drop_target_hall_perf_bd.<ext>` and `dc-07_...` (DC-05 supplied) | Scott | Open | — |

**OI changes this session:** none proposed. The solenoid characterization firmware build is tracked by the test card and the new dashboard line, not as an Open Item.

## 2. Scope

Verify the DP-28B CobraPin SweetLED expansion board information and correct every conflicting document. Then settle the bench test firmware structure and revise the documents and the Claude Code brief so the solenoid characterization firmware can be written.

## 3. Decisions

| ID | Tag | Decision |
|---|---|---|
| D129 | DP-28B processor and firmware | The DP-28B CobraPin SweetLED board uses the same processor and OPP firmware as the DP-28A CobraPin processor boards, per Cobra Amusements (maker). Supported by Cobra's shop listing, which sells one CobraPin processor board in OPP-configured variants (Boards 0, 1, 2, 3 and 252), Board 252 being the FadeCandy-alternative LED variant: one chain of 256 LEDs addressed 252-0-0 to 252-0-255, data on pin B15; and by Cobra's published Board 252 OPP wing configuration file. Not bench verified. The chip marking on the board photo is not legible and no Cobra document names the part. Corrects the conflicting "Expansion board firmware not verified" text in the Machine Master and the system architecture drawing |
| D130 | DP-28B input count | 30 direct inputs, per the Cobra shop listing. The board silkscreen shows 31 numbered pins; one numbered pin is not counted as an input (which one is not identified). The design requires 14 expansion inputs, so there is no design effect |
| D131 | Test firmware structure | **Two separate firmware files, both built by revising the proven WS2812B dome baseline firmware.** (1) Solenoid characterization firmware: standalone, characterizes the JF-1039B solenoid only, never used to operate a prototype device, so coil-firing code stays out of any firmware that runs on prototype devices. (2) Device functional test firmware: one file holding a shared core plus one module per device, module selected over USB serial; first module is the WS2812B lights module; written when the next device functional test needs it. Supersedes D124 Firmware architecture, which placed the coil test as a module inside the single multi-module firmware |
| D132 | Test firmware home | Both firmware files and the solenoid host script live in `system/test_firmware/` (D126 Test firmware home). Amends D126: the bootloader tooling (linker script, DFU and flash scripts, `platformio.ini`) stays in `system/system_common_components/tests/` with the USB bootloader test card that owns it, so that card's links are unaffected. `github_workflow.md` section 10 revised to carry the test firmware location exception; dashboard line **System > Integration & Test > "Test firmware code"** added with its scan rule |
| D133 | Solenoid test card firmware spec | The approved firmware specification in the solenoid current test card stands unchanged. The multi-module `mode` command proposed 2026-12-17 does not apply and is withdrawn. Only the file paths changed |
| D134 | Solenoid firmware escalation dispositions | Scott approved: one `RUN` line per repeat kept; cooldown after a stop kept; USB VID:PID 0483:5740, 10 ms PA12 re-enumeration, buffer sizes and interrupt priorities accepted as implementation details; `lib/st_usb_device` build files stay outside the repo; `pyserial` and `openpyxl` to be installed on the Air for step 0. Remaining administrative items dispositioned by Claude on Scott's delegation: GPLv3 scope recorded in the test firmware README (no LICENSE file added); unused `blink_n()` left and noted; host `--session DIR` chosen per session, outside the repo; unstated run-map settings keep the board's value and the `RUN` line records every value; README and card status text updated |

## 4. Work this session

- Verified the DP-28B CobraPin SweetLED processor and firmware against the Cobra Amusements shop listings, the Pinball Makers CobraPin wiki, Cobra's published Board 252 OPP configuration file and the board photo in the repository.
- Corrected the conflicting expansion board firmware statements in the Machine Master, the Electrical Master, the DP-28 Controller board README, the OPP firmware README and the system architecture drawing.
- Revised `github_workflow.md` section 10 for the test firmware location exception.
- Revised the solenoid current test card file paths and status.
- Added `system/test_firmware/README.md`, the dashboard "Test firmware code" line and its scan rule.
- Produced the Claude Code build brief for the solenoid characterization firmware.

## 5. Next session: bench start

**Do first (Air):**

| Step | Detail |
|---|---|
| Sync the Air clone | `~/github repositories/pinball-machine` is on branch `dev/sweetled-firmware-wording` with an unpushed local commit 145761b (the push failed, HTTP 403). The same files are on `main` via PR #109. Switch the clone to `main` and pull; the local commit is redundant and is not pushed |
| Confirm the firmware on the Air | `~/projects/stm32-bench/pio-bluepill/src/main.c` was overwritten by Claude Code with the solenoid firmware; it must equal `system/test_firmware/test_solenoid_current_main.c` on `main` (compare, do not assume). The previous WS2812B `src/main.c` is saved as `~/projects/pinball-machine/pio_bluepill_src_main_before_solenoid_20261218-01.c`. ST USB library files are in `pio-bluepill/lib/st_usb_device/` (outside the repo, D134) |
| Python for the host script | `pyserial` 3.5 and `openpyxl` 3.1.5 are in the venv `~/projects/pinball-machine/venv` only (system `python3` has neither; Homebrew Python is externally managed, so nothing was installed system-wide). Run the host script as `~/projects/pinball-machine/venv/bin/python ~/"github repositories"/pinball-machine/system/test_firmware/test_solenoid_current_host.py [--session DIR] <command>`. The folder name has a space, so keep it quoted |
| Session folder | Host `--session DIR` is given before the command and as a full path, outside the repo (suggested: a new dated folder under `~/projects/pinball-machine/`). It holds `serial_log.txt` and the workbook copy `test_data_log_session_copy.xlsx` |
| Claude Code | Scott launches it on the Air (Cowork cannot type into it); sign in with `/login` if the login has expired |

**Bench steps** (test card `system/system_common_components/tests/test_solenoid_current.md`, Build order):

| Step | Action | Pass |
|---|---|---|
| 0 | Host tools in the venv | Both packages import with the venv Python |
| 1 | Bare Blue Pill over USB-C, upload the firmware through the bootloader, then host `ports` and `send --port <port> ver` | Board listed as USB 0483:5740; `ver` answers |
| 2 | 24 V off, logic ground connected; `read fire` | Driver board LEDs follow; stop and RESET turn them off. Needs the rig (not built) |
| 3 | All commands and the host script | Every command and range check answers as the card states. Needs the rig |

Port name comes from `ports` (`/dev/cu.usbmodem...`). Firmware is uploaded before every run (README, Step 0). Not hardware verified: USB enumeration, timer timing, the parser, stop latency, watchdog and the host script against the real port.

**Publish:** nothing pending.

## 6. Limitations

- Firmware and host script are written and committed (Claude Code, 3 audit rounds, then independent audit by Claude: no defects). Compiled and replication gate passed on the Air. Not run on hardware: USB enumeration, timing, parser, stop latency, watchdog and the host script against the real port are untested until bench steps 1-3.
- The DP-28B CobraPin SweetLED processor and firmware rest on the maker's statement and his published configuration file. Not bench verified; the processor part number is not named by any Cobra document.
- The 30 versus 31 input-pin discrepancy is recorded, not resolved.
- The MacBook Air was not connected this session, so the branch is pushed but not merged, and the brief was delivered as a file rather than saved to the Air.
