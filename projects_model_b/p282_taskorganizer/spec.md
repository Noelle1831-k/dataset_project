# TaskOrganizer Model-B Spec

Input is a whitespace-separated `COMMAND key=value ...` line protocol. Blank lines are ignored.
`EXIT`, `QUIT`, or EOF stops with status 0. Unknown syntax prints `ERR SYNTAX`; domain failures
print `ERR <CODE>` and processing continues. Every successful state mutation is snapshotted.

## Fields
- `id`: `[A-Za-z0-9_-]{1,16}`, unique.
- `pri`: integer 1..5 (1 is highest priority).
- `start`: integer 0..1000 (minutes from schedule origin).
- `dur`: integer 1..500; interval is `[start,start+dur)`.
- `done`: 0 or 1; pending tasks must not overlap other pending tasks.

Score is integer `(6-pri)*120 + (1000-start)//10 + (500-dur)//5`.

## Commands
- `REGISTER id=.. pri=.. start=.. dur=.. [done=0|1]`
- `UPDATE id=.. (pri|start|dur|done)=.. [...]`
- `REMOVE id=..`
- `ROLLBACK steps=1..100` restores the snapshot that many mutations back.
- `FILTER [status=pending|done] [pri_min=..] [pri_max=..] [start_from=..] [start_to=..] [sort=score|start|pri|id] [limit=1..20]`
- `LEADERBOARD [limit=1..20]` ranks pending tasks by score desc, start asc, id asc.
- `REPORT` prints count, status totals, duration, average/lower-median/p90 score, earliest/latest.

Filter output starts with `RESULT count=N`, then `TASK id=... pri=... start=... dur=... done=... score=...`.
Leaderboard starts with `LEADERBOARD count=N`, then `RANK n=... id=... score=...`.
