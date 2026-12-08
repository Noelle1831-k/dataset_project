# TimeWise Model-B CLI

Input is a line protocol on stdin. Blank lines are ignored. Verbs are case-insensitive.
All arithmetic is non-negative integer arithmetic. Every invalid command prints one
`ERR <CODE>` line and leaves state unchanged. `EXIT`, `QUIT`, and EOF terminate with 0.

## Domain
A task has `id` (1-16 letters/digits/_/-), `title` (1-24 letters/digits/_/-),
`priority` (1-5), `estimate` minutes (1-600), and `spent` minutes (>=0).
Status: `OPEN` when spent=0, `DONE` when spent>=estimate, otherwise `ACTIVE`.
Progress is `min(10000, spent*10000/estimate)` using integer floor division.
Remaining is `max(0, estimate-spent)`.

## Commands
- `REGISTER <id> <title> <priority> <estimate>`
  Output: `OK REGISTER id=<id> status=<status> progress_bps=<n> remaining=<n>`
- `UPDATE <id> <priority> <estimate>`
  Replaces planning fields and recomputes status.
  Output: `OK UPDATE id=<id> priority=<p> estimate=<e> progress_bps=<n> status=<s>`
- `PROGRESS <id> <minutes>` with 1<=minutes<=1440; adds actual minutes.
  Output: `OK PROGRESS id=<id> status=<s> progress_bps=<n> remaining=<n>`
- `REMOVE <id>`
  Output: `OK REMOVE id=<id>`
- `FILTER <status> <min_priority> <max_priority> <limit>`
  Status is ALL/OPEN/ACTIVE/DONE. Sort priority desc, progress desc, id asc; top `limit`.
  First line `OK FILTER count=<n>`, then each task:
  `TASK id=<id> title=<t> priority=<p> estimate=<e> spent=<s> progress_bps=<n> status=<s>`
- `REPORT` prints:
  `OK REPORT tasks=<n> open=<n> active=<n> done=<n> estimate=<n> spent=<n> completion_bps=<n> avg_priority_bps=<n> median_priority=<n> p90_estimate=<n>`
- `ROLLBACK <n>` with 1<=n<=history size restores the state before the latest n
  successful mutations. The rollback itself is not journaled.
  Output: `OK ROLLBACK n=<n> remaining_history=<n>`
- `EXIT` / `QUIT` terminate silently.

## Errors
`ERR SYNTAX`, `ERR BAD_ARG`, `ERR UNKNOWN`, `ERR NOT_FOUND`, `ERR EXISTS`, `ERR RANGE`.
Errors never change state and always leave process exit code 0.
