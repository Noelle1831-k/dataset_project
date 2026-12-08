# TransportTracker — Model-B Line Protocol Spec

Headless stdin -> stdout engine. One command per line, whitespace separated.
Blank lines are ignored. `EOF`, `EXIT` and `QUIT` stop the loop with exit code 0.
Every error prints one `ERR <CODE>` line and the session continues (exit stays 0).

## Domain record

A vehicle is `id, mode, route, capacity, stop_index, delay_sec, passengers`.

- `id`      : 1..24 chars, ASCII alnum plus `-` and `_`
- `mode`    : `bus` | `train` | `taxi`
- `route`   : 1..16 chars, same alphabet as `id`
- `capacity`: 1..200
- `stop_index`: 0..999
- `delay_sec`: -600..3600
- `passengers`: 0..capacity

Derived status: `FULL` if `passengers >= capacity`, else `DELAYED` if
`delay_sec > 300`, else `IDLE` if `passengers == 0`, else `ACTIVE`.

Reliability score, integer basis points:
`score = 10000 - load_penalty - delay_penalty` clamped at 0, where
`load_penalty = (passengers * 10000 / capacity) / 4` (floor division) and
`delay_penalty = min(4000, max(0, delay_sec) * 4)`.

## Commands

- `REGISTER <id> <mode> <route> <capacity>` -> `OK REGISTER <id>`; duplicate id `ERR EXISTS`.
- `UPDATE <id> <stop_index> <delay_sec> <passengers>` -> `OK UPDATE <id> <status> <score>`;
  unknown id `ERR NOTFOUND`; bad numbers `ERR BADARG`; `passengers > capacity` `ERR BADARG`.
- `REMOVE <id>` -> `OK REMOVE <id>`; unknown id `ERR NOTFOUND`.
- `ROLLBACK <n>` (n >= 1) -> `OK ROLLBACK <n> <remaining>`; `n` beyond journal `ERR RANGE`;
  journal empty `ERR EMPTY`.
- `FILTER <k>=<v> ...` one to three distinct keys from
  `mode,status,route,min_score,max_score` -> `MATCH <n>` then
  `id mode route status score` lines sorted by id.
- `LEADERBOARD <k>` -> `RANK <pos> <id> <mode> <score>` ordered by score desc,
  delay_sec asc, id asc. `k` outside 1..200 `ERR BADARG`; empty registry `ERR EMPTY`.
- `REPORT` -> `ERR EMPTY` when no vehicles, else:
  `COUNT`, `MODE bus|train|taxi`, `TOTAL_PASSENGERS`, `AVG_DELAY`,
  `MEDIAN_DELAY_X2` (twice the median, integer), `MAX_DELAY`, `MIN_DELAY`, `AVG_SCORE`.
  `AVG_*` use truncation toward zero with sign handled explicitly.

## Error codes

`ERR SYNTAX` (unknown command, arity, malformed key/value),
`ERR BADARG` (non-integer or out-of-range value, unknown mode),
`ERR NOTFOUND`, `ERR EXISTS`, `ERR EMPTY`, `ERR RANGE`.

## Journal

Each successful `REGISTER`, `UPDATE`, `REMOVE` pushes a snapshot of the previous
state (or `absent`). `ROLLBACK n` pops up to `n` entries newest-first and restores
each snapshot, so a chain of rollbacks is fully deterministic.
