# ScheduleSync Model-B Specification

ScheduleSync is a strict stdin/stdout line-protocol schedule engine. Lines are
whitespace-separated; arguments use unique `key=value` pairs. Blank lines are
ignored. Every invalid operation prints exactly one `ERR <CODE>` line and the
process continues with exit status 0. `EXIT`, `QUIT`, or EOF terminate cleanly.

## State

A task has `id`, `title`, `priority` (1..5), `start` minute (0..1439),
`duration` minutes (1..480), and status (`PLANNED`, `DONE`, `SKIPPED`).
A registry revision starts at 0 and increments on each successful mutation.
`PLANNED` tasks may not overlap in half-open intervals. All arithmetic uses
integers; percentages are basis points in 0..10000 with floor division.

## Commands

- `REGISTER id=<id> title=<title> priority=<n> start=<n> duration=<n>`
  prints `OK REGISTER id=<id> rev=<n> count=<n>`.
- `UPDATE id=<id> [title=] [priority=] [start=] [duration=] [status=]`
  requires at least one modifier and prints `OK UPDATE id=<id> rev=<n> count=<n>`.
  Scheduling fields require the resulting status to be `PLANNED`.
- `REMOVE id=<id>` prints `OK REMOVE id=<id> rev=<n> count=<n>`.
- `ROLLBACK [steps=<n>]` restores the state before the last `n` mutations
  (default 1) and prints `OK ROLLBACK steps=<n> rev=<n> count=<n>`.
- `FILTER [status=] [priority=] [min_priority=] [max_priority=] [from=]
  [to=] [sort=start|priority|id] [limit=<n>]` prints `RESULT count=<n>`,
  one canonical `TASK ...` line per match, then `END count=<n>`.
- `REPORT [from=] [to=]` filters by start window and prints one
  `REPORT count=... planned=... done=... skipped=... minutes=...
  avg_priority_bps=... median_duration=... p90_duration=...
  completion_bps=... load_bps=...` line.
- `EXIT` or `QUIT` exits 0.

## Errors

`SYNTAX`, `UNKNOWN_CMD`, `ARG`, `FORMAT`, `RANGE`, `EXISTS`, `NOT_FOUND`,
`CONFLICT`, `STATE`, `EMPTY`. Numeric fields accept ASCII decimal digits only.
