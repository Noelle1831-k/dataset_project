# ScheduleSmart Model-B Specification

Input is a line protocol on stdin. Blank lines are ignored. `EXIT` and `QUIT`
stop with status 0. Every other malformed or failed command prints one or more
`ERR <CODE>` lines and processing continues. Integers are non-negative and
arithmetic is exact integer arithmetic.

## Entities
A task has `id`, `name`, `duration` minutes, `priority` 0..100, and `deadline`
day. IDs are 1..16 characters from `[A-Za-z0-9_-]`; names are 1..32 characters
without whitespace. Durations are 1..100000 minutes. Deadlines are 0..1000000.

## Commands
- `REGISTER id=<id> name=<name> duration=<n> priority=<n> deadline=<n>` adds a
  unique task and replies `OK REGISTER id=<id>`.
- `UPDATE id=<id> [name=..] [duration=..] [priority=..] [deadline=..]` changes
  at least one field and replies `OK UPDATE id=<id>`.
- `REMOVE id=<id>` deletes a task and replies `OK REMOVE id=<id>`.
- `ROLLBACK steps=<n>` restores the snapshot `n` mutations ago and replies
  `OK ROLLBACK steps=<n> restored=<count>`.
- `SCHEDULE start=<day> days=<n> capacity=<minutes>` greedily places tasks by
  priority descending, deadline ascending, duration ascending, id ascending.
  A task is placed on the earliest day no earlier than `start`, before its
  deadline, and with enough remaining capacity. Output one
  `PLAN day=<day> used=<minutes> tasks=<comma-list>` per used day, then
  `SUMMARY scheduled=<n> unscheduled=<n> days_used=<n> utilization=<basis-points>`.
- `FILTER [min_priority=<n>] [max_deadline=<n>] [sort=priority|deadline|duration|id] [limit=<n>]`
  scans tasks using inclusive bounds. Sorting is deterministic with id as the
  final tie-break. Output `ROW ...` lines and `COUNT n=<n>`.
- `REPORT` outputs a single integer statistics line. The median of an even
  count is the floor of the two middle values' average.
- `INSPECT id=<id>` outputs the task as `TASK id=.. name=.. duration=.. priority=.. deadline=..`.

## Error codes
`BAD_ARG` invalid syntax, key, type, range or duplicate; `EXISTS` duplicate id;
`NOT_FOUND` unknown id; `BAD_CMD` unknown command; `EMPTY` unusable rollback
history. Errors never terminate the process.
