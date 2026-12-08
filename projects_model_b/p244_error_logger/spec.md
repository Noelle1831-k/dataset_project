# Error Logger (Model-B)

Line-oriented deterministic engine. Input is whitespace-separated `COMMAND key=value` tokens; blank lines are ignored; `EXIT` or `QUIT` ends with status 0. All failures print one `ERR <CODE>` line and keep the process alive.

## Commands
- `REGISTER id=... project=... module=... severity=... [occurrences=N] [msg=TEXT]` creates an OPEN error. ID must be unique. Severity in LOW/MEDIUM/HIGH/CRITICAL.
- `UPDATE id=... [severity=...] [occurrences=N] [msg=TEXT]` mutates fields and refreshes the update tick.
- `RESOLVE id=...` transitions OPEN to RESOLVED; resolving twice is `ERR STATE`.
- `FILTER [project=...] [module=...] [severity=...] [status=OPEN|RESOLVED]` prints `MATCH n=N` and score-sorted rows.
- `LEADERBOARD k=N [project=...] [module=...] [severity=...] [status=...]`, top-K by score, tie occurrences descending then id.
- `REPORT` prints integer aggregate statistics.
- `ROLLBACK steps=N` restores the snapshot before N successful mutations; rollback is not itself journaled.
- `INSPECT id=...` prints one record.
- `EXIT` / `QUIT` end.

## Determinism and arithmetic
Ticks start at 0 and advance by one per successful mutation. `age=tick-created_tick`.
`score = min(10000, SEV_POINTS + min(occurrences,50)*50 + min(age,100)*10)` where points are LOW=1000, MEDIUM=2500, HIGH=4500, CRITICAL=7000. All divisions are non-negative integer floors. Median and p90 use nearest-rank integer arithmetic.

## Errors
`ERR SYNTAX`, `ERR UNKNOWN`, `ERR ARG`, `ERR RANGE`, `ERR NOT_FOUND`, `ERR DUPLICATE`, `ERR STATE`, `ERR EMPTY`. Every error exits 0.
