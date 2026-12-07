# TimePlanPlus — CLI Specification

Pure stdin -> stdout engine. Blank lines are ignored. Unknown or malformed
commands print `ERR <CODE>` and never raise. `QUIT` or EOF exits with code 0.

## State
- `tasks`: id -> {prio 1..5, deadline 0..100000, start 0..100000, dur 1..100000, done 0..dur}
- `habits`: name -> {count, streak, best}
- `undo`: stack of deep state snapshots, capped at 64 entries

Task status is derived: `DONE` when `done >= dur`, otherwise `OPEN`.

## Commands
| Command | Args | Success output |
|---|---|---|
| ADD_TASK | id prio deadline start dur | `OK ADD <id> <prio> <deadline> <start> <dur>` |
| UPD_TASK | id field value | `OK UPD <id> <field> <value>` |
| DEL_TASK | id | `OK DEL <id>` |
| LOG | id minutes | `OK LOG <id> <done> <dur> <status>` |
| HABIT | name delta | `OK HABIT <name> <count> <streak> <best>` |
| PLAN | budget | header + `T`/`S` lines (see below) |
| TOP | k | `TOP <n>` + ranked lines |
| STATS | — | one integer statistics line |
| UNDO | — | `OK UNDO <undo_depth> <redo_depth>` |
| REDO | — | `OK REDO <undo_depth> <redo_depth>` |

`UPD_TASK` fields: `prio`, `deadline`, `start`, `dur`, `done`.
`LOG` adds minutes, capped at `dur`; logging a `DONE` task is `ERR ALREADY_DONE`.

## PLAN
Candidates are `OPEN` tasks sorted by priority descending, deadline ascending,
id ascending. Greedy: while `remaining = dur - done` fits in the budget, place it
on a sequential timeline starting at 0.
```
PLAN <scheduled> <used> <left>
T <id> <timeline_start> <remaining>
S <id> <remaining>        (skipped, in sorted order)
```

## TOP
Ranks every task by priority descending, progress ratio descending
(cross-multiplied integers, no floats), deadline ascending, id ascending.
```
TOP <n>
<rank> <id> <prio> <done> <dur> <pct>   pct = (done * 100) // dur
```

## STATS
`STATS <n> <done> <open> <total_dur> <total_done> <pct> <avg> <median> <habits> <habit_sum> <best_streak>`
where `pct = (total_done * 100) // total_dur` (0 when no duration), `avg` is total_done // n,
and `median` is the integer middle of sorted durations (mean of the two middles for even counts).

## Validation / error codes
`BAD_ARGS` wrong arity · `BAD_ID` invalid identifier (alnum/_, max 16) ·
`BAD_INT` non-integer token · `BAD_RANGE` integer outside allowed range ·
`DUP_ID` duplicate task id · `NO_ID` unknown task · `BAD_FIELD` unknown update field ·
`ALREADY_DONE` logging a finished task · `NO_UNDO` empty undo stack ·
`NO_REDO` empty redo stack · `BAD_CMD` unknown verb.

A successful mutation clears the redo stack; UNDO and REDO themselves never push
snapshots onto the undo stack through the dispatcher.
