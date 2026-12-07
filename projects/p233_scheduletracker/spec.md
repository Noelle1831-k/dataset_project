# ScheduleTracker (p233_scheduletracker)

Headless stdin->stdout schedule engine. Blank lines ignored. `QUIT` or `EOF` exits 0.
Every invalid input prints one `ERR <CODE>` line and continues; the process never crashes.

## Model
Task: id (1..16 chars, letters/digits/`_`/`-`), title (1..20 chars, letters/digits/`_`/`-`/`.`),
day 0..6, start 0..1440, dur 1..1440, start+dur <= 1440, prio 1..100, status OPEN|DONE.
Ids are unique and case-sensitive.

## Commands
- `ADD <id> <title> <day> <start> <dur> <prio>` -> `OK ADD <id>`; `ERR E_DUP` if id exists.
- `UPDATE <id> <field> <value>` fields: TITLE, DAY, START, DUR, PRIO, STATUS
  -> `OK UPDATE <id> <field>`; `ERR E_ID`, `ERR E_ARG`, `ERR E_DOMAIN`.
- `DEL <id>` -> `OK DEL <id>`; `ERR E_ID`.
- `QUERY <day> [minPrio]` -> tasks of day with prio >= minPrio (default 1) sorted by
  start asc then id asc as `T <id> <title> <start> <dur> <prio> <status>`, then `N <count>`.
- `RANK <k> [day]` -> score = prio*10 + dur//30; sort by score desc, dur desc, id asc;
  lines `K <pos> <id> <score>` (pos from 1), then `N <emitted>`.
- `PLAN <day>` -> greedy max-cardinality non-overlapping set of OPEN tasks, chosen by
  (end asc, start asc, id asc); emitted in start,id order as `G <id> <start> <end>`,
  then `P <chosen> <totalDur>`.
- `STATS` -> `S count n`, `S done n`, `S open n`, `S totalDur n`, `S openDur n`,
  `S meanDur n` (floor), `S medianDur n` (even => floor of both middles), `S days n`,
  `S busiest <day>` (-1 when empty; max openDur, tie lowest day).
- `UNDO [n]` (default 1, n>=1) -> `U <applied> <depth>`; `ERR E_UNDO` when history empty.
  History holds at most 256 inverses; undo itself records nothing.

## Errors
`ERR E_ARG` token count/format, `ERR E_ID` unknown id, `ERR E_DUP` duplicate id,
`ERR E_DOMAIN` range/invariant violation, `ERR E_CMD` unknown command, `ERR E_UNDO` empty history.
