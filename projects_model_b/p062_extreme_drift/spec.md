# Extreme Drift — deterministic drift-scoring CLI (Model-B)

Pure `stdin` -> `stdout`. One command per line, whitespace-separated tokens.
Blank lines are ignored. `EXIT`, `QUIT` or EOF terminate with status 0.
Every failure prints `ERR <CODE>` and keeps exit status 0.

## Scalar rules

* Integers are ASCII `-?[0-9]+` with magnitude <= 1e18, otherwise `ERR ARG`.
* Driver ids match `[A-Z][A-Z0-9_]{0,7}`; anything else is `ERR ARG`.
* Car classes: `RWD` (125), `AWD` (110), `FWD` (100) — basis points of score.
* Tracks (lo speed, hi speed, lo angle, hi angle, score multiplier /100):

| code   | lo | hi | alo | ahi | mult |
|--------|----|----|-----|-----|------|
| COAST  |150 |240 | 30  | 60  | 100  |
| CANYON |170 |280 | 35  | 65  | 112  |
| HARBOR |120 |200 | 25  | 50  | 95   |
| ALPINE |140 |230 | 40  | 70  | 108  |
| NEON   |200 |320 | 30  | 55  | 120  |

## Commands

1. `INIT <track> <surface_grip 0..1000>` -> `OK INIT track=.. grip=..`
2. `REGISTER <id> <RWD|AWD|FWD> <grip 0..1000> <power 0..1000>` -> `OK REGISTER id=.. class=.. grip=.. power=..`
3. `RUN <id> <sector 1..5> <speed 0..400> <angle 0..89> <taps 0..9>` -> `OK RUN id=.. track=.. sector=.. score=.. grade=.. total=.. spins=..`
4. `TUNE <id> <grip_delta -400..400> <power_delta -400..400>` -> `OK TUNE id=.. grip=.. power=..` (clamped to 0..1000)
5. `INSPECT <id>` -> `DRIVER id=.. class=.. grip=.. power=.. runs=.. total=.. best=.. tier=.. grade=.. spins=..`
6. `FILTER <min_total 0..2000000000> <ALL|RWD|AWD|FWD>` -> `FILTER count=N` + `ROW id=.. total=.. best=.. class=..`
7. `LEADERBOARD <k 1..64>` -> `LEADERBOARD count=N` + `RANK rank=.. id=.. total=.. best=..`
8. `STATS` -> `STATS drivers=.. runs=.. total=.. mean=.. median=.. p90=.. outliers=.. spins=..`
9. `ROLLBACK <n 1..256>` -> `OK ROLLBACK steps=.. runs=.. drivers=..`
10. `EXIT` / `QUIT` -> `BYE`

## Score formula (exact integer order, non-negative floor division)

`control = 1000`; subtract `25 * distance outside [alo,ahi]` for the angle,
`60 * abs(taps-3)`, `2 * max(0, 400-grip)`, `2 * max(0, 350-power)`; clamp 0..1000.

`speed_bonus = 30` when `lo <= speed <= hi`, else `-(dist*3 // 2)` with
`dist` the distance outside the band, floored at `-80`. `smult = 100 + speed_bonus`.

```
raw   = speed * (200 + control)
score = raw * smult // 100
score = score * track_mult // 100
score = score * (100 + (sector-1)*15) // 100
score = score * car_bps // 100
score = score * (600 + grip) // 1000
score = score * (600 + power) // 1000
score = score * (800 + surface_grip) // 1000
```

`spin` when `(grip < 250 and speed > 200)` or `taps > 7` or `angle > 80` or `angle < 10`:
halve the score, grade `SPIN`. Otherwise `PERFECT` (control >= 900, speed in band,
taps == 3, score *125//100), else `CLEAN` (control >= 700, score *110//100), else `MESSY`.

Tier from total: `ELITE` >= 10000000, `PRO` >= 1000000, else `ROOKIE`.
Aggregates: mean = sum(total)//drivers (0 drivers -> 0); median over all driver
totals (even count -> floor of the two middle values); p90 index `(n*90)//100`
clamped to n-1; outliers = drivers with runs>0 and total < mean//2.

## Journal / rollback

Each successful `INIT`, `REGISTER`, `RUN`, `TUNE` first pushes the complete
pre-state (drivers + session) onto a journal capped at 256 entries. `ROLLBACK n`
pops `min(n, depth)` entries and restores the pre-state of the earliest undone
operation. Empty journal -> `ERR NOTHING`.

## Error codes

`ERR SYNTAX` (unknown command / arity), `ERR ARG` (non-integer, bad id, bad enum),
`ERR RANGE` (numeric bound), `ERR DUP` (id exists), `ERR NO_DRIVER`,
`ERR NO_SESSION` (RUN before INIT), `ERR LIMIT` (>64 drivers), `ERR NOTHING`,
`ERR OVERFLOW` (total would leave int64).
