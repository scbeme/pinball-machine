# DP-20 Programmable button

**Revision:** 20261213-01 · **CAD base name:** controls-tilt

## 1. Requirements

| Tier | Qty | Requirements |
|---|---|---|
| Primitive | 2 | **Function:** Player action buttons, function assigned by the game scenario. Control names: Button-2, Button-3 |

## 2. Electrical

| Item | Design solution |
|---|---|
| Switch | Arcade pushbuttons from the EG STARTS kit (ASIN B01M2X88QP); constant-on LED (not host-controlled). Primary path: to the DP-27 host via the kit USB encoder. Fallback: closes a CobraPin board-0 J2 input to ground |
| Pin assignments (fallback) | [Electrical Master I/O map](../../../system/electrical_master.md#io-map): DP-20L/DP-20R on board 0 (J2, C14/C15) — wired only if the kit encoder is not used |

## 3. Status

Supplied by the EG STARTS kit (shared with DP-23 and DP-12). Sourcing in `system/buy_list.xlsx`.
