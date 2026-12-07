# Office Space Utilizer — CLI Protocol

Line protocol on stdin, one response block per command, `QUIT` or EOF exits 0.
Blank lines are ignored. All arithmetic is exact integer arithmetic; utilization
is expressed in basis points (bps, `0..10000`) computed as
`occupancy * 10000 / capacity` with floor division on non-negative values.
Invalid input never crashes: it prints `ERR <CODE>` and processing continues.

## Commands

| Command | Form | Success output |
|---|---|---|
| ADD | `ADD <id> <zone> <capacity> <area>` | `OK ADD <id>` |
| OCC | `OCC <id> <occupants>` | `OK OCC <id> <occupants>` |
| DEL | `DEL <id>` | `OK DEL <id>` |
| UTIL | `UTIL` or `UTIL <zone>` | `UTIL <scope> <occ> <cap> <bps>` |
| RANK | `RANK <k>` | `RANK <n>` then `<pos> <id> <zone> <bps>` |
| OVER | `OVER <bps>` | `OVER <n>` then `<id> <bps>` |
| ZONE | `ZONE <zone>` | `ZONE <zone> <n>` then `<id> <cap> <occ>` |
| STATS | `STATS` | `STATS rooms=<r> cap=<c> occ=<o> area=<a> util=<u> mean_occ=<m> median_occ=<d> hot=<h> idle=<i>` |
| UNDO | `UNDO` | `OK UNDO <id>` |

## Rules

- Names (`id`, `zone`): ASCII alphanumeric first char, then alphanumerics, `_`,
  `-`; length `1..16`. Case sensitive.
- `capacity` in `1..100000`, `area` in `1..1000000` square metres.
- `occupants` in `0..100000` and must not exceed the room capacity (`ERR CAP`).
  A successful OCC records the previous occupancy for UNDO.
- At most 1000 rooms (`ERR FULL`); duplicate id -> `ERR DUP`; unknown id ->
  `ERR NOTFOUND`.
- UTIL scope `ALL` aggregates every room; a named zone that holds no rooms
  yields `ERR NOTFOUND`. `bps` is 0 when the aggregate capacity is 0.
- RANK orders by `bps` descending, then `id` ascending; `k` in `1..1000`, the
  returned count is `min(k, rooms)`.
- OVER lists rooms with `bps >= threshold` (threshold `0..10000`), ordered by
  `bps` descending then `id` ascending.
- ZONE lists rooms of that zone by ascending `id`.
- STATS: `util` is aggregate bps, `mean_occ` is `occ * 10000 / rooms` floored,
  `median_occ` is the lower median of room occupancies, `hot` counts rooms with
  `bps >= 9000`, `idle = cap - occ`.
- UNDO pops the most recent add/occ/delete transition and restores it;
  an empty history prints `ERR EMPTY`.
- Errors: `ERR ARG`, `ERR ID`, `ERR RANGE`, `ERR DUP`, `ERR NOTFOUND`,
  `ERR CAP`, `ERR FULL`, `ERR EMPTY`, `ERR CMD`.
