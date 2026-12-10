# DP-04 Tilt sensor

**Revision:** 20261210-01 · **CAD base name:** controls-tilt · Approach selected (session 2026-12-10)

## 1. Requirements

| Tier | Qty | Requirements |
|---|---|---|
| Primitive | 1 | **Function:** Detect excessive cabinet movement (tilt) during play |

## 2. Mechanical

DIY plumb-bob / pendulum: a weighted bob hangs through a conductive ring; cabinet movement swings the bob to touch the ring, closing a digital contact. 3D-printed mount per CAD.

## 3. Electrical

| Item | Design solution |
|---|---|
| Sensor | DIY plumb-bob dry contact (bob + ring), digital closure to ground |
| Interface | CobraPin digital input (DP-28B or a board spare), internal pull-up |
| Note | Analog accelerometer (ADXL/MPU) not used — the I/O has no analog wing and it would need a separate MCU. The GP-08 "ADC tilt values" note is superseded by the digital plumb-bob |
| Pin assignments | [Electrical Master I/O map](../../../system/electrical_master.md#io-map) (pin TBD) |

## 4. Software

Bob-to-ring closure = tilt event; MPF applies the tilt-warning count (GP-07) and penalty.

## 5. Acceptance Criteria

| Item | Requirement |
|---|---|
| Sensitivity | Adjustable (bob gap) toward the GP-08 tilt-sensitivity tiers |

## Parts

| Part | Number | Supplier |
|---|---|---|
| Plumb bob + contact ring | DIY (brass bob + wire/ring) | Amazon |

Consolidated quantities and sourcing: `system/buy_list.xlsx`.
