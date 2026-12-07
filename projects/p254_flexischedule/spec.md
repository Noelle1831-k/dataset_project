# FlexiSchedule — CLI Spec

Line protocol over stdin -> stdout. Blank lines ignored. `QUIT` or EOF exits 0.
All numbers are integers. Errors print `ERR <CODE>` and never abort the process.

## State
- `day`: work minutes per day (default 480), `break`: break minutes per task slot (default 15).
- Tasks have id, name (single token, no spaces), duration (minutes > 0), priority 1..9,
  fixed (0/1). Active tasks are stored in insertion order.

## Commands
1. `SETDAY <work_min> <break_min>` — set day capacity and break length. Both >= 0, break <= work.
   Prints `OK <work> <break>`. ERR: `E_ARG`, `E_RANGE`.
2. `ADD <id> <name> <dur> <prio> [fixed]` — add task; id unique, dur 1..work_min, prio 1..9, fixed 0/1.
   Prints `OK <id>`. ERR: `E_DUP`, `E_ARG`, `E_RANGE`, `E_FULL`.
3. `UPD <id> <dur> <prio>` — update duration/priority. Prints `OK <id>`. ERR: `E_NOID`, `E_RANGE`.
4. `DEL <id>` — delete task. Prints `OK <id>`. ERR: `E_NOID`.
5. `SCHEDULE` — build a plan for the day: fixed tasks first (by id asc), then flexible tasks
   ranked by priority desc, then duration desc, then id asc, packed greedily into remaining time.
   Each placed task consumes duration + break (except the last placed task consumes no break).
   Prints `PLAN <count> <used> <left>` then `S <id> <start> <end>` lines in start order.
6. `UNDO` — undo last mutating command (SETDAY, ADD, UPD, DEL). Prints `OK <cmd>` or `ERR E_EMPTY`.
7. `QUERY <mode> <arg>` — modes: `P` priority exact, `MIN` dur >= arg, `NAME` prefix match.
   Prints `Q <count>` then `T <id> <name> <dur> <prio> <fixed>` lines in id asc order.
8. `STATS` — prints `STATS <active> <total_dur> <mean> <max> <fixed_count> <prio_sum>`.
   mean = total_dur // active (0 when active == 0).
9. `HIST` — prints `HIST <undo_depth> <applied>` where applied counts successful mutations since start.

## Determinism
No clock, no RNG. Ties resolved by id ascending (numeric id compare, ids are positive ints).
