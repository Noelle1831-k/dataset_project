# ScheduleFlex — Model-B CLI contract

Input is a whitespace-separated line protocol. Every argument is `key=value`.
Blank lines are ignored. `EXIT`, `QUIT`, or EOF stops the engine with code 0.
All successful and failed commands also exit 0. Unknown or malformed input
prints exactly one `ERR <CODE>` line and leaves state untouched.

## Domain
Tasks live on a 10,080-minute weekly horizon. A default availability window is
`[0, 10080)`. Durations are 1..480, priorities 0..100, deadlines 0..10080.
Scheduled intervals are half-open `[start, start+duration)` and may not overlap
or extend outside the availability window. A scheduled task must finish by its
deadline. Identifiers match `[a-z][a-z0-9_]{0,15}`.

## Commands
- `REGISTER id= name= prio= dur= deadline=` — add a task.
- `UPDATE id= field= name|prio|dur|deadline value=` — atomic field update.
- `REMOVE id=` — delete a task.
- `WINDOW begin= end=` — set availability, rejecting schedules it would break.
- `SCHEDULE id= start=` — place an unscheduled task.
- `ROLLBACK steps=` — restore snapshots; default 1.
- `FILTER [field=prio|dur|deadline|start] [op=lt|lte|eq|gte|gt] [value=]
  [status=ALL|SCHEDULED|UNSCHEDULED] [sort=id|prio|dur|deadline|start]
  [order=asc|desc] [limit=]` — emit canonical `TASK` lines, or `NONE`.
- `REPORT` — one integer statistics line.
- `EXIT` / `QUIT` — stop.

Errors: `ERR SYNTAX`, `ERR UNKNOWN`, `ERR RANGE`, `ERR DUPLICATE`,
`ERR NOT_FOUND`, `ERR STATE`, `ERR CONFLICT`, `ERR EMPTY`.

## Formatting
`TASK id=<id> name=<name> prio=<n> dur=<n> deadline=<n> status=<S|U>
start=<n|-1> end=<n|-1>`

`REPORT count=<n> scheduled=<n> unscheduled=<n> prio_mean_bp=<n>
dur_mean=<n> median_prio=<n> p90_prio=<n> planned=<n> util_bp=<n>`

Statistics use non-negative integer floor division. A mean in basis points is
`sum * 10000 // count`; utilization is `planned * 10000 // window_length`.
The p90 value uses nearest-rank with index `ceil(0.9*n)-1`.
