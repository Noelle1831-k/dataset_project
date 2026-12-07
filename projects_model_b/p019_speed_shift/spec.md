# Speed Shift — Model-B Spec

Deterministic, integer-only, stdin -> stdout racing simulation. One command per line.
Blank lines are ignored. `EXIT` / `QUIT` / EOF end the stream with exit code 0.
Every invalid line prints a single `ERR <CODE>` line and leaves state untouched.

## Constants

- Car id: 1..12 chars, `[A-Za-z0-9_-]`, unique.
- `top` = 100..400 kph, `accel` = 1..100, `grip` = 1..100.
- `laps` = 1..20, `track` = 100..5000 metres.
- `gear` = 1..8. Gear ceiling `cap = (top * gear) / 8` (floor integer division).

## Physics (one SHIFT = one 1-second tick, exact integers)

```
boost   = accel * 2
jump    = gear - prev_gear          (prev_gear = 1 on a fresh car)
penalty = jump if jump > 1 else 1
boost   = boost / penalty           (floor)
if jump <= -2: boost = 0            (money shift kills momentum)
cap_adj = cap - (cap * (100 - grip)) / 400
if cap_adj < 0: cap_adj = 0
if cap_adj >= speed: speed = min(cap_adj, speed + boost)
else:
    drop = ((speed - cap_adj) * grip) / 200
    speed = speed - drop
    if speed < cap_adj: speed = cap_adj
dist   = speed * 1000 / 3600        (metres covered this tick)
```

`grip` slows decay only, never growth. All divisions are non-negative floor
divisions so C `/`, Python `//` and JS/C++ integer truncation agree exactly.

## Commands

| Command | Success output |
| --- | --- |
| `REGISTER <id> <top> <accel> <grip>` | `OK CAR <id> <top> <accel> <grip>` |
| `FILTER <min_top> <min_grip>` | `CARS <n>` + `CAR <id> <top> <accel> <grip>` sorted by top desc, grip desc, id asc |
| `RACE <race_id> <laps> <track> <car[,car...]>` | `OK RACE <race_id> <laps> <track> <n>` |
| `SHIFT <race_id> <car_id> <gear>` | `TICK <tick> <car_id> <speed> <gear> <dist>` |
| `ROLLBACK <race_id>` | `ROLLBACK <race_id> <tick> <car_id>` |
| `LEADERBOARD <race_id> [k]` | `BOARD <race_id> <n>` + `P<pos> <car_id> <dist> <speed> <gear> <laps> <flag>` |
| `STATS <race_id>` | `STATS <race_id> ticks=<n> cars=<n> mean=<m> median=<md> min=<mn> max=<mx> leader=<id> dist=<d>` |

`flag` is `RUN` while unfinished and `FIN` once `laps` are complete.
Tie-breaks for standings: distance desc, then speed desc, then car id asc.
`median` is the upper median of the entrant speeds (`vals[n // 2]` of the
ascending list) so it is always an exact integer. `mean` is a floor division.

## Errors

`ERR BAD_SYNTAX`, `ERR BAD_ARG`, `ERR BAD_GEAR`, `ERR DUP_ID`, `ERR NOT_FOUND`,
`ERR RACE_OVER`, `ERR NO_HISTORY`, `ERR EMPTY`. `ERR RACE_OVER` is raised when a
`SHIFT` targets a car that has already completed its laps; other entrants in the
same race stay drivable.
