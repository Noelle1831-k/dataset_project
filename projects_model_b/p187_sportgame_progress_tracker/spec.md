# SportGame Progress Tracker (Model B)

Pure stdin/stdout line protocol. Blank lines are ignored. `EXIT` and `QUIT`
terminate with status 0. Every successful command emits one or more canonical
lines; every failure emits exactly one `ERR <CODE>` line and processing
continues.

## Domain

An athlete is registered for exactly one supported sport. A performance
record is uniquely identified by `(athlete, game)` and carries a score
(0..1000) and minutes played (1..600). Mutations are journaled and can be
reverted in reverse order. Reports use non-negative integer arithmetic only.

Sports: `running`, `cycling`, `swimming`, `lifting`.
Identifier grammar: `[A-Za-z0-9_-]+`, 1..16 characters.

## Commands

- `REGISTER athlete=<id> sport=<sport>`
- `LOG athlete=<id> game=<id> score=<int> minutes=<int>`
- `UPDATE athlete=<id> game=<id> score=<int> minutes=<int>`
- `REMOVE athlete=<id> game=<id>`
- `ROLLBACK steps=<int>` (1..100)
- `REPORT athlete=<id>`
- `RANK sport=<sport> [limit=<int>]` (limit 1..20, default 3)

Successful responses:

- `OK REGISTER athlete=<id> sport=<sport>`
- `OK LOG athlete=<id> game=<id> score=<score> minutes=<minutes>`
- `OK UPDATE athlete=<id> game=<id> score=<score> minutes=<minutes> prev_score=<old> prev_minutes=<old>`
- `OK REMOVE athlete=<id> game=<id> score=<score> minutes=<minutes>`
- `OK ROLLBACK steps=<n> applied=<n>`
- `REPORT athlete=<id> sport=<sport> games=<n> total=<sum> mean=<floor mean> median=<lower-middle mean> best=<max> worst=<min> spread=<max-min> consistency=<bps> minutes=<sum> delta=<last-first> outliers=<count>`
- `RANK sport=<sport> count=<ranked athletes>`, followed by
  `RANK pos=<p> athlete=<id> best=<max> total=<sum> games=<n>` lines.

Consistency is `10000 - spread*10`. An outlier is a score with
`score*5 < mean*4` (strictly below 80 percent of the mean). Rank order is
best descending, then total descending, then athlete id ascending.

## Errors

`ERR SYNTAX`, `ERR UNKNOWN_CMD`, `ERR SPORT`, `ERR ID`, `ERR ARG`,
`ERR EXISTS`, `ERR NOT_FOUND`, `ERR EMPTY`.

`ROLLBACK` is all-or-nothing: it succeeds only when enough journal entries
exist. It cannot roll back itself. All error paths return exit code 0.
