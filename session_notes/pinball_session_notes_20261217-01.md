# Pinball Session Notes

**Revision:** pinball_session_notes_20261217-01
**Date:** 2026-12-17
**Status:** Planning session for the solenoid coil test firmware. Chose a single multi-module Blue Pill bench firmware, built by revising the existing WS2812B light firmware; defined its repository home (`system/test_firmware/`); verified the existing light code; recorded the Cowork/Claude Code division of work as a standing rule. A Claude Code build brief was produced and kept on the MacBook Air. No firmware written or built; no repository structure changes made yet. This notes file is the only item published this session.

## 1. Open Items

| ID | Deliverable | Owner | Status | Blocked by |
|---|---|---|---|---|
| OI-01 | Move DC-07 Drop target 4-blade (inline) Hall perf board fire LED downstream of D1 | Scott | Open | — |
| OI-15 | Remove DP-21 Exit button and DP-22 Volume control from the Device Registry graphic (`system/drawings/device_registry.svg`) at the next registry update | Scott | Open | — |
| OI-16 | Supply the remaining Hall perf board CAD files as `dc-06_drop_target_hall_perf_bd.<ext>` and `dc-07_...` (DC-05 supplied) | Scott | Open | — |

**OI changes this session:** none (approved by Scott). The bench firmware build is next session's tracked task (section 5), not an Open Item.

## 2. Scope

Plan the firmware for the solenoid current test (coil test rig), reusing the existing Blue Pill environment and the OPP/MPF solenoid drive. Decide the firmware architecture, its repository home, and produce the Claude Code build brief. Firmware authoring and the repository changes are next session (Claude Code).

## 3. Decisions

| ID | Tag | Decision |
|---|---|---|
| D124 | Firmware architecture | One multi-module Blue Pill bench firmware (shared core + modules selected over the USB serial link), replacing one firmware file per test. Built by revising the existing WS2812B light firmware: its LED + SW1 code becomes a selectable "lights" module, a new "coil" module is added (PA8/PA9/PA10, OPP PWM engine, fire/hold/read), and a serial module selector is added. Both modules ship in the first build; the lights side is re-confirmed when the LEDs are next connected. |
| D125 | Existing code verified | The repository master light firmware (`devices/lights/common_components/tests/test_ws2812b_dome_baseline_main.c`, rev 20261120-01) is functionally identical to the bench working copy (`~/projects/stm32-bench/pio-bluepill/src/main.c`); only the header comment block differs. Neither opens a USB serial port — the USB is used for power and DFU flashing only. The USB CDC serial interface (ST USB Device Library) is therefore added as the new command/selector channel; the light logic is unchanged. |
| D126 | Test firmware home | New repository folder `system/test_firmware/` is the single home for all test firmware code: the multi-module firmware, `platformio.ini`, the `usb_boot/` tooling, and `host/` scripts. A new dashboard line **System > Integration & Test > "Test firmware code"** links to it. Test cards, bench-circuit SVGs, build photos and `test_data_log.xlsx` stay in their device/common `tests/` folders and reference the firmware here. This reverses `github_workflow.md` §10 (test code beside its card) and adds a dashboard line — both approved by Scott 2026-12-17; to be implemented and recorded in the `github_workflow` revision next session. |
| D127 | OPP replication | The coil module replicates the approved solenoid test card spec and the OPP `PWM_MASK[32]` pattern (`openpinballproject/opp` commit c639757, GPLv3, cited in the firmware header). Mapping: `fire_step` N (1-32) -> `PWM_MASK[N-1]`; `hold_step` N (1-8) -> `PWM_MASK[2N-1]`. Faithful-replication gate before any bench run (host-side, no hardware): `popcount(PWM_MASK[k]) == k+1` for all k 0..31, and the firmware's per-slot output matches the table lookup for all 32 fire and 8 hold steps. |
| D128 | Division of work (standing) | Fixed division, recorded so it is not re-stated each session: Scott does mechanical CAD and eCAD drawings, design decisions and approvals, and the physical bench tasks; this Cowork session plans the firmware/software, writes the Claude Code brief, answers design questions, and does documentation/admin and GitHub; Claude Code on the Air writes, builds and flashes the firmware/code and runs the live bench-test prompts, from the Cowork plan and the approved test card. Every session, review the relevant GitHub design documents for the devices/systems the task touches before doing the task. |

**Pending Scott approval (not yet a decision):** the solenoid test card firmware-spec section will be revised for the multi-module design (`mode` command; spec moved to the firmware header with a pointer from the card). This is a firmware-behavior change; Claude Code proposes the card edit alongside the code next session.

## 4. Work this session

- Read the OPP (`digital.c`, commit c639757) and MPF (`opp_coil.py`) solenoid drive; confirmed the `fire_step`/`hold_step` to `PWM_MASK` mapping used by the test card matches both.
- Verified the existing light firmware (D125) by diffing the repository master against the bench working copy.
- Confirmed the Blue Pill toolchain and the ST USB CDC library are present in the `pio-bluepill` project on the Air.
- Produced the Claude Code build brief `claude_code_brief_bluepill_bench_fw_20261217-01.md` (kept on the Air at `~/projects/pinball-machine/`, not published; its decisions are recorded here for document control).

## 5. Next session (Claude Code)

Build `bluepill_bench_firmware_main.c` per the brief (shared core + USB CDC + selector + lights + coil modules); create `system/test_firmware/` with the `git mv` moves of the bootloader tooling; add the dashboard "Test firmware code" line; revise `github_workflow.md` §10; add the `host/` script; revise the coil test card firmware-spec section (Scott approves); update the USB bootloader card links. Publish as one coherent batch and verify scan, Pages and the live site.

## 6. Limitations

- Firmware is not yet written or built; the architecture and plan are approved, the code is not.
- The coil test card firmware-spec revision is pending Scott's approval.
- The lights module behavior is re-confirmed only when the LEDs are connected.
