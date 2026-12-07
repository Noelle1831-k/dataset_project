# Backup Scheduler — SRDD CLI Contract

A stateful, deterministic stdin/stdout engine. Blank lines are ignored; `QUIT` or EOF
terminates with exit code 0. Invalid commands print one `ERR <CODE>` line and leave
state unchanged.

## Entity
A backup job: `id name destination frequency priority size enabled last_day`.
- id: 1..1000000, unique
- name: 1..24 non-space characters
- destination: LOCAL | EXTERNAL | CLOUD
- frequency: DAILY | WEEKLY | MONTHLY
- priority: 1..5
- size: 0..1000000 (integer megabytes)
- enabled: 0 | 1 (new jobs start enabled)
- last_day: -1 until first scheduled run

## Commands
- `ADD id name dest freq priority size` — create a job, print `ADDED id`.
- `UPDATE id field value` — fields NAME, DEST, FREQ, PRIORITY, SIZE; print `UPDATED id`.
- `DELETE id` — remove; print `DELETED id`.
- `TOGGLE id` — flip enabled; print `TOGGLED id state`.
- `UNDO` — restore the state before the latest successful state change; print `UNDO OK`.
- `QUERY ALL|DEST d|FREQ f|ENABLED n|NAME text|RANK k|STATS`
  - filtered results: `JOBS n`, then `JOB id name dest freq priority size enabled last_day`
  - ranking: `RANK n`, then `RANKED rank id name priority size` (priority desc,
    size desc, id asc)
  - statistics: `STATS jobs enabled total_size avg_size local external cloud`
    (avg is integer floor division)
- `PLAN day capacity` — select due enabled jobs, ordered priority desc, size asc, id asc;
  each job runs if its size fits remaining capacity. Selected jobs get `last_day = day`.
  Print `PLAN count used remaining`, then `RUN id name size` in run order.

A job is due when never scheduled, or its age reaches 1 day (DAILY), 7 days (WEEKLY),
or 30 days (MONTHLY). Disabled jobs are skipped. A plan always records one undo point.

## Error codes
`ERR SYNTAX` (bad command/arity/token), `ERR RANGE` (bad enum/value/range),
`ERR DUPLICATE`, `ERR NOT_FOUND`, `ERR NO_HISTORY`.
