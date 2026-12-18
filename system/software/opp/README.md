# OPP Firmware: Open-Source Baseline (Not Configured)

**Revision:** 20261218-01 · **Date:** 2026-12-18

Controller firmware for the DP-28A CobraPin processor boards, board 0 and board 1: the same base image on both, each with its own OPP configuration (`machine_master.md` Software item 1). This folder holds the open-source baseline only; no project configuration has been applied. When a configured or modified build exists, its files are added here and this page is updated. The folder always holds the latest version, so no other firmware record is kept.

| Item | Value |
|---|---|
| Baseline image | `OppStm32.3.0.0.1.hex`, prebuilt, 84064 bytes. Not stored in this repository (third-party binary, `github_workflow` section 10); present on Scott's bench computer at `~/projects/stm32-bench/pio-bluepill/opp/` (SHA-256 verified 2026-11-19) |
| SHA-256 | `796c44e2902efbf6ba143a1cfe3da4d69cbe457db6d8b281305e2733564747fc` |
| Layout (read from the hex file) | Bootloader at 0x08000000 (4064 bytes); application at 0x08001000 (26472 bytes) |
| Target | STM32F103 |
| Upstream source and version | `https://github.com/openpinballproject/opp`, file `Stm32Workbench/Gen3Images/OppStm32.3.0.0.1.hex` (firmware version 3.0.0.1). SHA-256 identical to that file at `main` commit c639757 (2026-05-09), checked 2026-11-19 |
| License | GPLv3: repository `LICENSE.txt`, and the application and bootloader source headers (Hugh Spahr). Exceptions: bootloader USB code `Booty/src/cdc_loop.c` is Apache-2.0 (Dmitry Filimonchuk); ST HAL and USB middleware carry ST terms. GPLv3 allows modifying and redistributing a fork under GPLv3. Read from the source 2026-11-19 |
| Loading | ST-Link, whole chip (bench environment `opp_flash`, `pio-bluepill/opp/flash_opp.py` present on the bench computer). It replaces the USB bootloader; going back to test firmware needs the bootloader install in [test_bluepill_usb_bootloader.md](../../system_common_components/tests/test_bluepill_usb_bootloader.md). ST-Link use with the processor board fitted to CobraPin is not verified |
| Bench load status | Not verified. The image and flash script exist on the bench computer; no flash log or test card result is recorded |
| CobraPin compatibility | Firmware version 3.0.0.1 on CobraPin is not verified |
| Configuration | None loaded. Reference configuration files are listed below |

## Configuration files (reference, not loaded)

Upstream: https://github.com/cobra18t/cobrapin, commit `db459d9ed5b3528c2ab9b2fb72c7eb50baca628b` (2026-07-06); GPLv3 (repository `LICENSE.txt`). Not copied into this repository. Files are in its `OPP Config/` folder.

| Processor board | Serial number | File | Wing layout | SHA-256 |
|---|---|---|---|---|
| Board 0 | 0 | `CobraPin_Board0.py` | NEO_SOL, SOL, SOL, SOL | `b44994e3c11d537a552f31d7c78fd275631c4dd81a1056ca2fff27ef22871904` |
| Board 1 | 1 | `CobraPin_Board1_Direct.py` | NEO_SOL, SOL, INP, INP | `9e4360b7bbb4758b3abf943716e6754fb212814ca1dcfb217f6bcff122e86dd6` |

Upload: over USB with the OPP `Gen2Test.py` tool; the board serial number is set with `-ser=`. The CobraPin guide states Python 2 (not verified against the current OPP tool).

**Caution:** match each configuration to its processor board. A wrong configuration can damage MOSFETs, coils or fuses. Upload, then test first with coil power off.

## Expansion board (DP-28B)

| Board | Status |
|---|---|
| SweetLED | Same processor and OPP firmware as the other boards (maker, Cobra Amusements); Cobra's published configuration is an OPP wing configuration. Not bench verified. `CobraPin_Board252_FC_inputs.py`, same upstream folder and commit; wing layout NEO, INP, INP, INP; SHA-256 `f61f2536b742e2beede567e1daea83732acaea34c6f5f3a8e693387287fc898f`. Its file header describes a firmware regression-test configuration, and its header comment does not match its wing array. Not loaded or verified |
| CobraPin Satellite (backup) | `CobraPin_Board3_Satellite_servos.py` is in the same upstream folder; configuration not selected |
