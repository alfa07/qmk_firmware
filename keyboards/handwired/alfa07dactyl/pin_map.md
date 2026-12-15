# Pin map

Pins the firmware uses (from `keyboard.json` and `config.h`). The same on both halves.

| Matrix column | 0 | 1 | 2 | 3 | 4 | 5 |
|---|---|---|---|---|---|---|
| Pin | GP2 | GP3 | GP4 | GP5 | GP6 | GP7 |

| Matrix row | 0 | 1 | 2 | 3 | 4 | 5 |
|---|---|---|---|---|---|---|
| Pin | GP13 | GP12 | GP11 | GP10 | GP9 | GP14 |

Diodes: COL2ROW. TRRS serial: TX GP16, RX GP17 (full duplex; TX on one half goes to RX on the other).

## Older wiring notes

These earlier notes don't match the firmware above (GP8 vs GP7, and 7 rows from GP9 to GP15). They're kept in case the labels match wires on the build:

    c1 -> GP2   c2 -> GP3   c3 -> GP4   c4 -> GP5   c6 -> GP6   c7 -> GP8
    r1 -> GP9   r2 -> GP10  r3 -> GP11  r4 -> GP12  r5 -> GP13  r6 -> GP14  r7 -> GP15
