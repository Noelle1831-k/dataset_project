# SchedulePlus (model_b) — CLI protocol

Pure stdin -> stdout. Blank lines ignored. `EXIT`, `QUIT` or EOF terminate with code 0.
All numerics are integers; no floats. Invalid input prints `ERR <CODE>` (exit code 0).

## Command grammar

```
ADD id=<s> title=<s> dur=<n> pri=<n> start=<n> [tag=<s>]
UPDATE id=<s> [dur=<n>] [pri=<n>] [start=<n>] [progress=<n>] [title=<s>] [tag=<s>]
REMOVE id=<s>
INSPECT id=<s>
PLAN
FILTER key=<s> op=<s> val=<s>
REPORT
ROLLBACK n=<n>
```

`id` is 1..12 chars of `[A-Za-z0-9_-]`, unique. `title` is 1..24 printable token chars,
`tag` 1..16. Ranges: `dur` 1..600, `pri` 0..100, `start` 0..10080, `progress` 0..100.

## Status derivation

`progress == 100` -> `done`; `progress > 0` -> `active`; else `pending`.
Tasks start at progress 0. A `done` task is excluded from `PLAN`.

## Output formats

```
OK ADD <id> <status>
OK UPDATE <id> <status>
OK REMOVE <id> <remaining>
TASK id=<id> title=<t> dur=<n> pri=<n> start=<n> progress=<n> tag=<t> status=<s>
FILTER <matches>
ROW <id> <status> <pri> <dur>          (pri desc, dur asc, id asc)
PLAN <scheduled> <makespan> <rate_bp>
SLOT <id> <from> <to>                  (from asc)
REPORT count=<n> done=<d> active=<a> pending=<p>
PRI mean=<m> median=<m> p90=<p>
DUR mean=<m> median=<m> p90=<m> outliers=<o>
UTIL planned=<p> span=<s> rate=<bp>
ROLLBACK n=<n> tasks=<count>
```

## Arithmetic

* `mean` = integer floor of sum / count (0 when empty).
* `median` = middle of the ascending list; even count -> floor of the two middle terms.
* `p90` = ascending list index `(count * 90) // 100`, clamped to `count - 1`.
* `PLAN`: order by `pri` desc, `dur` asc, `id` asc. For each task
  `from = max(cursor, start)`, `to = from + dur`, `cursor = to`; `makespan = cursor`.
  `rate_bp = sum(dur) * 10000 / makespan` (0 if makespan is 0).
* `REPORT` span = `max(start + dur) - min(start)` (0 when empty); `rate = planned * 10000 / span`.
* `outliers` = tasks whose `dur` exceeds twice the integer mean dur.

## Journal

Every successful `ADD`, `UPDATE`, `REMOVE` pushes a full state snapshot after the mutation.
`ROLLBACK n=<k>` restores the snapshot `k` steps back and drops later history. `k` must
satisfy `1 <= k <= len(history) - 1`, otherwise `ERR RANGE`.

## Error codes

`SYNTAX`, `UNKNOWN_CMD`, `BAD_ARG`, `DUP_ID`, `NOT_FOUND`, `RANGE`, `EMPTY`.
