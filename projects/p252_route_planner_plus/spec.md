# Route Planner Plus

A stdin/stdout line-protocol planner. Every command is one line. Blank lines are ignored.
`QUIT` or EOF exits with status 0. Invalid input prints `ERR <CODE>` and processing continues.

## Route record

Fields: `id`, `mode`, `origin`, `dest`, `dist` (meters), `minutes`, `cost` (cents), `traffic` (0..100).

Modes: `WALK`, `BIKE`, `BUS`, `CAR` with penalties 0, 15, 40, 80.
Score is integer: `(minutes + minutes*traffic//200)*100 + dist//20 + cost//2 + penalty`.

## Commands

- `ADDROUTE id mode origin dest dist minutes cost traffic`
  Validates all fields, rejects duplicate ids, prints `OK ADD <id> <score>`.
- `UPDROUTE id field value`
  Field is one of MODE, ORIGIN, DEST, DIST, MINUTES, COST, TRAFFIC.
  Prints `OK UPD <id> <old-score> <new-score>`.
- `DELROUTE id` prints `OK DEL <id>`.
- `LIST mode max-score` accepts `*` for all modes; prints id-sorted
  `ROUTE <id> <mode> <origin> <dest> <dist> <minutes> <cost> <traffic> <score>`.
- `RANK mode k` prints top-k by ascending score then ascending id:
  `RANK <position> <id> <score>`.
- `STATS mode` prints `STATS <count> <sum> <mean> <lower-median> <min> <max>`.
  Empty selection prints zeros.
- `UNDO` reverts the latest successful mutation, printing `OK UNDO <label>`.

## Validation

Ids and places are 1..24 characters of letters, digits, `_` or `-`. Dist 1..1000000,
minutes 1..10000, cost 0..1000000, traffic 0..100, score cap 1000000000, k 1..100.
Errors: `CMD`, `SYNTAX`, `ARG`, `MODE`, `RANGE`, `DUP`, `NOTFOUND`, `UNDO_EMPTY`.
All errors exit 0. No floating point is used.
