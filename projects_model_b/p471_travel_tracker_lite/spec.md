# Travel Tracker Lite — line protocol

Reads whitespace-separated `COMMAND key=value ...` lines from stdin, writes canonical
lines to stdout. Blank lines are ignored; `EXIT` and `QUIT` stop with code 0. Any decode,
domain or state failure prints `ERR <CODE>` and keeps the session alive (exit 0).

## Commands
- `REGISTER id=<3..12 alnum/_/-> dest=<1..20 alnum/_/-> days=<1..45> budget=<0..60000> mode=<PAST|PLANNED>`
  -> `OK REGISTER id=<id> mode=<mode> score=<0..10000>`
- `UPDATE id=<id> days=<1..45> budget=<0..60000>` (PLANNED trips only)
  -> `OK UPDATE id=<id> days=<d> budget=<b> score=<s>`
- `REMOVE id=<id>` (PLANNED trips only) -> `OK REMOVE id=<id> removed=<1>`
- `ROLLBACK n=<1..available>` -> `OK ROLLBACK n=<n> left=<journal size>`
- `FILTER [mode=..] [min_days=..] [max_days=..] [min_score=..] [sort=id|days|budget|score] [order=asc|desc] [limit=<1..100>]`
  -> `RESULT count=<k>` then `ROW id=.. dest=.. days=.. budget=.. mode=.. score=..`
- `LEADERBOARD [top=<1..100>]` -> `BOARD count=<k>` then `RANK pos=<i> id=.. score=..`
- `REPORT` -> `REPORT count=.. planned=.. past=.. days_total=.. budget_total=.. score_mean=.. score_median=.. score_p90=.. score_max=.. score_min=..`

## Arithmetic
`score = min(10000, (budget // days) * 25)`, integer floor only. Sorting is multi-key:
primary key chosen by `sort`, ties always broken by `id` ascending. Journal keeps the last
64 successful mutations and rollback restores prior snapshots in reverse order.

## Error codes
`CMD`, `SYNTAX`, `ARG`, `TYPE`, `RANGE`, `DUP`, `NOTFOUND`, `POLICY`, `EMPTY`.
