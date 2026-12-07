# Code Review Assistant (Model-B)

A headless line-protocol review ledger. Files are registered, findings are raised, amended or removed, and every successful mutation creates a numbered revision. `ROLLBACK rev=N` restores a prior revision and records the restored state as a new revision.

## Commands
- `REGISTER file=<id> lang=<py|js|cpp|c> loc=<1..1000000>`
- `RAISE issue=<id> file=<id> rule=<A-Z0-9_> severity=<LOW|MEDIUM|HIGH|CRITICAL> line=<1..loc>`
- `AMEND issue=<id> [severity=...] [line=...]` (one or both)
- `REMOVE issue=<id>`
- `ROLLBACK rev=<0..current-1>`
- `FILTER [file=] [lang=] [severity=] [rule=] [minline=] [maxline=] [sort=id|risk|line] [limit=]`
- `REPORT mode=summary|leaderboard|inspect [top=] [issue=]`
- `EXIT` / `QUIT`

Findings are OPEN until removed. Severity weights: LOW=10, MEDIUM=25, HIGH=50, CRITICAL=90. Empty collections are valid and yield zero metrics. Invalid syntax, duplicate keys/ids, missing ids, out-of-range integers and bad revisions print exactly `ERR <CODE>` and keep the process alive with exit code 0. Blank lines are ignored.

Summary: `REPORT files=<n> issues=<n> risk=<n> median=<n> p90=<n> critical=<n> rev=<n>`. Median uses integer floor averaging for even counts; p90 is nearest-rank index `ceil(0.90*n)-1`. Leaderboard ranks files with open findings by risk descending, open count descending, file id ascending. Inspect prints one `ISSUE ...` record.
