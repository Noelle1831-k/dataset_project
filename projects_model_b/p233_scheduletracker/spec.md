# ScheduleTracker (Model B)

Integer-only stdin -> stdout schedule engine. Each input line is one command;
blank lines are ignored. `EXIT` and `QUIT` stop with status 0.

## Domain
A day has 1440 minutes. Task fields:
- `id`: integer 1..999999, unique key
- `name`: 1..32 chars from `A-Z a-z 0-9 _ -`
- `start`: integer 0..1439 (inclusive)
- `duration`: integer 1..600 minutes
- `priority`: integer 1..5

A task occupies `[start, start+duration)`. Two tasks conflict when both start
before the other ends. Score is `priority*1000 + duration*10 - start//10`.

## Commands and output
- `REGISTER id name start duration priority`
  `OK REGISTER <id> <start> <duration> <priority>`
- `UPDATE id start duration priority` (name and id are retained)
  `OK UPDATE <id> <start> <duration> <priority>`
- `REMOVE id`
  `OK REMOVE <id> <remaining-count>`
- `ROLLBACK steps` where steps is 0..100000
  `OK ROLLBACK <applied> <remaining-count>`
- `FILTER from to min_priority`: overlap with `[from,to)`, priority >= min.
  First line `RESULT <count>`, then zero or more lines sorted by start ASC,
  priority DESC, duration DESC, id ASC:
  `TASK <id> <name> <start> <duration> <priority>`
- `REPORT` (empty registry is valid):
  `REPORT tasks=<n> minutes=<sum> mean=<floor-mean> median=<lower-middle-average> p90=<nearest-rank> conflicts=<pair-count> utilization_bps=<min(10000, total*10000//1440)> top=<best-id-or-dash>`
- `LEADERBOARD k`: score DESC, priority DESC, duration DESC, start ASC,
  id ASC. First line `LEADERBOARD <actual-k>`, then
  `RANK <1-based-position> <id> <name> <score>`.

## Errors
Every invalid request prints one `ERR <CODE>` line and continues:
`ERR SYNTAX` wrong arity/unknown command; `ERR ARG` non-integer or bad name;
`ERR RANGE` numeric outside allowed range; `ERR DUP` existing id;
`ERR NOTFOUND` absent id. Exit code is always 0.

## History
Every successful mutation (REGISTER/UPDATE/REMOVE) records a complete
pre-mutation snapshot. ROLLBACK pops up to `steps` snapshots, restoring each
state; it is not itself journaled. Reports and queries never mutate history.
