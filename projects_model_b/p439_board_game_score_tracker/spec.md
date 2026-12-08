# Board Game Score Tracker — Model B Spec

Deterministic stdin -> stdout line protocol. One command per line, blank lines ignored,
`EXIT` (or EOF) ends the session with exit code 0. Invalid input always prints
`ERR <CODE>` and keeps the session alive.

## State
Player: id (1..999999), name (alnum/_/- , 1..16), game (alnum/_ , 1..12),
score (0..9999), plays (>=0). Scores are integer points; no floats are ever used
on the wire. All averages are reported as integer basis points (bp, 1 point = 10000 bp).

## Commands
- `REGISTER <id> <name> <game>` -> `OK REGISTER id=.. name=.. game=.. score=0 plays=0`
- `UPDATE <id> <delta>` -> `OK UPDATE id=.. score=.. delta=.. plays=.. clamped=0|1 alert=0|1`
  delta in -500..500, score clamped to 0..9999; alert=1 on the first crossing of 1000.
- `REMOVE <id>` -> `OK REMOVE id=.. game=.. score=.. removed=1`
- `ROLLBACK <n>` -> `OK ROLLBACK requested=.. reverted=.. players=..`
  n in 1..100; reverts the newest mutations first, restoring exact prior state.
- `FILTER <game> <min_score>` -> header `OK FILTER game=.. min_score=.. count=..`
  then `ROW id=.. name=.. score=.. plays=..` sorted score desc, name asc, id asc.
- `LEADERBOARD <game> <k>` -> header `OK LEADERBOARD game=.. top=.. count=..`
  then `RANK pos=.. id=.. score=.. plays=..`
- `REPORT <game>` -> `OK REPORT game=.. count=.. total=.. min=.. max=.. mean_bp=.. median_bp=.. p90=.. outliers=..`
  Empty game -> `OK REPORT game=.. count=0` only. p90 uses nearest-rank ceil(0.9*n).
  Outlier = |score - median_value| >= 25.
- `EXIT` -> `BYE`

## Errors
`ERR SYNTAX unknown_command=<tok>`, `ERR ARG field=<name>`, `ERR DUP id=<id>`,
`ERR NOTFOUND id=<id>`, `ERR EMPTY game=<game>`.

## Arithmetic rules
Signed integer division truncates toward zero in every language (sign handled
explicitly). mean_bp = trunc(total*10000 / count); median_bp = trunc(median*10000).
No wall clock, RNG, file I/O or floating point.
