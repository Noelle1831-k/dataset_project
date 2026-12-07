# Business Task Scheduler — CLI Line Protocol

Reads whitespace-separated command lines from stdin, writes one or more result
lines to stdout. Blank lines are ignored. `QUIT` or EOF exits `0`.

Every failure prints exactly `ERR <CODE>` on stdout and keeps the process
running with exit code `0`.

## Domain limits

- `id`: positive integer `1..1000000`
- `title`, `assignee`: word tokens, `1..32` chars of `[A-Za-z0-9_-]`
- `priority`: `1..5` (1 is most urgent)
- `deadline`: `0..100000`
- `effort`: `1..10000`
- `progress`: `0..100`
- `k`: `1..1000`, `capacity`: `1..100000`, `now`: `0..1000000`
- at most `2000` live tasks; `history` keeps the newest 500 entries

## Commands

| Line | Success output |
| --- | --- |
| `ADD <id> <title> <assignee> <priority> <deadline> <effort>` | `OK ADD <id>` |
| `UPDATE <id> <priority> <deadline> <effort>` | `OK UPDATE <id>` |
| `ASSIGN <id> <assignee>` | `OK ASSIGN <id>` |
| `PROGRESS <id> <pct>` | `OK PROGRESS <id>` |
| `DEL <id>` | `OK DEL <id>` |
| `UNDO` | `OK UNDO <KIND> <id>` |
| `LIST <status\|ALL> <assignee\|ALL>` (or bare `LIST`) | `LIST <n>` then `T ...` |
| `RANK <k> <assignee\|ALL>` | `RANK <n>` then `R ...` |
| `SCHED <assignee> <capacity>` | `SCHED <member> <used> <skipped>` then `S ...` / `X ...` |
| `STATS <now>` | `STATS tasks=.. open=.. active=.. done=.. overdue=.. avg_progress=.. median_deadline=..` |

Task status is derived from progress: `0` -> `OPEN`, `1..99` -> `ACTIVE`,
`100` -> `DONE`. `T` rows are ordered by ascending id and print:

`T <id> <title> <assignee> <priority> <deadline> <effort> <progress> <status>`

`LIST` accepts status filters `ALL`, `OPEN`, `ACTIVE`, `DONE` (case-insensitive),
and `ALL` / a member name for the assignee filter.

## Ranking

`RANK` considers every `OPEN`/`ACTIVE` task (DONE tasks are excluded) and
optionally restricts to one assignee. Order is `priority` ascending, then
`deadline` ascending, then `id` ascending. At most `k` rows are printed:

`R <position> <id> <score>` where `score = (6 - priority) * 1000 - deadline`
(integer, may be negative). Positions start at `1`.

## Capacity planning

`SCHED` takes the same candidate set and ordering as `RANK` for one assignee,
then greedily admits tasks while `used + effort <= capacity`. Everything not
admitted is skipped, preserving order:

```
SCHED <member> <used_total> <skipped_count>
S <id> <effort>
X <id>
```

## Statistics

`STATS <now>` reports total tasks, counts per status, tasks that are not `DONE`
with `deadline < now`, the floor of the mean progress, and the lower median
deadline (sorted deadlines, index `(n - 1) / 2`). Empty store yields all zeros.

## Errors

`ERR SYNTAX` (unknown command, wrong arity, non-integer token),
`ERR ARG` (bad status/assignee word), `ERR RANGE` (integer outside domain),
`ERR EXISTS` (duplicate id), `ERR NOTFOUND` (unknown id), `ERR EMPTY` (undo on
empty history), `ERR CAPACITY` (too many live tasks).

Command words are case-insensitive; ids are matched numerically. Everything is
exact integer arithmetic with no floating point.
