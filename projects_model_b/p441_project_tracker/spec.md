# Project Tracker (Model-B cohort)

Headless stdin -> stdout engine. One command per line, blank lines ignored,
`EXIT` / `QUIT` / EOF end the process with exit code 0. Every invalid input
prints a single `ERR <CODE>` line and never changes state.

## Entities

A project record: `id` (word, <=32), `title` (word, <=32), `owner` (word,
<=32), `status` in {OPEN, HOLD, DONE}, `progress` 0..100, `budget` integer
cents 0..100000000, `due` integer day offset 0..100000, `tasks` 0..100000.

`risk = ((100 - progress) * budget) // 1000` (non-negative floor division).

## Commands

- `REGISTER id= owner= title= budget= due=` -> `OK REGISTER id=<id> count=<n>`
- `UPDATE id= [progress=] [status=] [tasks=]` (at least one field)
  -> `OK UPDATE id=<id> status=<s> progress=<p> tasks=<t>`
  Policy: `DONE` forces progress 100; progress 100 forces `DONE`;
  reducing progress on a DONE project reopens it as `OPEN`.
- `REMOVE id=` -> `OK REMOVE id=<id> count=<n>`
- `ROLLBACK n=` -> restore the snapshot taken before the last `n` mutations,
  drop those journal entries -> `OK ROLLBACK n=<n> count=<n>`
- `FILTER [status=] [owner=] [min_budget=] [max_progress=] [sort=id|budget|progress|due|risk]
  [order=asc|desc] [limit=]` -> `COUNT n=<n>` then one
  `PROJECT id=.. owner=.. status=.. progress=.. budget=.. due=.. tasks=.. risk=..`
  line per match. Primary sort key honours `order`; ties always break on id asc.
- `REPORT` -> one `REPORT count=.. budget_total=.. budget_mean=.. progress_mean=..
  progress_median=.. risk_total=.. status_open=.. status_hold=.. status_done=..`
  line, then `ALERT id=<id> reason=STALLED` for OPEN projects with progress < 25
  (id ascending).
- `INSPECT id=` -> single `PROJECT ...` line.
- `EXIT` / `QUIT` -> exit 0.

All arithmetic is integer; means and medians use floor division, so Python,
Node, C++ and C agree bit-for-bit.
