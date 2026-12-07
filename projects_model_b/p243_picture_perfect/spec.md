# Picture Perfect — Model-B CLI Specification

A deterministic, turn-based tile-puzzle simulation. Puzzle pieces ("tiles") own a
fixed picture slot `(row,col)`, four integer edge codes `(top,right,bottom,left)`,
and a quarter-turn rotation. Placing a tile scores how well its rotated edges meet
the edges of already-placed orthogonal neighbours. No graphics, no timers, no RNG.

## Protocol

Pure `stdin` -> `stdout`, one command per line, `key=value` arguments only.
Blank lines are ignored. `EXIT` / `QUIT` (or EOF) terminates with exit code `0`.
Invalid input never aborts the process: it prints `ERR <CODE>` and continues.

Commands are upper-cased automatically; unknown names yield `ERR UNKNOWN_CMD`.

## Grid and pieces

* `id`     integer 1..9999, unique.
* `row,col` integers 0..49, unique slot per tile (`ERR SLOT_TAKEN` otherwise).
* `edges`  four comma-separated integers 0..9, order top,right,bottom,left.
* `rot`    quarter turns 0..3 (default 0).
* `state`  `placed` or `idle` (default `idle`).
* `fit`    integer 0..100, recomputed on every place/rotate; `0` while idle.

A tile's effective edge on side `s` is `edges[(s - rot + 4) % 4]`.

## Fit score

For each of the four sides that has a placed orthogonal neighbour inside the
board: matching effective edge `+25`, mismatching `-15`; missing neighbour `0`.
The raw sum is clamped into `0..100`.

`grade`: `0` when fit < 25, `1` when 25 <= fit < 50, `2` when 50 <= fit < 75,
`3` when fit >= 75 (`perfect` exactly 100).

## Commands

| Command | Arguments |
| --- | --- |
| `REGISTER` | `id= row= col= edges=a,b,c,d` |
| `PLACE` | `id= rot=0..3` |
| `ROTATE` | `id= steps=1..3` (incremental quarter turns) |
| `REMOVE` | `id=` |
| `ROLLBACK` | `k=1..256` (undo the newest `k` place/rotate/remove mutations) |
| `FILTER` | optional `row= col= state= minfit= sort=fit\|id\|slot\|rot order=asc\|desc limit=` |
| `REPORT` | no arguments |

## Output grammar

```
OK REGISTER id=<id> slot=<row>,<col>
OK PLACE id=<id> rot=<r> fit=<f> grade=<g>
OK ROTATE id=<id> rot=<r> fit=<f> grade=<g>
OK REMOVE id=<id>
OK ROLLBACK applied=<n> remaining=<m>
FILTER count=<n>
PIECE id=<id> slot=<r>,<c> rot=<rot> state=<state> fit=<f>
END
REPORT pieces=<n> placed=<p> idle=<i> mean=<m> median=<md> p90=<p9> best=<b> best_id=<bid> perfect=<pc>
```

`FILTER` sorting: `fit` (default) and `rot` sort descending by default, `id` and
`slot` ascending by default; ties break on `id` ascending. `limit=0` means no limit.
`REPORT` aggregates only placed tiles: `mean` uses non-negative floor division,
`median` is the lower-middle order statistic `vals[(n-1)//2]`, `p90` uses
nearest-rank index `(9*n + 9)//10 - 1`, `best_id` is the lowest id among best fits.
With no placed tiles every numeric field is `0`.

## Error codes

`SYNTAX`, `UNKNOWN_CMD`, `MISSING_ARG`, `BAD_ARG`, `DUPLICATE_ID`, `SLOT_TAKEN`,
`UNKNOWN_ID`, `ALREADY_PLACED`, `NOT_PLACED`, `NO_HISTORY`, `ARG_RANGE`.
All errors print `ERR <CODE>` and keep the session alive with exit code `0`.
