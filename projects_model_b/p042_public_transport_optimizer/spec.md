# Public Transport Optimizer (Model B)

Line protocol: one command per line, blank lines ignored, `EXIT`/`QUIT` end with status 0.
Errors print a single `ERR <CODE>` line and never terminate the process.

## Commands
- `REGISTER id=<id> mode=<BUS|METRO|TRAM|RAIL> distance=<1..1000> minutes=<1..1440> fare=<0..100000> transfers=<0..10> comfort=<0..100>`
- `UPDATE id=<id> [mode=...] [distance=...] [minutes=...] [fare=...] [transfers=...] [comfort=...]` (at least one attribute)
- `REMOVE id=<id>`
- `ROLLBACK n=<1..history>` restores the state before the last N successful mutations.
- `FILTER mode=<mode|ALL> max_minutes=<n> max_fare=<n> max_transfers=<n> [sort=<score|time|fare|id>]`
- `RANK mode=<mode|ALL> k=<1..50>`
- `REPORT`

Success formats:
`OK REGISTER <id> score=<s>`, `OK UPDATE <id> score=<s>`, `OK REMOVE <id>`,
`OK ROLLBACK <n> routes=<count>`, `FILTER count=<n> ids=<csv|->`,
`RANK count=<n> ids=<id:score,...>`,
`REPORT routes=<n> mean_fare=<n> median_fare=<n> p90_minutes=<n> best=<id> best_score=<s> ops=<n>`.
Error codes: `ERR SYNTAX`, `ERR ARG`, `ERR TYPE`, `ERR RANGE`, `ERR EXISTS`, `ERR NOT_FOUND`, `ERR EMPTY`, `ERR NO_HISTORY`.

Scoring (integer only): `10000 - distance*6 - minutes*4 - fare//8 - transfers*250 + comfort*20`, clamped to `0..20000`.
Sorting is deterministic; FILTER score order is score desc, minutes asc, fare asc, id asc. RANK uses the same order.
