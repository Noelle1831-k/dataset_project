# TimeSync — headless schedule synchronization engine

One day is modelled as 1440 integer minutes `[0, 1440)`. A task occupies the
half-open interval `[start, start + dur)`. Every value is an integer; there is
no wall-clock time and no randomness.

## Protocol

Reads lines from stdin until `QUIT` or EOF (both exit code 0). Blank lines and
lines consisting only of whitespace are ignored. Tokens are separated by
whitespace; the title of a task is the remainder of the line joined by single
spaces and trimmed. Unknown commands answer `ERR CMD`. Every error is reported
on stdout and never terminates the process.

## Commands

- `ADD <id> <prio> <start> <dur> <title...>` — creates a draft task.
  `id` is a positive decimal integer below 1000000000 and must be unused; `prio` in `0..5`;
  `start` in `0..1435`; `dur` in `5..480` and a multiple of 5;
  `start + dur <= 1440`; the title must be non-empty and at most 64 characters.
  Drafts may overlap each other (the engine is a planner, not a calendar);
  at most 120 drafts may be stored. Reply `OK ADD <id>`.
- `UPD <id> <prio> <start> <dur>` — rewrites the slot of an existing task and
  keeps its title. Reply `OK UPD <id>`.
- `DEL <id>` — removes a task. Reply `OK DEL <id>`.
- `UNDO` — reverts the most recent ADD/UPD/DEL. Reply `OK UNDO <n>` where `n`
  is the total number of successfully undone actions; empty stack -> `ERR EMPTY`.
- `LIST <lo> <hi>` — all tasks whose `start` lies in `[lo, hi]`, sorted by
  `start` ascending, then priority descending, then id ascending.
  Header `LIST <count>`, then `<id> <prio> <start> <end> <title>` per task.
- `TOP <k>` — the `k` highest-priority tasks (priority desc, start asc, id asc);
  `k >= 1`, capped by the number of tasks. Header `TOP <count>`, then
  `<id> <prio> <start> <dur> <title>`.
- `PLAN <lo> <hi>` — weighted interval scheduling inside the window: choose a
  set of non-overlapping tasks fully contained in `[lo, hi]` maximising the
  summed priority, then minimising total duration, then task count.
  Header `PLAN <sum_prio> <count> <minutes>`, then selected tasks sorted by
  start ascending, id ascending, formatted as `LIST`.
- `STATS` — `STATS <count> <total_min> <mean> <median> <util_bp> <conflicted>
  <free> <h0>..<h5>` where mean and median are floor integers (`total // count`,
  `(a + b) // 2` for an even count), `util_bp = total_min * 10000 // 1440`,
  `conflicted` counts tasks that overlap at least one other task, `free` is
  `1440 - total_min` (possibly negative for overlapping drafts) and `hN` counts
  tasks of priority `N`.
- `FIND <keyword>` — case-insensitive substring search over titles, sorted as
  `LIST`. Header `FIND <count>`, then the same task lines as `LIST`.

## Error codes

`ERR CMD`, `ERR ARGS`, `ERR ID`, `ERR RANGE`, `ERR TITLE`, `ERR LIMIT`,
`ERR EMPTY`. Checking order: argument count, identifier syntax, identifier
uniqueness/existence, numeric syntax, numeric ranges, title validity, capacity.
