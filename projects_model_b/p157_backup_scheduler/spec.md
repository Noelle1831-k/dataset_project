# Backup Scheduler (Model-B) — line protocol

stdin -> stdout, one command per line, blank lines ignored, `EXIT`/`QUIT`/EOF stop with code 0.
Every invalid input prints exactly one `ERR <CODE>` line and the process keeps running (exit code 0).

## Grammar
`CMD key=value key=value ...` — keys are unique; unknown or duplicated keys are syntax errors.

## Commands
- `REGISTER id=<id> src=<path> dest=<dest> freq=daily|weekly|monthly size=<0..1000000> priority=<0..100>`
  -> `OK REGISTERED id=<id> total=<n>`
- `UPDATE id=<id> field=priority|size|freq|dest value=<v>` -> `OK UPDATED id=<id> field=<f> value=<v>`
- `REMOVE id=<id>` -> `OK REMOVED id=<id> total=<n>`
- `RUN id=<id> result=ok|fail bytes=<0..1000000000>`
  -> `OK RAN id=<id> result=<r> status=<s> runs=<r> failures=<f> bytes=<b>`
- `ROLLBACK steps=<1..100>` -> `OK ROLLBACK steps=<s> restored=<n>`
- `FILTER [freq=] [dest=] [status=] [min_size=] [max_size=]`
  -> `FILTER count=<n>` then one `JOB ...` line per match, ordered by id ascending
- `LEADERBOARD top=<1..50>` -> `LEADERBOARD top=<k>` then `RANK n=<i> id=<id> score=<s>`
- `REPORT` -> `REPORT jobs=<n>`, `STATUS READY=a DEGRADED=b SUSPENDED=c`, `BYTES total=<t>`,
  `SIZE mean= median= p95= outliers=`, `JOURNAL depth=<d> last=<op>`
- `INSPECT id=<id>` -> one `INSPECT ...` detail line

## Semantics
- A run with `result=fail` increments the failure streak: 1..2 -> `DEGRADED`, >=3 -> `SUSPENDED`.
  A successful run adds bytes, resets failures to 0 and status to `READY`.
- Every mutation records a pre-image snapshot in the journal; `ROLLBACK` replays it backwards.
- Load score = `(size * freq_weight) // 10 + priority * 100`, weights daily=30 weekly=20 monthly=10.
- Leaderboard order: score desc, priority desc, id asc.

## Metrics (integer only)
`mean = total // n`; median = middle value, even size -> `(a+b)//2`; `p95` index `((n-1)*95)//100`
of the ascending list; an outlier is a size strictly greater than `2*median`.

## Error codes
`SYNTAX ARG_COUNT BAD_ID BAD_INT BAD_SIZE BAD_PRIORITY BAD_FREQ BAD_STATUS BAD_FIELD BAD_RESULT BAD_BYTES BAD_STEPS BAD_TOP DUP_ID NOT_FOUND NO_HISTORY UNKNOWN_CMD EMPTY`
