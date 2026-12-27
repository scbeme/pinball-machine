# CLAUDE.md

Entry point for Claude in this repository. Rules live in `.github/github_workflow.md`; this file only points to them.

## Before any reply

1. `main` of `scbeme/pinball-machine` is the ONLY design master.
2. Read `.github/github_workflow.md` first.
3. Read `system/electrical_master.md`, `system/machine_master.md` and the `README.md` of every device the task touches.
4. Never use the Claude Project documents (`claude/`, `ref-only_`) as a design source. They are frozen and stale.
5. Never invent decisions, requirements, part specs or test results.

## Current design (do not rely on older text)

- Controller: CobraPin Pinball Controller (DP-28A) plus SweetLED expansion (DP-28B). Topedal is retired.
- Host: DP-27 Host computer (Beelink Mini S12 N95).
- No servos.

## Approvals

- Design changes, repository structure, new files and deployment settings: Scott's approval (`.github/github_workflow.md`, sections 1, 14 and 15).
- Never commit directly to `main`; use `dev/<topic>` branches and pull requests.

## Claude Code view on the MacBook Air (keep unchanged)

- VS Code with project `pio-bluepill` (`~/projects/stm32-bench/pio-bluepill`).
- Top half: editor (`platformio.ini`).
- Bottom half: **Terminal** tab running Claude Code, input line at the bottom of the window, auto mode.
- Do not open Claude Code as an editor tab or side panel, and do not rearrange the window.
- To start: **Terminal** menu, **New Terminal**, type `claude`, press Return, then Shift+Tab until it shows auto mode.
