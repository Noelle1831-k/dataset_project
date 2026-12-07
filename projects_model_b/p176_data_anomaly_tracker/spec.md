# Data Anomaly Tracker (Model B)

Integer-only stdin/stdout line protocol. Blank lines are ignored. Every invalid
line prints one `ERR CODE` line and processing continues; every exit is status 0.

## Commands
- `REGISTER id=<name> metric=<name> baseline=<int> threshold=<int> [mode=BOTH|HIGH|LOW]`
- `SAMPLE id=<name> value=<int>`
- `UPDATE id=<name> [metric=<name>] [baseline=<int>] [threshold=<int>] [mode=<mode>]`
- `REMOVE id=<name>`
- `FILTER [metric=<name>] [status=ALERT|NORMAL] [min_score=<0..10000>] [sort=score|id|samples|alerts] [limit=<1..100>]`
- `REPORT id=<name>`
- `ROLLBACK steps=<1..depth>`
- `EXIT` (or EOF)

## Semantics
Anomaly deviation depends on mode: BOTH uses absolute difference, HIGH uses
`value-baseline`, LOW uses `baseline-value`, with negative deviations clamped to
zero. `score = min(10000, deviation*10000//threshold)`. A reading is ALERT when
score is 10000. Scores and means use non-negative integer floor division.
Reports use the integer mean and lower integer median. FILTER sorts descending
for score/samples/alerts, ascending for id, with id ascending as the tie-break.
Each mutating command records a post-state snapshot. ROLLBACK removes the last
`steps` transactions and restores the prior snapshot.

## Errors
`ERR SYNTAX`, `ERR BAD_ARG`, `ERR UNKNOWN_CMD`, `ERR DUPLICATE`,
`ERR NOT_FOUND`, `ERR EMPTY`.
