# DP-12 Game setup/start button

**Revision:** 20261213-01 · **CAD base name:** controls-tilt

## 1. Requirements

| Tier | Qty | Requirements |
|---|---|---|
| Primitive | 1 | **Function:** Enter/Select — confirms the highlighted on-screen menu choice; acts as Start from the Attract screen. Control name: Button-1 |

## 2. Electrical

| Item | Design solution |
|---|---|
| Switch | Arcade pushbutton from the EG STARTS kit (ASIN B01M2X88QP); constant-on LED (not host-controlled). Primary path: to the DP-27 host via the kit USB encoder. Fallback: closes a CobraPin board-0 J2 input to ground |
| Pin assignments (fallback) | [Electrical Master I/O map](../../../system/electrical_master.md#io-map): DP-12 on board 0 (J2, C13) — wired only if the kit encoder is not used |

## 3. Status

Supplied by the EG STARTS kit (shared with DP-23 and DP-20). Sourcing in `system/buy_list.xlsx`.
