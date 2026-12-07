# TaskTracker CLI Specification

## Protocol
The engine reads UTF-8 lines from stdin and writes one or more result lines to stdout.
Tokens are separated by arbitrary whitespace. Blank lines are ignored. `EOF` or an
exactly bare `QUIT` exits with status 0. Invalid input never terminates the process;
it emits an `ERR <CODE>` line and continues.

All integers are decimal signed integers restricted to 32-bit range. Errors:
- `ERR ARGS` wrong token count
- `ERR NUM` malformed integer or malformed identifier/title
- `ERR DOMAIN` integer outside the command's valid range
- `ERR UNKNOWN_CMD` unrecognized command
- `ERR EXISTS` duplicate task id
- `ERR NOT_FOUND` missing task id
- `ERR NO_HISTORY` undo with an empty history

## Entity
A task has `id`, `title`, `priority` (1..5), `duration` minutes (1..480),
`deadline` minute (0..1000000), and `progress` (0..100). Its derived status is
`PENDING` for progress 0, `ACTIVE` for 1..99, and `DONE` for 100.
Identifiers use letters, digits, `_` or `-`, length 1..24. Titles are single tokens,
length 1..40.

## Commands
- `ADD <id> <title> <priority> <duration> <deadline>` creates a task at progress 0;
  prints `OK ADD <id>`.
- `UPDATE <id> <priority> <duration> <deadline>` changes numeric fields; prints
  `OK UPDATE <id>`.
- `DEL <id>` removes a task; prints `OK DEL <id>`.
- `PROGRESS <id> <percent>` updates progress; prints
  `OK PROGRESS <id> <percent> <status>`.
- `UNDO` reverts the latest successful mutation; prints
  `OK UNDO <ACTION> <id>` where action is the undone ADD, UPDATE, DEL or PROGRESS.
- `LIST <scope> [minPriority]` filters by `ALL`, `PENDING`, `ACTIVE`, `DONE` and
  optional minimum priority 1..5 (default 1). Prints `LIST <count>` then tasks in
  ascending id order as `TASK <id> <title> <priority> <duration> <deadline>
  <progress> <status>`.
- `RANK <k>` ranks non-DONE tasks by priority descending, progress ascending,
  deadline ascending, duration ascending, then id ascending. Prints `RANK <count>`
  and `RANKED <pos> <id> <priority> <progress> <deadline> <status>`.
- `SCHEDULE <capacity>` greedily walks the RANK order, assigning each task that
  fits the remaining capacity a contiguous slot. Prints
  `SCHEDULE <count> <usedMinutes> <lateCount>` and
  `SLOT <pos> <id> <start> <end> <deadline>`; `lateCount` counts slots ending
  after their deadline.
- `STATS` prints six integer report lines `STATS`, `PRIORITY`, `DURATION`,
  `COMPLETION`, `MEDIAN`, and `EARLIEST` as defined by the reference implementation.

All arithmetic is exact integer arithmetic; averages and completion rates use floor
division on non-negative values. Ordering is total and deterministic.
