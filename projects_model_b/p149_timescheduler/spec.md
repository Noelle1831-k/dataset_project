# TimeScheduler Model-B Specification

The engine reads a line protocol from stdin and writes canonical lines to stdout.
Blank lines are ignored. `EXIT` and `QUIT` stop the process with status 0.

## Commands

- `REGISTER <id> <title> <priority:0..100> <duration:1..1440>`
- `UPDATE <id> <field> <value>` where field is `title|priority|duration|status`
- `SCHEDULE <id> <start:0..1439>`; the interval `[start,start+duration)` must fit in 1440 minutes and must not overlap another scheduled interval.
- `REMOVE <id>`
- `ROLLBACK <count:1..100>`; restores the state before the last `count` successful mutations.
- `FILTER [status=X] [priority<>=X] [scheduled=yes|no] [sort=id|title|priority|duration|start] [order=asc|desc] [limit=1..100]`
- `LEADERBOARD <count:1..50>`
- `INSPECT <id>`
- `REPORT` (statistical rollup)
- `EXIT` / `QUIT`

Task output is `id=<id> title=<title> priority=<n> duration=<n> status=<PENDING|ACTIVE|DONE> start=<minute|none>`.
Filter output is one task line per selected task. Leaderboard lines are
`rank=<n> id=<id> priority=<n> duration=<n>`. Report output is one line with
integer fields `total pending active done scheduled sched_minutes completion_bp
median_priority mean_priority p90_priority mean_duration utilization_bp`.

All arithmetic is non-negative integer arithmetic. Invalid syntax, ranges,
lookups, duplicates, schedule conflicts, and unavailable history print
`ERR <CODE>` and do not alter state. Codes include `SYNTAX`, `RANGE`, `FIELD`,
`DUPLICATE`, `NOT_FOUND`, `CONFLICT`, `STATE`, `NO_HISTORY`, and `UNKNOWN_CMD`.
