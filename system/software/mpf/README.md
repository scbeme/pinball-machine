# MPF: Open-Source Baseline (Not Configured)

**Revision:** 20261129-01 · **Date:** 2026-11-29

Rules engine for the DP-27 host computer, running MPF with the Godot Media Controller (`machine_master.md` Electrical item 3). This folder holds the open-source baseline reference only; no project configuration has been applied. When the machine configuration exists (`config/`, `modes/` and the other folders MPF requires), it is added here and this page is updated. The folder always holds the latest version, so no other record is kept.

| Item | Value |
|---|---|
| Baseline | Upstream release, installed with pip on the host. Not copied into this repository |
| Upstream source | https://github.com/missionpinball/mpf |
| License | MIT (upstream `LICENSE.md`, read 2026-11-18) |
| Pinned version | Not decided (Scott). Upstream tags seen 2026-11-18: `v0.81.0` (release), `v0.81.0.dev7` (development). The design documents require v0.80 or later |
| Configuration | None applied |

## CobraPin interface (not configured)

| Item | Value |
|---|---|
| MPF platform | `opp` |
| Driver boards | `gen2` |
| USB | One port per DP-28A processor board; port names are set by the host |
| Board identification | Serial number 0 (board 0) and 1 (board 1) |
| DP-28B expansion board | Not verified |
| Reference | `MPF Config/CobraPinExampleMPFConfig.yaml` in https://github.com/cobra18t/cobrapin, commit `db459d9`; not copied |
