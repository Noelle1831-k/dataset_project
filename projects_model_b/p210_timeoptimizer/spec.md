# TimeOptimizer (Model B)

## Protocol
Whitespace-separated `COMMAND key=value ...` lines on stdin. Blank lines are ignored.
`EXIT` and `QUIT` terminate with status 0. Invalid requests print one `ERR <CODE>` line
and never abort the process.

## Commands
- `ADD id=<id> dur=<1..480> prio=<1..5> due=<0..100000> [deps=<csv|->] [done=<0|1>]`
- `UPDATE id=<id> [dur=] [prio=] [due=] [deps=] [done=]` (at least one field)
- `REMOVE id=<id>` (dependants are detached and reported)
- `SCHEDULE` (dependency-aware greedy plan over pending tasks)
- `FILTER [status=pending|done] [min_prio=<1..5>] [max_due=<int>] [sort=id|prio|due|dur] [limit=<int>]`
- `REPORT` (integer-only duration statistics, lateness, and version)
- `ROLLBACK version=<0..current>` (restores snapshot; appends a new rollback version)

## Planning rule
Pending tasks become ready when dependencies are absent, done, or already in the plan.
Ready tasks are chosen by priority descending, due ascending, duration ascending, id ascending.
Makespan is the cumulative duration. A task is late when finish > due; total lateness sums
the positive finish-due values. FILTER sort order is `id` ascending, `prio` descending then
due/id, `due` ascending then prio/id, and `dur` ascending then prio/id.

## Errors
`ERR SYNTAX`, `ERR COMMAND`, `ERR ARG`, `ERR NOT_FOUND`, `ERR CONFLICT`, `ERR CYCLE`,
`ERR LIMIT`. All invalid input exits 0.
