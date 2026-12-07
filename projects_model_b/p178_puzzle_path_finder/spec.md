# Puzzle Path Finder — protocol contract

Deterministic `stdin -> stdout` engine. One command per line, blank lines and
lines whose first token starts with `#` are ignored. Every argument is a
`key=value` pair; keys are case-insensitive, values are case-sensitive unless
stated. All arithmetic is exact integer arithmetic. Any failure prints a single
`ERR <CODE>` line and never aborts the process.

## Exit codes / status codes

`, `ERR` line, exit code `0`. `EOF`, `EXIT` and `QUIT` terminate with `0`.

| code | meaning |
| --- | --- |
| `UNKNOWN_CMD` | command token not recognised |
| `NO_ARG` | no command token on the line |
| `BAD_ARG` | malformed `key=value`, unknown key |
| `MISSING_ARG` | required key absent |
| `BAD_TYPE` | integer or coordinate could not be decoded |
| `RANGE` | integer outside the allowed range |
| `BAD_ID` / `DUP_ID` / `NOT_FOUND` | arrow identifier problems |
| `NO_LEVEL` | command needs an initialised level |
| `BAD_CELL` | coordinate outside the grid, or start==goal |
| `OCCUPIED` | target cell holds a wall or another arrow |
| `FULL` | arrow capacity (64) reached |
| `STATE` | command rejected by the current run status |
| `EMPTY` | journal has nothing to undo |

## Commands

- `INIT size=<2..16> start=<x>,<y> goal=<x>,<y>` — reset the board, clear walls,
  arrows, counters and journal. `start == goal` is `BAD_CELL`.
- `WALL x=<x> y=<y>` — toggle a wall; `on=0|1 count=<n>` reply. Walls on start
  or goal are `BAD_CELL`, walls under an arrow are `OCCUPIED`.
- `PLACE id=<id> x=<x> y=<y> dir=<U|D|L|R>` — add a unique arrow; ids are 1..16
  chars from `A-Z a-z 0-9 _ -`.
- `ROTATE id=<id> [steps=<0..999>]` — rotate clockwise, `steps` modulo 4.
- `REMOVE id=<id>` — delete an arrow by identifier; `NOT_FOUND` when absent.
- `STEP [n=<1..999>]` — advance the walker up to `n` ticks (default 1). Each tick
  follows the arrow under the walker; a missing arrow, a wall or leaving the grid
  sets status `STUCK`, arriving at the goal sets `COMPLETE`. `STEP` on a finished
  run is `STATE`.
- `UNDO [n=<1..999>]` — restore the `n` most recent snapshots (clamped to depth).
- `STATE` — `STATE active=0` or the full board summary.
- `EVAL` — score, grade, manhattan lower bound and path efficiency.
- `QUERY [dir=<U|D|L|R|ALL>] [x=] [y=] [sort=<id|x|y|dir>] [limit=<0..64>]` —
  filtered arrow listing.
- `RANK [k=<1..64>]` — top-k arrows by manhattan distance to the goal, id breaks
  ties.
- `STATS` — arrow count, scaled mean distance, median, p90, outlier count and
  direction histogram.
- `EXIT` / `QUIT` / EOF — stop.

## Scoring

`score = max(0, 10000 - 300*arrows - 50*ticks - 25*dist)`;
grade `A >= 9500`, `B >= 8500`, `C >= 7000`, `D >= 5000`, else `E`.
`optimal = manhattan(start, goal)`, `efficiency = min(10000, optimal*10000/ticks)`
(integer floor, `0` when `ticks == 0`).

## Journal

Every mutating command (`INIT`, `WALL`, `PLACE`, `REMOVE`, `ROTATE`, `STEP`) pushes a full
snapshot first and discards it when the operation is rejected. Depth is capped at
64, oldest snapshots fall off first.
