# TimeScheduler CLI specification

All input is a line protocol on stdin. Blank lines are ignored. `QUIT` or EOF exits with code 0.
Tokens are separated by ASCII whitespace. Every malformed command prints exactly one `ERR <CODE>`
line and processing continues. IDs are 1..16 alphanumeric/underscore characters. Titles are single
tokens of 1..24 printable non-space characters. Priorities are integers 1..5. Durations are integers
1..1440 minutes. Deadlines are integers 0..100000. Capacity is 500 tasks. Priorities, durations and
deadlines are never negative, so integer division is always floor division of non-negative values.

Commands and successful output:

- `ADD <id> <title> <priority> <duration> <deadline>` -> `OK ADD <id>`
  Errors: `ERR ARG`, `ERR DUP_ID`, `ERR CAPACITY`.
- `UPDATE <id> <priority> <duration> <deadline>` -> `OK UPDATE <id>`
  Only pending tasks may change. Errors: `ERR ARG`, `ERR NOT_FOUND`, `ERR STATE`.
- `DELETE <id>` -> `OK DELETE <id>`; errors `ERR ARG`, `ERR NOT_FOUND`.
- `COMPLETE <id>` -> `OK COMPLETE <id>`; errors `ERR ARG`, `ERR NOT_FOUND`, `ERR STATE`.
- `PLAN <start> <end>` -> first `PLAN <placed> <used>`, then one `SLOT <id> <start> <end>` per
  placed task in schedule order. Window bounds are 0..1440 and `start < end`; errors `ERR ARG`.
  Planning first clears all previous slots. Pending tasks are selected by priority descending,
  deadline ascending, id ascending. They are packed sequentially from `start`; a task that would
  cross `end` is skipped and later smaller tasks may still fit (first-fit in sorted order).
- `RANK <k>` -> `RANK <count>`, then `R <position> <id> <priority> <duration> <deadline> <score>`
  for min(k, pending count) pending tasks. `k` is 1..500. Score is
  `priority*10000 - deadline/10 - duration/2` using floor division on non-negative values.
  Order is score descending, deadline ascending, id ascending. Errors `ERR ARG`.
- `STATS` -> `STATS <total> <pending> <done> <scheduled> <minutes> <avg> <median> <util_bps>`
  where `minutes` sums all task durations, `avg` is floor(minutes/total) (0 when empty), `median`
  is the lower-middle value of sorted durations (0 when empty), `scheduled` counts pending tasks
  with a slot, and `util_bps` is the last plan's used minutes as basis points of its window
  (`used*10000/window`, 0 before any valid plan). Errors: `ERR ARG`.
- `UNDO` -> `OK UNDO <original-command>` restores the state captured immediately before the most
  recent successful state-changing command. History holds at most 50 snapshots. If empty:
  `ERR EMPTY`.
- Unknown command: `ERR UNKNOWN_CMD`. Exit status is always 0, including after errors.
