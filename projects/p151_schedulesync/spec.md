# ScheduleSync CLI Contract

Input is a line protocol on stdin. Blank lines are ignored. `QUIT` or EOF exits 0.
Tokens are separated by whitespace. Invalid input prints one `ERR <CODE>` line and
does not change state. All output is deterministic.

## Commands
- `TASK ADD <id> <title> <priority> <start> <duration> [tag]`
  Adds a task. id > 0 and unused, priority 1..5, start 0..10000,
  duration 1..1440. Default tag is `general`. Output `OK ADD <id>`.
- `TASK UPDATE <id> <priority> <start> <duration>`
  Replaces scheduling fields. Output `OK UPDATE <id>`.
- `TASK DEL <id>` removes the task. Output `OK DEL <id>`.
- `UNDO` reverses the most recent ADD/UPDATE/DEL. Output `OK UNDO <action> <id>`.
- `QUERY <from> <to> [min_priority]` lists tasks overlapping the half-open
  window [from,to), ordered by start then id. Output `RESULT <n>` followed by
  `TASK <id> <title> <priority> <start> <duration> <tag>`.
- `RANK <k>` lists up to k tasks by priority descending, start ascending,
  duration descending, then id ascending. Output `RANK <n>` and
  `ITEM <position> <id> <priority> <start>`.
- `REPORT <from> <to>` prints one line:
  `REPORT <count> <busy> <util_bp> <conflicts> <avg_duration> <median_duration>`
  where busy is union coverage clipped to the window, util_bp is
  floor(busy*10000/window), conflicts counts overlapping selected pairs,
  and avg/median use the tasks' full durations. Median is the lower median.

## Error codes
`ERR SYNTAX`, `ERR ARG`, `ERR DUP_ID`, `ERR NOT_FOUND`, `ERR EMPTY`.
