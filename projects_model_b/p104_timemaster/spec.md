# TimeMaster CLI Specification (Model-B cohort)

Deterministic `stdin -> stdout` line protocol. Blank lines are ignored. `EXIT`, `QUIT`
and EOF terminate the process with exit code 0. Every invalid input prints exactly
one `ERR <CODE>` line and keeps the loop alive (exit code stays 0).

## Canonical task model

| field | range | notes |
|-------|-------|-------|
| id    | `[A-Za-z0-9_]{1,12}` | unique key |
| day   | 0..6 | integer weekday bucket |
| start | 0..1439 | minute of day |
| dur   | 1..720 | minutes |
| pri   | 1..5 | 5 = highest |
| state | pending / done / skipped | default pending |

A task occupies the half-open interval `[start, start+dur)`. Two tasks on the same
day conflict when their intervals intersect. `skipped` tasks still occupy space and
still conflict.

## Commands

* `REGISTER id=<s> day=<i> start=<i> dur=<i> pri=<i>`
  -> `OK REGISTER <id> day=<d> start=<s> end=<e> pri=<p>`
* `UPDATE id=<s> [day=<i>] [start=<i>] [dur=<i>] [pri=<i>] [state=<pending|done|skipped>]`
  at least one mutable field is required
  -> `OK UPDATE <id> day=<d> start=<s> end=<e> dur=<u> pri=<p> state=<st>`
* `REMOVE id=<s>` -> `OK REMOVE <id>`
* `PLAN day=<i> [limit=<1..10>]` (default 3)
  Selects non-skipped tasks of the day ordered by `pri desc, dur asc, start asc, id asc`,
  takes the first `limit`, then packs them back-to-back from the earliest selected
  `start`; `score = (sum(pri) * 100) // count`.
  -> `OK PLAN day=<d> count=<n> total=<t> finish=<f> score=<s>` and one
  `SLOT <i> <id> at=<at> dur=<u> pri=<p>` line per packed task (1-based).
* `REPORT [day=<i|all>]` (default all)
  Capacity is `480` minutes per distinct day in scope.
  `util = (done_minutes * 10000) // capacity`, `eff = (done * 10000) // count`,
  `median` = lower-middle median (even counts average with floor division),
  `p90` = nearest-rank 90th percentile of durations (index `ceil(0.9*n)-1`).
  -> `OK REPORT scope=<all|d<d>> count=<c> minutes=<m> done=<dn> pending=<pn> skipped=<sk> util=<u> median=<md> p90=<p9> eff=<e>`
  (all-zero counters form when the scope is empty).
* `ROLLBACK n=<1..50>` undoes the last `n` mutations (fewer when the journal is short).
  -> `OK ROLLBACK requested=<k> applied=<a> size=<n>`
* `LEADERBOARD [k=<1..10>] [day=<i|all>]` (default k=3, all days)
  Task score: done `pri*100 + dur//10`, pending `pri*10`, skipped `0`; day score is
  the sum. Ranked by `score desc, day asc`.
  -> `OK LEADERBOARD count=<c>` then `RANK <i> day=<d> score=<s> done=<dn> total=<tn>`.
* `EXIT` / `QUIT` terminate.

## Error codes

`ARG_MISSING` (required key absent), `ARG_SYNTAX` (malformed token, duplicate key,
unknown key), `ARG_TYPE` (non-integer or bad id / bad state token), `RANGE` (value
outside its allowed interval), `DUP_ID`, `CONFLICT`, `NOT_FOUND`, `UNKNOWN_CMD`.

Validation order: token syntax -> required keys -> id format -> integer decoding ->
range checks -> duplicate id -> interval conflict. `ERR` lines always precede recovery
commands and never abort the session.
