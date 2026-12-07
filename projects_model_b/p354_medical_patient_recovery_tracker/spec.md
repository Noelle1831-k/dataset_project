# Medical Patient Recovery Tracker (Model-B cohort)

Headless stdin -> stdout line protocol. Blank lines are ignored; `EXIT`/`QUIT`/EOF stop with exit code 0.
All arithmetic is exact integer math; no floating point is used anywhere.

## Commands

`REGISTER id=<pid> name=<label> plan=<basic|plus|intensive> baseline=<0..800>`
  Creates an active patient with an empty milestone log. `ERR DUP_ID` when the id exists.

`MILESTONE id=<pid> kind=<med|pt|appt> points=<0..200>`
  Appends a milestone. Scores are weighted by kind (med=100, pt=120, appt=105) and
  floored: `weighted // 100`. Requires status `active` or `on_hold`; `discharged` yields `ERR LOCKED`.

`UPDATE id=<pid> status=<active|on_hold|discharged>`
  Changes status. `discharged` is terminal, so transitions out of it yield `ERR LOCKED`.

`REPORT id=<pid>`
  Emits `REPORT id=<pid> status=<s> plan=<p> score=<n> adherence_bps=<n> milestones=<n> last_kind=<k|none> trend=<rising|flat|falling|none> band=<strong|steady|guarded|critical>`.

`FILTER [status=<s>] [plan=<p>] [min_score=<0..1000>] [kind=<k>] [sort=<score|id|name>] [k=<n>]`
  Filters live patients and prints `FILTER count=<n> mean=<n> median=<n> max=<n>` then one `ROW ...` line per match.

`LEADERBOARD k=<1..50>`
  Prints `LEADERBOARD count=<n> mean=<n>` then `RANK <pos> <pid> <score> <band>` sorted by score desc, id asc.

`ROLLBACK [id=<pid>] [steps=<1..99>]`
  Reverts the most recent journal events (patient-scoped when `id` is given), restoring snapshots.

## Scoring

`score = min(1000, baseline + sum(points_i * weight(kind_i)) // 100)`
`adherence_bps = min(10000, weighted * 10000 // target(plan))`

## Error codes

`ERR SYNTAX`, `ERR ARG`, `ERR RANGE`, `ERR UNKNOWN_CMD`, `ERR DUP_ID`, `ERR NOT_FOUND`,
`ERR LOCKED`, `ERR EMPTY`. Every error prints one line and keeps exit code 0.
