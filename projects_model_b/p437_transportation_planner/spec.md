# Transportation Planner — Model-B cohort specification

Headless `stdin -> stdout` line protocol engine. Every command is a single
line: an upper-case verb followed by `key=value` fields separated by spaces.
Blank lines are ignored. `EXIT`, `QUIT`, or EOF terminates with exit code 0
and never prints an error. Every rejected request prints one `ERR <CODE>`
line and keeps the process healthy (exit code 0).

## Entities

A route is `(id, mode, dist_m, dur_min, cost_cents)`.

| field | range | meaning |
|---|---|---|
| `id` | 1..12 chars, `a-z 0-9 _`, first char a letter | stable key |
| `mode` | `BUS TRAIN CAR WALK BIKE` | transport mode |
| `dist` | 1..1000000 | distance in metres |
| `dur` | 1..100000 | duration in whole minutes |
| `cost` | 0..10000000 | fare in cents |

Efficiency score is integer-only and capped:
`score = min(10000, (dist * 10000) // (dur * 1000 + cost * 10 + 1))`.

## Commands

| command | fields | success output |
|---|---|---|
| `ADD` | `id mode dist dur cost` (all required) | `OK ADD id=<id> total=<n>` |
| `UPDATE` | `id field value`, `field` in `dist dur cost` | `OK UPDATE id=<id> field=<f> value=<v>` |
| `REMOVE` | `id` | `OK REMOVE id=<id> remaining=<n>` |
| `ROLLBACK` | `n` (1..depth) | `OK ROLLBACK restored=<n> depth=<d>` |
| `FILTER` | optional `mode maxcost mindist minscore sort k` | header + rows |
| `RANK` | optional `mode k` (default 5) | header + ranked rows |
| `REPORT` | none | one `REPORT ...` aggregate line |
| `INSPECT` | `id` | one `ROUTE ...` line |
| `EXIT` / `QUIT` | none | no output, stop |

`FILTER` prints `FILTER count=<n>` then one `ROUTE id=.. mode=.. dist=.. dur=..
cost=.. score=..` line per match. `sort` is one of `score dist dur cost id`
(default `score`), with a fixed descending rule for numeric keys, ascending
for `id`, and the tie-break chain `score desc, dist desc, dur asc, id asc`.
`k` (1..1000) truncates the list. `RANK` prints `RANK count=<n>` then
`RANKED rank=<i> id=.. mode=.. score=..` lines, ordering by score desc,
dist desc, dur asc, id asc.

`REPORT` counts routes, sums distance/duration/cost and emits integer
`mean`, `median`, and `p90` scores plus per-mode totals. Median of an even
count is the floor average of the two central scores; `p90` uses index
`((n-1)*90)//100` over ascending scores. Empty registry prints
`REPORT count=0 ...` with zeroed aggregates.

## Errors

`BAD_SYNTAX` (malformed tokens/duplicates/over-long line), `BAD_KEY`
(unexpected field), `BAD_ARG` (missing required field), `BAD_VALUE`
(non-integer or out-of-range value), `UNKNOWN_MODE`, `UNKNOWN_CMD`,
`BAD_SORT`, `DUP_ID`, `NOT_FOUND`, `EMPTY` (rollback/filter on nothing).
