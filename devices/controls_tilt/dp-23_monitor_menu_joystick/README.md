# DP-23 Monitor menu joystick

**Revision:** 20261213-01 · **CAD base name:** controls-tilt

## 1. Requirements

| Tier | Qty | Requirements |
|---|---|---|
| Primitive | 1 | **Function:** Highlight (navigate) the on-screen game menus on DP-27 Host computer. Control name: Joystick. 4/8-way direction only (no push-select) |

## 2. Electrical

| Item | Design solution |
|---|---|
| Control | 8-way arcade joystick from the EG STARTS kit (ASIN B01M2X88QP) |
| Interface | USB to the DP-27 host via the kit's zero-delay encoder (one USB gamepad); GMC (Godot) reads it for menu navigation |

## 3. Status

Joystick supplied by the EG STARTS kit (shared with DP-12 and DP-20); constant-on LED buttons. Sourcing in `system/buy_list.xlsx`.
