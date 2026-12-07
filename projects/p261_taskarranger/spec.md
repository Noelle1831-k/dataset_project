# TaskArranger — line protocol specification

One command per line on stdin, one result block on stdout. Blank lines are
ignored, an unknown verb answers `ERR CMD`, `QUIT` or EOF stops the engine
with exit code 0. Every error is reported as `ERR <CODE>` on stdout and the
engine keeps running (exit code stays 0).

## Task record

`T <id> <cat> <prio> <dur> <start>` — `start` is `-1` for unscheduled tasks.

Validation rules (checked in this exact order):

| Field | Rule |
| --- | --- |
| id | 1..16 chars, ASCII alphanumeric or `_` |
| title | 1..24 chars, ASCII alphanumeric, `_` or `-` |
| cat | one of `WORK`, `PERSONAL`, `STUDY`, `HOME` |
| prio | integer 1..5 |
| dur | integer 5..480, multiple of 5 |
| start | `-1`, or 0..1440 multiple of 5 with `start + dur <= 1440` |

## Commands

* `ADD <id> <title> <cat> <prio> <dur> <start>`
  Checks: `ARGS`, `ID`, `DUP`, `TITLE`, `CAT`, `PRIO`, `DUR`, `START`, `OVERLAP`.
  Success: `OK ADD <id>`. A scheduled addition must not overlap an existing
  scheduled task (touching intervals do not overlap).
* `UPD <id> <prio> <dur> <start>` — replace the three numeric fields of an
  existing task. Checks `ARGS`, `ID`, `NOID`, `PRIO`, `DUR`, `START`, `OVERLAP`
  (self excluded). Success: `OK UPD <id>`.
* `DEL <id>` — checks `ARGS`, `ID`, `NOID`. Success: `OK DEL <id>`.
* `SCHED <id> <start>` — move a task to a non-negative slot, checks `ARGS`,
  `ID`, `NOID`, `START`, `OVERLAP`. Success: `OK SCHED <id> <start>`.
  `SCHED <id> -1` unschedules the task.
* `LIST <cat|*> <minprio> <maxdur>` — `minprio` 0 means any, `maxdur` 0 means
  any. Output `LIST <n>` followed by n records ordered by scheduled start
  ascending (unscheduled last), then id ascending.
* `TOP <k>` — output `TOP <n>` plus records ranked by priority descending,
  duration ascending, id ascending; n = min(k, count), k must be 1..999.
* `STATS` — six or more lines, see below.
* `UNDO` — restore the state captured before the most recent state change.
  `OK UNDO`, or `ERR EMPTY` when nothing is recorded. The history keeps the
  last 64 snapshots; older frames are dropped.

## STATS block

```
STATS <total>
SCHED <scheduled count>
USED <scheduled minutes>
IDLE <1440 - used>
PRIO <sum priority> <sum*100//total>
UTIL <used*10000//1440>
CAT <cat> <count> <minutes>     (one line per non-empty cat, WORK..HOME order)
```

All arithmetic is integer and flushes downward; no floating point is used.

## Errors

All diagnostics are single tokens after `ERR`, e.g. `ERR NOID`. Field checks are
evaluated left to right so the first failing rule wins.
