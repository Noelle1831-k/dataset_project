# ScheduleFlex — line protocol specification

One command per input line. Blank lines are ignored. `QUIT`, `EOF` (end of stdin)
terminate with exit code 0. Unknown or malformed input prints a single
`ERR <CODE>` line and processing continues. All arithmetic is exact integer
arithmetic on non-negative values; there is no floating point anywhere.

## State

* `open_min` / `close_min` — the working window (default 540..1020).
* `breaks` — non-overlapping `[start, end)` windows inside the working window.
* tasks — `id, title, priority (1..5), duration (1..1440), deadline (0..1000000)`,
  plus a `start` of `-1` when the task is still pending.
* undo stack — LIFO list of inverse operations.

## Commands

| Command | Effect |
|---|---|
| `ADD <id> <title> <priority> <duration> <deadline>` | create task; duplicate id -> `ERR DUP` |
| `DEL <id>` | delete task (scheduled or pending); missing -> `ERR NOENT` |
| `SCHED <id> <start>` | place or move task into a free window slot |
| `AUTO <id>` | earliest feasible slot at or after `open_min` that ends by `deadline` |
| `QUERY <a> <b>` | scheduled tasks whose start lies in `[a, b)` |
| `RANK <k>` | top-k pending tasks by urgency score |
| `STATS` | integer utilisation / priority / duration aggregates |
| `HOURS <open> <close>` | redefine the working window |
| `BREAK <start> <end>` | add a break window |
| `UNDO` | revert the most recent state mutation |

## Placement rules

`SCHED` requires `start >= open_min`, `start + duration <= close_min`, no overlap
with any break, and no overlap with another scheduled task. It also prints
`LATE <id> <overrun>` when the task ends after its deadline, but still places it.
`AUTO` is stricter: it never returns a slot that ends after the deadline, and
answers `ERR FULL` when no such slot exists. `HOURS` and `BREAK` changes are
rejected with `ERR STATE` / `ERR OVERLAP` when they would break an existing
placement invariant.

## Output shapes

```
OK ADD <id>
OK DEL <id>
OK SCHED <id> <start> <end>
OK AUTO <id> <start> <end>
OK HOURS <open> <close>
OK BREAK <start> <end>
OK UNDO <op>
Q <count>            then <count> lines: Q <id> <start> <end> <priority>
R <count>            then <count> lines: R <rank> <id> <score>
STATS scheduled=<n> pending=<n> booked=<m> capacity=<c> util=<bp> mean_pri=<p> med_dur=<d> late=<k>
ERR SYNTAX | ARG | DUP | NOENT | RANGE | OVERLAP | HOURS | STATE | FULL | EMPTY
```

Urgency score: `priority * 100000 + (deadline - duration)`, ordered by score
descending, then deadline ascending, then id ascending. `util` is booked minutes
over usable capacity in basis points, floor-divided. `med_dur` is the lower
median of all task durations (`index (n-1)//2`). Exit code is always 0.
