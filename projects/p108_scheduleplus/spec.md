# SchedulePlus — line protocol spec

One command per line on stdin. Blank lines are ignored. Unknown commands print `ERR CMD`.
Every command prints exactly the lines described below; all failures print a single `ERR <CODE>`
line and never abort the process. Exit code is 0 on EOF or `QUIT`.

## Domain
A task has `id` (alnum token, 1..12), `title` (token, 1..24), `priority` (1..5),
`start` (0..1439 minute of day) and `duration` (>=1) with `start+duration <= 1440`.
`end = start + duration`.

## Commands
- `ADD id title priority start duration` -> `OK ADD <id>`; errors: ARG, PARSE, RANGE, DUP.
- `UPDATE id priority start duration` -> `OK UPDATE <id>`; errors: ARG, PARSE, RANGE, NOENT.
- `DEL id` -> `OK DEL <id>`; errors: ARG, NOENT.
- `UNDO` -> `OK UNDO <id> <ADD|UPDATE|DEL>`; error STATE when history empty.
- `LIST from to` -> `LIST <n>` then `TASK <id> <title> <priority> <start> <end>` per task
  intersecting `[from,to)`; order by start asc then id asc. Errors: ARG, PARSE, RANGE.
- `RANK k` -> `RANK <m>` then `TOP <rank> <id> <score>`; score = priority*1000 + (1440-start);
  order by score desc, start asc, id asc; m = min(k, n). Errors: ARG, PARSE, RANGE.
- `CONFLICT` -> `CONFLICT <count>` then `PAIR <idA> <idB>` for every overlapping pair,
  idA < idB lexicographically, ordered by (idA, idB). Overlap iff `sA < eB && sB < eA`.
- `STATS` -> `STATS n=<n> minutes=<sum> mean=<sum//n> util=<sum*10000//1440> hi=<prio5> lo=<prio<=2>`.
- `PLAN from to` -> `PLAN <total> <count> <ids joined by ,>` (ids ordered by start then id).
  Select tasks fully inside the window (`start>=from && end<=to`) with maximum total priority;
  ties broken by smaller total duration, then by the candidate that excludes the higher-index task.
  Errors: ARG, PARSE, RANGE.

## Arithmetic
All computation is exact integer arithmetic; division is floor division on non-negative values.
