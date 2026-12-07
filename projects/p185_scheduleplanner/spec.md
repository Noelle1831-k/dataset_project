# SchedulePlanner — protocol specification

Headless, deterministic schedule planning engine. Reads whitespace-separated
command lines from stdin, writes one or more result lines to stdout. Blank lines
are ignored. `EOF` or `QUIT` terminates with exit code 0. Every malformed
request prints `ERR <CODE>` and processing continues (exit code stays 0).

## Task model

A task has `id` (1..16 alphanumeric characters, unique), `dur` (minutes, 1..10000),
`prio` (1..5, 5 = most important), `deadline` (absolute minute, 0..1000000),
`status` (`pending`, `planned`, `done`), `start` and `end` (planned interval,
`-1` when unplanned) and `progress` (0 or 100). At most 256 tasks are stored.

## Commands

| Command | Arguments | Output |
| --- | --- | --- |
| `ADD id dur prio deadline` | new task, starts `pending` | `OK` |
| `UPD id dur prio deadline` | replace metrics, reset plan to `pending` | `OK` |
| `DEL id` | remove task | `OK` |
| `PLAN id start` | assign `[start, start+dur)` if no overlap | `OK` |
| `DONE id` | `planned` -> `done`, progress 100 | `OK` |
| `UNDO` | restore state before the last mutation | `OK` |
| `LIST` | all tasks sorted by `id` ascending | `LIST n` + n rows |
| `RANK k` | best `k` tasks by score | `RANK n` + n rows |
| `STATS` | aggregate report | one `STATS` line |
| `QUIT` | end of session | — |

Task row: `id status dur prio deadline start end`.
Rank row: `position id score` (1-based position).
Stats row: `STATS count pending planned done total_dur mean_dur median_dur span util`
where `median_dur` is the lower median, `span` is `max(end) - min(start)` over
planned tasks (0 when none) and `util` is `sum(planned dur) * 1000 // span`
(integer per-mille, 0 when `span` is 0).

## Score and ordering

`base = prio * 1000`, `-500` when the task is `done`.
`slack = max(0, 500 - deadline // 2)`, `short_bonus = 200 - dur // 50`.
`score = base + slack + short_bonus`.

`RANK` ordering: score descending, then prio descending, then deadline ascending,
then id ascending (ASCII). `k` must be 1..1000; values above the task count are
clamped to the task count.

## Error codes

- `ERR BAD_ARGS` — wrong arity, unparsable integer, out-of-range value, illegal id
- `ERR DUP_ID` — `ADD` with an id already present
- `ERR NO_ID` — referenced id not found
- `ERR FULL` — task capacity (256) exhausted
- `ERR CONFLICT` — `PLAN` interval overlaps another planned task
- `ERR STATE` — `PLAN` on a `done` task, or `DONE` on a task that is not `planned`
- `ERR NO_UNDO` — nothing left in the undo stack (depth 100)
- `ERR UNKNOWN` — unrecognised command word

## Arithmetic

Only exact non-negative integer arithmetic is used: floor division, no floating
point, no rounding ties, no wall-clock, no randomness. Undo stores full task
snapshots, so every successful mutation is reversible in LIFO order.
