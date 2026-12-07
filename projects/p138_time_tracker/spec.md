# p138_time_tracker — Time Tracker CLI Spec

Headless line-protocol engine. Reads whitespace-separated commands on stdin
until EOF or `QUIT`. Blank lines are ignored. Every successful mutation prints
`OK ...`; every failure prints `ERR <CODE>` and the process continues with
exit code 0. All arithmetic is exact integer arithmetic; timestamps and
durations are integer minutes.

## State

A task has `id` (integer 1..1000000, unique), `name` (1..16 chars of
`[A-Za-z0-9_-]`), `budget` (integer 0..1000000), `elapsed` (accumulated
minutes), `since` (-1 when stopped, otherwise the START timestamp), and up to
8 integer alarms (each 0..1000000, unique inside the task).

Usage in basis points: `bps = budget == 0 ? (elapsed == 0 ? 0 : 10000)
: min(10000, elapsed * 10000 // budget)`.

History keeps up to 64 full state snapshots (oldest dropped).

## Error codes

`CMD` unknown command, `ARGS` bad arity/name, `TYPE` non-integer literal,
`RANGE` integer outside allowed range, `DUP` duplicate task id / alarm,
`MISSING` unknown task id, `RUNNING` timer already active,
`NOTRUNNING` timer not active, `TIME` stop before start, `LIMIT` alarm
capacity reached, `EMPTY` undo with empty history.

## Commands

- `TASK <id> <name> <budget>` → `OK TASK <id> <name> <budget>`
- `DEL <id>` → `OK DEL <id>`
- `START <id> <ts>` → `OK START <id>` (sets `since = ts`)
- `STOP <id> <ts>` → `OK STOP <id> <elapsed>`; requires `ts >= since`,
  adds `ts - since` to elapsed and clears `since`
- `ALARM <id> <at>` → `OK ALARM <id> <at>`
- `QUERY ALL` / `QUERY RUNNING` / `QUERY NAME <text>` / `QUERY OVER <bps>`
  prints `T <id> <name> <elapsed> <bps> <S|R>` lines ordered by id then
  `END <count>`; `OVER` selects tasks with budget > 0 and bps >= arg;
  `NAME` uses case-sensitive substring matching
- `RANK <k>` prints `R <pos> <id> <elapsed>` for the top `k` tasks by
  elapsed descending, tie broken by ascending id, then `END <count>`
- `STATS` prints `STATS n=<n> total=<t> mean=<m> median=<md> max=<mx>
  running=<r> over=<o> alerts=<a>`; mean is floor division, median is the
  lower-middle element for odd counts and floor average of the two middle
  elements for even counts, alerts counts alarms with `at <= elapsed`
- `UNDO` restores the previous snapshot → `OK UNDO`

A task is `over` when `budget > 0` and its bps is 10000.
