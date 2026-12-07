# Project Planner Lite

A pure stdin/stdout, deterministic project-planning engine. Blank lines are
ignored. Every error prints one `ERR <CODE>` line and the process continues
with exit code 0. `QUIT` or end-of-input exits cleanly.

## State

The planner owns a current day (non-negative integer) and at most 128 tasks.
A task is `(id, deadline, priority, effort, progress, done_day)`. Ids are
positive and unique. Deadline is non-negative, priority is 1..5, effort is
1..1000000, and progress is 0..effort. `done_day` is -1 until the task is
complete. Derived status is `DONE` when complete, `OVERDUE` when the deadline
is earlier than the current day, otherwise `OPEN`.

All arithmetic is exact integer arithmetic. The report percentages and score
use non-negative floor division.

## Commands

- `INIT <today>` resets all state and history; `today` is 0..1000000.
- `ADD <id> <deadline> <priority> <effort>` creates a task at progress 0.
- `LOG <id> <units>` adds positive work units, capped at effort. Reaching
  effort completes the task on the current day. Logging on a done task errors.
- `DEL <id>` permanently removes an existing task.
- `DAY <delta>` advances the current day by 1..1000000.
- `UNDO` restores the complete state before the most recent successful ADD,
  LOG, DEL, or DAY. It reports `ERR NO_UNDO` when no snapshot remains.
- `REPORT all|open|done|overdue|stats` prints a report.
- `REPORT due <deadline>` lists unfinished tasks due by that day.
- `REPORT task <id>` prints one task.
- `REPORT top <k>` prints up to k unfinished tasks in ranking order.

Successful commands acknowledge with `OK INIT <day>`, `OK ADD <id>`,
`OK LOG <id> <progress> <status>`, `OK DEL <id>`, `OK DAY <day>`, or
`OK UNDO <day>`. Task lines have the form:

`TASK <id> <deadline> <priority> <effort> <progress> <done_day> <status>`

Lists begin with `LIST <count>`. Ranking lines begin with
`RANK <position> <id> <priority> <deadline> <effort> <progress> <status>`, after
a `TOP <count>` header. Stats print exactly:

`STATS <tasks> <open> <done> <overdue> <effort_sum> <progress_sum> <completion_bp> <median_effort> <score>`

`completion_bp` is `sum(progress)*10000/sum(effort)` floored (0 for no tasks).
`median_effort` is the lower-middle effort for odd counts and the floored mean
of the two middle efforts for even counts (0 for no tasks). Score is
`500*done + 300*on_time + 10*sum(priority of all tasks) - 200*overdue`, where
on-time means completed by its deadline.

Ordering is deterministic: `all` and `done` by id; active lists by deadline,
priority descending, then id; `top` by priority descending, deadline, then id.
