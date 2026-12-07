# Office Task Efficiency Tracker (Model-B)

Headless, deterministic `stdin -> stdout` line protocol engine. Every command
prints either `OK ...`, `ALERT ...`, `TASK ...`, `TOTAL ...`, `REPORT ...`,
`CAT ...` or `ERR <CODE>`. Exit code is always `0`; `EXIT`, `QUIT` or `EOF`
terminates the loop. Blank lines are ignored.

## Task model

- `id`: 1..16 chars of `[A-Za-z0-9_-]`, unique.
- `cat`: one of `DEEP`, `MEET`, `ADMIN`, `REVIEW`, `OPS` (input is upper-cased).
- `est`: planned minutes, integer `0..100000`.
- `due`: logical deadline tick, integer `0..100000`.
- accumulated `spent`, `weighted` (minutes * focus bps), `logs` count.
- `status`: `open` or `done`; `done_at` records the logical tick of completion.
- `now`: monotone logical operations clock; it advances by 1 on every applied
  mutation and is restored by `ROLLBACK` (never wall-clock time).

## Commands

| command | arguments | success output |
| --- | --- | --- |
| `ADD` | `id=` `cat=` `est=` `due=` | `OK ADD id=<id> seq=<now>` |
| `LOG` | `id=` `min=` (`focus=` 0..10000, default 8000) | `OK LOG id=<id> spent=<n> focus=<bps>` |
| `DONE` | `id=` | `OK DONE id=<id> at=<tick> score=<n>` (+ optional `ALERT`) |
| `REMOVE` | `id=` | `OK REMOVE id=<id>` |
| `FILTER` | optional `id=` `cat=` `status=` `sort=` `k=` | `TASK ...` lines then `TOTAL matched=<n> shown=<n>` |
| `REPORT` | optional `cat=` | `REPORT ...` then `CAT ...` lines |
| `ROLLBACK` | `n=` | `OK ROLLBACK steps=<n> seq=<now>` |

## Integer efficiency score (done tasks only)

```
time_bps  = est > 0 and spent > 0 ? min(15000, est*10000 // spent) : 0
focus_bps = spent > 0 ? weighted // spent : 0
due_bps   = done_at <= due ? 10000 : max(0, 10000 - 500*(done_at-due))
score     = min(10000, (time_bps*5 + focus_bps*3 + due_bps*2) // 10)
```

Open tasks always report `score=0`. `DONE` emits `ALERT LOW score=<s>` when the
score is below `4000`, otherwise `ALERT OVERSPEND spent=<n>` when
`spent > 2*est`, otherwise no alert.

## FILTER ordering

- `sort=id` (default): id ascending.
- `sort=eff`: score descending, then spent ascending, then id ascending.
- `sort=spent`: spent descending, then id ascending.
- `sort=due`: due ascending, then id ascending.
- `status` accepts `open`, `done`, `all` (default `all`); `k` keeps the first K.

TASK line fields are always printed in this order:
`id cat status est spent due done_at score`.

## REPORT aggregation

`REPORT` considers done tasks (optionally one `cat`). Median of an even-sized
list is `(a+b)//2`; `p90` index is `(n-1)*90//100`. `util` is
`sum_est*10000//max(1,sum_spent)` and `focus` is `weighted//max(1,spent)`.
`ERR EMPTY` when no done task matches. `CAT` lines follow the fixed category
order and are emitted only for categories with at least one done task.

## Rollback journal

Each applied mutation records an undo entry (previous field capture) and the
previous clock value. `ROLLBACK n=<k>` replays the last `k` undo entries in
reverse order. `n` must be `1..journal_size` (`ERR RANGE` otherwise, `ERR EMPTY`
when the journal is empty). Journal capacity is 4096 entries; a mutation that
would overflow it reports `ERR STATE`.

## Error codes

`ERR SYNTAX` malformed token / duplicate key / missing key value;
`ERR ARG` unknown key, bad type, unknown category, unknown status or sort;
`ERR RANGE` integer outside the accepted interval;
`ERR DUP` duplicate task id; `ERR NOTFOUND` unknown task id;
`ERR STATE` policy violation (logging or completing a finished task, capacity);
`ERR EMPTY` empty result set; `ERR UNKNOWN` unknown command.
