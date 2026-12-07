# SchedulePlanner Model-B Specification

A deterministic stdin/stdout schedule ledger. Blank lines are ignored and
`EXIT`/`QUIT` or EOF terminates with status 0. Each command line is a command
token followed by unique `key=value` arguments; invalid input emits one
`ERR <CODE>` line and processing continues.

## Task fields and score

`id` is 1..12 characters beginning with a letter/digit and containing only
letters, digits, `_` or `-`. `category` has the same character rule. Integer
ranges are: priority 1..5, effort 1..600 minutes, deadline 1..30 days.
The integer score is `priority*1000 + (31-deadline)*50 + min(effort,120)`.
A task is urgent when deadline <= 7.

## Commands

- `REGISTER id=.. priority=.. effort=.. deadline=.. category=..`
  creates a task; output `OK REGISTER id=<id> score=<score>`.
- `UPDATE id=.. [priority=..] [effort=..] [deadline=..] [category=..]`
  replaces supplied fields; at least one field is required; output
  `OK UPDATE id=<id> score=<score>`.
- `REMOVE id=..` deletes a task; output `OK REMOVE id=<id>`.
- `ROLLBACK [steps=N]` restores the state N mutations back (default 1);
  output `OK ROLLBACK steps=<N> version=<V> count=<C>`.
- `FILTER [id=..] [priority=..] [category=..] [min_effort=..] [max_effort=..]
  [min_deadline=..] [max_deadline=..] [sort=score|id|priority|effort|deadline]
  [order=asc|desc] [limit=..]` prints matching task records, then
  `FILTER count=<emitted>`.
- `LEADERBOARD [k=N]` prints top tasks ranked by score descending, then
  `LEADERBOARD count=<emitted>`.
- `REPORT` prints aggregate effort statistics and urgent/top-category counts.

Task record: `TASK id=<id> priority=<p> effort=<e> deadline=<d>
category=<c> score=<s>`. Rank record: `RANK <n> id=<id> score=<s>
priority=<p> deadline=<d>`. Sort ties are always resolved by id ascending.

`REPORT` fields are: count, total_effort, mean_effort, median_effort,
p90_effort, urgent, top_category. All division is non-negative integer floor
division; the median of an even sample is the floor mean of the two middle
values; p90 uses sorted index `min(n-1, floor(9*n/10))`.

All errors use `ERR` plus one of `SYNTAX`, `UNKNOWN_CMD`, `ARG`, `TYPE`,
`DOMAIN`, `CONFLICT`, `NOT_FOUND`, or `ROLLBACK_DEPTH`.
