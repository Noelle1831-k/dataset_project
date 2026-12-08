# Code Coverage Heatmap (Model B)

Headless stdin/stdout engine. Blank lines are ignored. Commands are case-insensitive.
Coverage is integer basis points: `bps = covered * 10000 // total`.
Heat: CRITICAL `<5000`, LOW `<7000`, MODERATE `<8500`, HIGH otherwise.

## Commands
- `REGISTER <id> <path> <total> <covered>` -> `OK REGISTER <id> <bps> <heat>` (plus `ALERT <id>` when bps is CRITICAL)
- `UPDATE <id> <total> <covered>` -> `OK UPDATE <id> <bps> <heat>`
- `REMOVE <id>` -> `OK REMOVE <id>`
- `ROLLBACK [n]` -> `OK ROLLBACK <reverted> <files>` (default n=1); failed ops are never journaled.
- `FILTER <min_bps> <max_bps>` -> `RESULT <count>` then `<id> <path> <bps> <heat>` sorted bps desc, path asc, id asc.
- `LEADERBOARD <k>` -> `LEADERBOARD <count>` then `<rank> <id> <path> <bps> <heat>`, lowest bps first, path/id tie-break.
- `REPORT` -> one `REPORT files=.. lines=.. covered=.. coverage_bps=.. mean_bps=.. median_bps=.. p90_bps=.. critical=.. low=.. moderate=.. high=..`
- `EXIT` / `QUIT` / EOF terminate with status 0.

IDs: 1-32 alphanumeric `_`/`-`; paths: 1-80 alphanumeric `._/-`.
Totals: 1..1000000; covered: 0..total; rollback n: 1..1000; k: 1..1000.
Errors are one line `ERR <CODE>` where CODE is SYNTAX, CMD, ARG, RANGE, EXISTS,
NOTFOUND, EMPTY, or LIMIT. All errors exit 0 and leave state unchanged.
