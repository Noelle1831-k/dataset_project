# Dungeon Mapper (Model B)

A line-oriented, deterministic dungeon layout workbench. All state is in memory.
Every command reads one line from stdin and writes zero or more canonical lines.
Blank lines are ignored, `EXIT` and `QUIT` terminate with status 0. Every rejected
input prints one `ERR` line and leaves state unchanged.

## Entities

A placed tile has an id, kind, integer coordinate, value and risk. Kinds are
`room` (cost 8), `corridor` (cost 4), `trap` (cost 6), `treasure` (cost 12).
The board is `width x height`; coordinates are zero-based. All tiles occupy one
cell. Ids contain 1..12 ASCII letters/digits/underscore and start with a letter.

Score is exact non-negative integer arithmetic:
`score = value * (100 - risk) / 100 + kind_bonus + 4 * links`
with floor division. Bonuses: room 20, corridor 10, trap 0, treasure 30.
Links are undirected, unique, and only allowed between distinct tiles whose
Manhattan distance is at most 3. Removing a tile removes incident links.

Budget is consumed by placement cost and refunded on removal. `REPORT` averages
use non-negative floor division; median is the middle value or floor average of
the two middle values; p90 uses the nearest-rank rule at index
`ceil(9*n/10)-1`, capped at `n-1`.

## Commands

- `INIT width=W height=H budget=B` resets all state and history.
- `PLACE id=ID kind=K x=X y=Y value=V risk=R` adds an in-bounds, unoccupied tile.
- `LINK from=ID to=ID` connects two existing tiles within Manhattan distance 3.
- `REMOVE id=ID` removes a tile and every incident link.
- `QUERY kind=K min_value=A max_risk=B sort=S top=T` filters tiles; sort is
  `score`, `value`, `risk` (descending) or `id` (ascending), with id ascending
  as the final tie-break. `kind=all` is the default.
- `REPORT` prints five deterministic summary lines.
- `ROLLBACK steps=N` restores the state before the last N successful
  mutations. Counts at most the available history; no history is `ERR EMPTY`.
  A rollback is not itself journalled.

All successful mutations (`PLACE`, `LINK`, `REMOVE`) record one snapshot before
changing state. A rollback consumes those snapshots. `INIT` clears them.

## Syntax and defaults

`INIT` needs all three keys. `PLACE` needs all six keys. `LINK` needs both keys.
`REMOVE` needs `id`. `ROLLBACK` accepts only `steps`, default 1.
`QUERY` defaults: `kind=all min_value=0 max_risk=100 sort=score top=10`.
Unknown commands, unknown keys, duplicate keys, missing keys and malformed
integers/ids are errors. Integer ranges: width/height 1..50, budget 1..9999,
value 0..1000, risk 0..100, steps 1..20, top 1..50. No negative values.

## Output grammar

```
OK INIT width=W height=H budget=B
OK PLACE id=ID cost=C score=S
OK LINK from=A to=B links=L
OK REMOVE id=ID freed=C links_removed=R
RESULT count=N shown=K
ID kind=K value=V risk=R score=S links=D
...
REPORT cells=N budget_used=U links=L
REPORT value_total=V risk_avg=R
REPORT score_mean=M score_median=D score_p90=P
REPORT high_risk=H isolated=I
REPORT kind room=X corridor=Y trap=Z treasure=W
OK ROLLBACK steps=A cells=N
```

Errors: `ERR SYNTAX`, `ERR UNKNOWN cmd=C`, `ERR ARG field=F`, `ERR STATE`,
`ERR DUP id=I`, `ERR BOUNDS id=I`, `ERR OCCUPIED x=X y=Y`, `ERR BUDGET
needed=N remaining=R`, `ERR KIND K=K`, `ERR NOT_FOUND id=I`, `ERR RANGE
distance=D`, `ERR LINKED from=A to=B`, `ERR EMPTY`.
