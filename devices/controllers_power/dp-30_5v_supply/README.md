# DP-30 5 V supply

**Revision:** 20261129-01 · **Source:** PMDD Table 5.3-3 (P-06)

## 1. Requirements

| Item | Requirement |
|---|---|
| Function | Separate fused 5 V DC supply. Lighting rail: F_5V_LED to CobraPin NeoPixel 5 V input J10 (CobraPin fuse F4 to J11, J12, J14). Logic rail: F_5V_LOGIC to the Hall sensor boards (DC-05, DC-06, DC-07) and switch inputs |
| Processor boards | Powered over USB from the host, not from this supply |
| Light group 3 | 5 V feed TBD (expansion board) |
| Regulation | 5.0 V (WS2812B maximum 5.3 V) |
| Rail | No series diodes on the rail |
| Rating | TBD |
| Grounds | 5 V return to the single star ground at the CobraPin board ground; connection point and routing TBD |

## 2. Mechanical

TBD, defined by CAD.

## 3. Electrical

TBD

## 4. Software

N/A

## 5. Acceptance Criteria

TBD
