# SportsShotTracker

Line protocol over stdin/stdout. Blank lines are ignored. `QUIT` or EOF exits 0.
Every rejected line prints exactly `ERR <CODE>` and processing continues.

## Commands
- `ADD <id> <player> <type> <distance> <made>` -> `OK ADD <id>`
- `UPDATE <id> <player> <type> <distance> <made>` -> `OK UPDATE <id>`
- `DEL <id>` -> `OK DEL <id>`
- `UNDO` -> `UNDO <KIND> <id>` where KIND is ADD, UPDATE, or DEL
- `LIST <player|*> <all|made|missed>` -> sorted `SHOT` lines then `TOTAL <n>`
- `RANK <accuracy|points|volume> <topN>` -> ranked player lines then `RANK_END <n>`
- `STATS [player|*]` -> aggregate line, four zone lines, and `HOT <zone|NONE>`

Names are 1..32 ASCII letters, digits, `_`, `-`, or `.`. Types are `2PT`, `3PT`,
`FT`. Distance is an integer 0..99. Made is 0 or 1. TopN is 1..50.

Shot order is sequence order assigned on first ADD. Every successful mutation
can be undone once, newest first. LIST sorts by distance ascending then id
ascending. RANK includes players with at least 3 attempts and sorts by the
selected metric, then by accuracy, attempts, and player name as deterministic
tie breakers. Accuracy is floor(made * 10000 / attempts). Average distance is
floor(sum(distance) * 100 / attempts). Zones: PAINT 0..3, MID 4..15,
LONG 16..23, DEEP 24..99. HOT picks most made shots, then attempts, then zone
order. Streak is the longest run of made shots in sequence order.

## Errors
`BAD_CMD`, `BAD_ARG`, `DUP_ID`, `NOT_FOUND`, `NO_HISTORY`, `FULL`.
