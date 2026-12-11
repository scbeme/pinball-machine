# DP-03 Spinner

**Revision:** 20261210-01 · **CAD base name:** spinner · Sensor selected (session 2026-12-10)

## 1. Requirements

| Tier | Qty | Requirements |
|---|---|---|
| Primitive | 1 | **Function:** Count spins of a freely rotating gate as the ball passes through |

## 2. Mechanical

3D-printed spinner gate/flag per CAD. The flag passes through the slot of a slotted optical switch.

## 3. Electrical

| Item | Design solution |
|---|---|
| Sensor | Everlight **ITR9606-F** slotted optical interrupter (5 mm slot, 940 nm, phototransistor). Alt: Vishay TCST2103 |
| Interface | Emitter current-limit resistor; phototransistor output to a CobraPin input (DP-28B expansion); pull-up to 3.3 V or internal |
| Pending | Verify the spinner flag thickness against the ITR9606-F 5 mm slot in CAD (Open Item OI-05) |
| Pin assignments | [Electrical Master I/O map](../../../system/electrical_master.md#io-map) (DP-28B, pin TBD) |

## 4. Software

Each slot interruption = one spin; MPF scores per spin.

## 5. Acceptance Criteria

| Item | Requirement |
|---|---|
| Sensor | ITR9606-F; flag clears the slot (CAD check, OI-05) |

## Parts

| Part | Number | Supplier |
|---|---|---|
| Slotted optical switch | Everlight ITR9606-F (alt Vishay TCST2103) | Mouser / DigiKey |

Consolidated quantities and sourcing: `system/buy_list.xlsx`.
