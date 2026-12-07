# ScheduleSmart — CLI protocol spec

Line protocol, stdin to stdout. Blank lines ignored. `QUIT` or EOF exits 0.
Each command emits exactly one result block. Errors emit one line `ERR <CODE>`
and never terminate the engine.

## State
Up to 512 tasks, each `{id, name, dur, deadline, prio}`. The daily capacity
is `CAP = 480` minutes and the calendar horizon is 365 days.

## Commands
- `ADD <id> <name> <dur> <deadline> <prio>` -> `ADD OK <id> <count>`
  id: 1..12 chars, starts with a lowercase letter, then lowercase/digit/`_`.
  name: 1..24 chars of letters/digits/`_`/`-`. dur: 1..1440. deadline: 1..365.
  prio: 1..5. Duplicate id -> `ERR DUP`.
- `UPD <id> <field> <value>` -> `UPD OK <id> <count>`, field in {dur, deadline, prio}.
- `DEL <id>` -> `DEL OK <id> <count>`.
- `SCHED` -> deterministic EDF list scheduling, no state change:
  ```
  SCHED <assigned> <late> <used_days>
  A <id> <day> <start> <end>
  L <id> <deadline>
  ```
  Candidates are ordered by (deadline asc, prio desc, id asc). Each task takes
  the lowest day `1..deadline` whose remaining capacity fits it. `start` is
  1-based within the day, `end = start + dur - 1`. `A` rows are ordered by
  (day, start, id); `L` rows by (deadline, id).
- `RANK <k>` (k in 1..1000) ->
  ```
  RANK <m>
  <pos> <id> <score>
  ```
  `score = prio*100000 + (365-deadline)*100 + (1440-dur)`, ordered by score
  desc then id asc.
- `STATS` ->
  ```
  STATS <count> <total> <mean> <median>
  PRIO <c1> <c2> <c3> <c4> <c5>
  CAP <days> <tightest_id> <slack>
  LOAD <heavy> <urgent>
  ```
  `mean = total // count`; `median` is the middle duration, or the floored
  average of the two middle ones for an even count; `days = (total+479)//480`;
  `slack = deadline*480 - dur`, tightest wins by slack asc then id asc;
  `heavy` counts `dur >= 240`, `urgent` counts `prio >= 4`. Empty state prints
  `STATS 0 0 0 0`, `PRIO 0 0 0 0 0`, `CAP 0 none 0`, `LOAD 0 0`.
- `UNDO` -> `UNDO OK <count>` restoring the state before the last ADD/UPD/DEL.
  Empty history -> `ERR NO_HISTORY`. History keeps at most 96 snapshots.

## Error codes
`ERR SYNTAX` (unknown verb / wrong arity), `ERR ARG` (malformed id, name,
field or integer), `ERR RANGE` (integer outside its domain), `ERR DUP`,
`ERR NOTFOUND`, `ERR NO_HISTORY`, `ERR FULL` (task table at its 512 ceiling).

## Arithmetic
Exact integers only, no floating point comparisons, floor division on
non-negative values only, fixed tie-breaks, no clocks or randomness.
