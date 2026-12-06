# TimeMaster — line protocol specification

All state lives in memory. One command per non-blank input line; tokens are
separated by arbitrary runs of spaces or tabs. `QUIT` and end-of-file both
terminate the engine with exit code 0. Unknown commands and invalid arguments
print an `ERR <CODE>` line and never abort the session.

## Task record

`id` (1..16 chars of `[A-Za-z0-9_-]`), `name` (1..24 chars of the same set),
`priority` (1..5), `duration` (1..480 minutes), `slot` (0..1439 requested start
minute). At most 64 tasks may exist at once. Ids are unique.

## Commands

| Command | Meaning | Success output |
| --- | --- | --- |
| `ADD id name prio dur slot` | insert task | `OK ADDED <id> <count>` |
| `UPDATE id prio dur slot` | overwrite priority/duration/slot, keep name | `OK UPDATED <id> <count>` |
| `DEL id` | remove task | `OK DELETED <id> <count>` |
| `LIST minPrio` | filter `priority >= minPrio` | `LIST <n>` + `TASK <id> <prio> <dur> <slot> <name>` |
| `SCHEDULE` | greedy conflict-free packing | `SCHEDULE <n> <makespan>` + `ITEM <id> <start> <end>` |
| `TOP k` | deterministic ranking, k = 1..64 | `TOP <n>` + `RANK <pos> <id> <prio> <dur>` |
| `UNDO n` | replay n inverse state transitions | `OK UNDO <n> <count>` |
| `STATS` | aggregate productivity report | 9 fixed report lines |

Ordering: `LIST` sorts by priority descending then id ascending. `TOP` sorts by
priority descending, duration descending, then id ascending. `SCHEDULE` sorts by
priority descending, requested slot ascending, then id ascending, and places each
task at `start = max(cursor, requested_slot)`, `end = start + duration`,
advancing `cursor = end`; `makespan` is the final cursor (0 when empty).

`STATS` emits exactly: `STATS <count>`, `TOTAL <sum dur>`, `MEAN <floor mean>`,
`MEDIAN <integer median>`, `SPREAD <max-min>`, `BUSIEST <slot> <freq>` (`-1 0`
when empty), `OVERLAP <pair count>` (requested intervals, half-open),
`LOAD <basis points>` (`total*10000/1440`, floor), `PRIORITY <c1> <c2> <c3> <c4> <c5>`.
Median of an even-sized multiset is `floor((a+b)/2)` of the middle two values.
All arithmetic is integer; there is no floating point anywhere.

## Error codes

`ERR UNKNOWN`, `ERR ARGS`, `ERR ARG`, `ERR RANGE`, `ERR DUPLICATE`, `ERR NOENT`,
`ERR FULL`. Failed commands leave state untouched and are not recorded in the
undo history. History holds at most 256 records; mutations beyond that drop the
oldest record. `UNDO n` requires `1 <= n <= history size`.
