# TimePlan (Model B CLI)

Deterministic stdin -> stdout schedule planner. All numbers are integers.

## Entity
A task has `id`, `title`, `priority` (1..5), `est` minutes (1..1440),
`deadline` day (0..3650), `spent`, `start`, `len`.
Derived status: `done` when spent >= est; `planned` when len > 0; else `open`.
A slot occupies `[start, start+len)` and must end by `(deadline+1)*1440`.

## Commands
- `REGISTER id title priority est deadline` - create a unique task.
- `UPDATE id <field>=<value>` - one of title/priority/est/deadline.
- `PLAN id start len` - assign a non-overlapping slot, len <= remaining.
- `LOG id minutes` - add progress, capped by remaining.
- `REMOVE id` - delete a task and release its slot.
- `FILTER [status] [priority] [sort] [order] [top]` - query and rank.
- `ROLLBACK n` - restore the state before the last n mutations.
- `REPORT` - aggregate counts, totals, mean, median, utilization bp, top task.
- `EXIT` / `QUIT` / EOF end with exit code 0.

Errors print `ERR SYNTAX|ARG|CMD|DUP|NOTFOUND|CONFLICT|RANGE` and never change
state or the exit code. Blank lines are ignored. Output ordering is canonical.
