# TaskTracker Model-B Protocol

## Input / output
One command per line, tokens separated by ASCII whitespace. Blank lines are ignored.
Commands are case-sensitive. `EXIT`, `QUIT`, or EOF terminates with status 0.
Every rejected command prints exactly `ERR <CODE>` and processing continues.
All arithmetic is exact integer arithmetic; no floating point is used.

## Commands
- `REGISTER <id> <title> <priority> <duration> <start>` creates a task.
  `id`: 1..16 chars `[A-Za-z0-9_-]`; `title`: 1..24 same alphabet.
  `priority` 1..5, `duration` 1..480 minutes, `start` 0..1440.
  The interval is `[start, start+duration)` and must fit inside `[0,1440)`.
  No two registered tasks may overlap. Initial progress is 0 (PENDING).
  Success: `OK REGISTERED <id>`.
- `UPDATE <id> <field>=<value>...` changes one or more of `progress`, `priority`,
  `duration`, `start`. Progress is 0..100; status is derived from progress:
  `PENDING` at 0, `ACTIVE` at 1..99, `DONE` at 100. The candidate schedule may
  not overlap another task. Success: `OK UPDATED <id>`.
- `REMOVE <id>` deletes a registered task: `OK REMOVED <id>`.
- `ROLLBACK <n>` restores the state preceding the last `n` successful mutations
  and discards those journal entries. `n` is 1..1000. If fewer than `n` entries
  exist: `ERR EMPTY`. Success: `OK ROLLEDBACK <n>`.
- `FILTER [status=S] [priority=P] [min_priority=P] [min_start=N] [max_start=N]`
  selects tasks. `status` is `ANY`, `PENDING`, `ACTIVE`, or `DONE`. Numeric
  predicates are inclusive. Results are sorted by start ascending, priority
  descending, then id ascending. Output starts with `OK FILTER <count>` and
  then one `TASK ...` line per match.
- `LEADERBOARD <k>` ranks at most `k` tasks (1..100). Score is
  `priority*10000 + progress*100 + (1440 - end)`. Ties break by priority
  descending, start ascending, id ascending. Output starts with
  `OK RANK <count>`, then `RANK rank=<r> ...` lines.
- `REPORT` prints one rollup line: `OK REPORT tasks=<n> pending=<p> active=<a>
  done=<d> total_minutes=<m> avg_progress=<ap> median_duration=<md>
  p90_start=<ps> outliers=<o> utilization_bps=<u>`. Median uses the lower
  middle element; p90 uses nearest-rank; outliers are durations strictly above
  twice the integer mean duration.
- `EXIT` / `QUIT` stop the engine. EOF also stops.

## Error codes
`SYNTAX`, `RANGE`, `BAD_FIELD`, `DUPLICATE`, `NOT_FOUND`, `CONFLICT`, `EMPTY`,
`UNKNOWN`. Invalid commands never mutate state.

## Record formats
`TASK id=<id> title=<title> priority=<p> duration=<d> start=<s> end=<e> progress=<g> status=<S>`
`RANK rank=<r> id=<id> score=<score> progress=<g> status=<S>`
