# DP-42 USB hub

**Revision:** 20261215-01 · **Date:** 2026-12-15

## Role

Permanent self-powered USB hub on the [DP-27 Host computer](../dp-27_host_computer/README.md) 4th USB-A port. It carries the EG STARTS encoder ([DP-23 Monitor menu joystick](../../controls_tilt/dp-23_monitor_menu_joystick/README.md), [DP-12 Game setup/start button](../../controls_tilt/dp-12_game_setup_start_button/README.md), [DP-20 Programmable button](../../controls_tilt/dp-20_programmable_button/README.md)) and leaves a free maintenance port so a keyboard, mouse or flash drive can be connected for setup and service without unplugging a proven link.

The three OPP serial links (DP-28A processor boards 0 and 1, DP-28B SweetLED) stay on direct host ports, so the hub does not reorder their serial device paths.

## 1. Requirements

| Item | Requirement |
|---|---|
| Function | Expand host USB-A port 4 into the EG STARTS encoder plus one or more free maintenance ports |
| Type | Self-powered (external DC brick), so hub current does not load the host port |
| Ports | ≥ 4 downstream USB-A (1 encoder + ≥ 1 free) |
| Speed | USB 2.0 sufficient (encoder is HID; maintenance devices are keyboard/mouse/flash drive) |
| Mounting | Cabinet-internal; location TBD by CAD |
| Part | TBD |

## 2. Mechanical

TBD, defined by CAD.

## 3. Electrical

Self-powered; its own DC brick, AC switched by [DP-13 Master power switch](../../controllers_power/dp-13_master_power_switch/README.md). Upstream to host USB-A port 4.

## 4. Software

N/A — transparent USB hub; no firmware.

## 5. Acceptance Criteria

TBD
