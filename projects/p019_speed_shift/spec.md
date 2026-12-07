# Speed Shift — Deterministic Racing Engine (CLI)

Pure line protocol on stdin; one response block per command on stdout. Blank
lines are ignored. `QUIT` or EOF terminates with exit code 0. Every invalid
command prints a single `ERR <CODE>` line and keeps the engine alive.

## Commands

| Command | Form | Meaning |
| --- | --- | --- |
| CAR | `CAR <id> <top> <accel> <handling>` | register a car (top 30..400, accel 1..100, handling 1..100) |
| TRACK | `TRACK <id> <length> <corners>` | register a track (length 100..20000 m, corners 0..60) |
| RUN | `RUN <car> <track> <g1>..<gn>` | simulate a race with 1..16 gears, each 1..6 |
| UNDO | `UNDO` | revert the most recent CAR / TRACK / RUN |
| TOP | `TOP <k>` | best k races, score desc, time asc, race id asc |
| LIST | `LIST <track> [min_score]` | races on a track, time asc, race id asc |
| STATS | `STATS` | aggregate statistics over all completed races |
| STATE | `STATE` | full garage / track / race counters dump |

IDs are 1..16 ASCII alphanumerics or `_`. Race ids are `R1`, `R2`, ... in
creation order. Undo restores the pre-mutation counters as well, so a reverted
race number is handed out again by the next RUN.

## Physics (exact integers, no floating point)

For a run of `n` gears the track is split into `n` segments: the first
`length % n` segments are one metre longer than the rest. Speed starts at
`top // 6`; each segment moves toward `top * gear // 6` by `accel` percent of
the gap (or brakes by `handling` percent when the gear target is lower), then
is capped at `top * (55 + handling) // 155` on curve segments. A segment is a
curve when `corners > 0` and `(i * 5 + corners * 3) % 11 < 4`. Curve segments
add a `corners` percent time penalty. Segment time is
`seg_len * 1000 // speed` (milliseconds, integer floor).

`par = length * 1000 // (top * 60 // 100)`. With
`ratio = time * 10000 // par`, the score is
`base + bonus - shifts * 2`, where `base` is 100000 when `ratio <= 10000`
else `max(0, 100000 - (ratio - 10000) * 15)`, `bonus` is
`(top * max_gear // 6) * handling // 100`, and `shifts` counts gear changes.
Wear added per race is `shifts * 3 + corners * 2`.

## Error codes

`ERR UNKNOWN`, `ERR BAD_ARG`, `ERR BAD_ID`, `ERR BAD_GEAR`, `ERR DUP_CAR`,
`ERR DUP_TRACK`, `ERR NO_CAR`, `ERR NO_TRACK`, `ERR CAPACITY`,
`ERR EMPTY_HISTORY`, `ERR EXTRA_ARGS`, `ERR NO_ARGS`.
