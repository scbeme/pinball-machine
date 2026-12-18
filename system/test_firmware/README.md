# Test firmware code

**Revision:** 20261218-01 · **Date:** 2026-12-18

Single home for Blue Pill bench **test firmware source** and its host scripts (github_workflow section 10, Location exception). Test cards, bench-circuit SVGs, build photos and `test_data_log.xlsx` stay in their owning `tests/` folders and link here.

## Files

| File | Purpose | Owning test card | Status |
|---|---|---|---|
| `test_solenoid_current_main.c` | Solenoid characterization firmware: USB serial command channel, three coil outputs, OPP PWM fire / hold / read | [Solenoid current test](../system_common_components/tests/test_solenoid_current.md) | Not written |
| `test_solenoid_current_host.py` | Host script: serial, command/reply log, writes answers into a copy of the data workbook | Same | Not written |
| `device_functional_test_main.c` | Multi-module device functional test firmware: shared core plus one module per device, module selected over USB serial. First module is the WS2812B lights module | Per device test card | Not written (future) |

## Two firmwares, not one

| Firmware | Scope | Why separate |
|---|---|---|
| Solenoid characterization | Characterizes the JF-1039B solenoid only. Never used to operate a prototype device | Keeps coil-firing code out of any firmware that runs on prototype devices |
| Device functional test | Operates prototype devices for functional testing, one module per device | One flash image and one serial interface for all device functional tests |

Both are built by revising the proven WS2812B dome baseline firmware (`devices/lights/common_components/tests/test_ws2812b_dome_baseline_main.c`), which supplies the verified 72 MHz clock setup, GPIO and PC13 indication pattern, and HardFault handling.

## Build and flash

| Item | Value |
|---|---|
| Target | STM32F103C8T6 Blue Pill, STM32Cube HAL, application at 0x08002000 |
| Build env | `bluepill_usb`, shared bench `test_bluepill_usb_bootloader_platformio.ini` ([USB bootloader card](../system_common_components/tests/test_bluepill_usb_bootloader.md)) |
| PlatformIO project on the Air | Shared bench project `pio-bluepill`. Copy the chosen `_main.c` to `src/main.c`, then build and upload |
| Bootloader | STM32duino USB DFU (`generic_boot20_pc13`). Switching between test firmware and OPP needs the bootloader install in the USB bootloader card |
| Step 0 | Upload the test's firmware before every run. The chip has no version string and its flash cannot be read back, so a board is never assumed to hold it |

Bootloader tooling (linker script, DFU upload and flash scripts, `platformio.ini`) stays in `system/system_common_components/tests/` with the USB bootloader card that owns it.

## Version

The file here is the version. Older versions stay in Git history; no firmware tag or register is kept.
