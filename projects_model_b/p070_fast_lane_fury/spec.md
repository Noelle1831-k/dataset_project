# Fast Lane Fury — deterministic racing strategy CLI

## Protocol
The program reads UTF-8 lines from stdin and writes result lines to stdout. Blank
lines are ignored. Every command is one line of whitespace-separated `key=value`
pairs after the command word. Unknown commands, malformed pairs, duplicate keys,
unexpected keys, and missing keys print `ERR SYNTAX`. Values that are not strict
unsigned decimals, or that fall outside the stated range, print `ERR BAD_ARG`.
All errors use exit status 0 and leave state unchanged. `EXIT` or `QUIT` ends the
loop; end-of-file is a clean exit.

## Entities
A racer has an uppercase ASCII identifier (1–24 alphanumerics or `_`), a car model
(`APEX`, `VORTEX`, `NOVA`, `PHANTOM`), speed (80–400), grip (0–100), number of
runs, total points, and the best (smallest) recorded lap time. `best=0` means no
run has been completed. Status derives only from total points: `ACE` at 1000+,
`PRO` at 400+, otherwise `ROOKIE`.

## Commands
### REGISTER id=<id> car=<model> speed=<int> grip=<int>
Creates a racer. A duplicate identifier returns `ERR DUP_ID`.

### RUN id=<id> laps=<int 1..60> boost=<int 0..40>
Records one race. Integer arithmetic is exact and non-negative:
`score = ((speed*5 + grip*3 + boost*2) * laps) // 10`
`lap = 100000 // (speed + grip + boost)`
The racer accumulates score, increments runs, and keeps the minimum lap. Output:
`OK RUN id=<id> score=<n> lap=<n> points=<n> status=<STATUS>`.

### RETIRE id=<id>
Removes a racer from the active garage. Missing identifiers return
`ERR NOT_FOUND`.

### FILTER [min_speed=<0..400>] [car=<model>] [top=<1..100>] [sort=<key>]
Selects active racers, applies inclusive minimum speed and exact car matching,
then sorts. `points`, `speed`, and `grip` sort descending; `best` sorts ascending
with unraced entries last; `id` sorts ascending. Every ordering breaks ties by
ascending identifier, and `sort` defaults to `points`. `top` defaults to all.
Rows are followed by `END count=<n>`.

### REPORT
Prints racer count, cumulative runs and points, `MEAN_X10` (mean points times ten,
floored), lower median, nearest-rank p90, outlier count (points strictly above
twice the mean), and the leading identifier (`none` when empty). The report always
ends with `END`.

### ROLLBACK [steps=<1..100>]
Restores the garage to the state immediately before the selected number of most
recent mutations. `steps` defaults to 1. `ERR NO_HISTORY` is printed when fewer
snapshots exist. Successful output is `OK ROLLBACK steps=<n> rev=<revision>`.

## Statistics
Values are sorted ascending before computing the lower median at index
`(n-1)//2` and the p90 nearest-rank index `((9*n+9)//10)-1`. An outlier satisfies
`points*n > 2*total`. All divisions are floor divisions on non-negative integers.
