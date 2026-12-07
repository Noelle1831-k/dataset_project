# Top Gear Challenge — Model-B CLI Engine

Integer-only, deterministic, `stdin` -> `stdout` line protocol. Every accepted
command prints one or more `OK ...` lines; every rejected command prints exactly
one `ERR <CODE>` line. Blank lines and `#` comments are ignored. `EXIT` or
`QUIT` (or EOF) terminates with status `0`. Invalid input never terminates the
process and never raises.

## Commands

### `INIT track=<name> [laps=1..9] [limit=50..20000]`
Starts a fresh championship: clears cars, journal and counters. `laps` defaults
to `3`, `limit` defaults to `900`. One lap is `1000` distance units.

### `REGISTER id=<id> name=<name> speed=10..400 grip=0..100 fuel=10..999`
Registers a car. `id`/`name` are alphanumeric tokens, stored lowercased.

### `MOVE id=<id> dist=1..500 [mode=eco|normal|push]`
Drives one tick-budget segment. Mode table (`mult`, `fuel_num`, `wear_div`, `bonus`, `lat`):

| mode   | mult | fuel/10 dist | wear divisor | max bonus | lat |
|--------|------|--------------|--------------|-----------|-----|
| eco    | 60   | 2            | 50           | 4         | 0   |
| normal | 100  | 3            | 25           | 8         | 2   |
| push   | 130  | 5            | 10           | 15        | 5   |

- `cap = speed * mult // 100`, `actual = min(dist, cap)`.
- `ticks += actual*100 // speed + (100-grip)//5 + lat`.
- `fuel -= actual*fuel_num // 10`; insufficient fuel -> `ERR FUEL`, status `OUT_OF_FUEL`.
- `wear += actual // wear_div`; reaching `100` -> `ERR WORN`, status `WORN`.
- `actual == cap` grants the mode bonus; every crossed 250-unit band grants `25`.
- Crossing `laps*1000` sets `FINISHED` (`ticks <= limit`) or `TIMEOUT`.

### `UNDO [n=1..100]`
Replays the journal backwards by `n` snapshots (default `1`). Requires at least
`n` entries, otherwise `ERR RANGE` with no mutation.

### `SCORE id=<id>`
`score = dist//5 + bonus*20 + time_part - wear*3`, where `time_part` is
`(limit - ticks)*2` only for a `FINISHED` car.

### `LEADERBOARD [k=1..50] [sort=score|time|dist]`
Top-K over cars that have moved. Tie-break: `score` desc -> `ticks` asc -> `id`
asc; `time` asc -> `dist` desc -> `id`; `dist` desc -> `score` desc -> `id`.

### `STATE`
Session summary plus one `CAR` line per car, ordered by id.

## Error codes
`SYNTAX`, `ARG`, `RANGE`, `STATE`, `DUP`, `NOTFOUND`, `FUEL`, `WORN`, `EMPTY`,
`UNKNOWN`. All are printed as `ERR <CODE>` and leave the exit code at `0`.
