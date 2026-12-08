# Transportation Scheduler (Model B)

A headless stdin/stdout scheduler for multi-modal trips. Each command is one
line; blank lines are ignored. All numeric values are integers, all failures
emit `ERR <CODE>` and leave exit status 0. `EXIT`, `QUIT`, or EOF stop.

## Record fields
`id`, `origin`, `destination`, `mode` (bus|car|rail|walk), `distance_m`,
`duration_min`, `cost_cents`, `seats`.

## Commands
- `REGISTER id=.. origin=.. destination=.. mode=.. distance_m=.. duration_min=.. cost_cents=.. seats=..`
  adds a unique trip. Reply `OK REGISTER <id>`.
- `UPDATE id=.. [mode=..] [duration_min=..] [cost_cents=..] [seats=..]`
  changes at least one mutable field. Reply `OK UPDATE <id>`.
- `REMOVE id=..` deletes a trip. Reply `OK REMOVE <id>`.
- `ROLLBACK steps=<positive>` restores the registry before that many mutations.
  A rollback is not itself journaled. Reply `OK ROLLBACK <steps>`.
- `FILTER [mode=..] [origin=..] [destination=..] [max_duration=..] [max_cost=..]`
  returns count then rows ordered by duration, cost, id.
- `PLAN origin=.. destination=.. max_duration=.. budget_cents=..`
  picks the lowest score `duration_min*100 + cost_cents//100 + mode_penalty`
  where duration and cost are within limits; ties by id. Penalties:
  bus=0, rail=50, car=150, walk=400.
- `REPORT [mode=..]` prints totals, integer mean and lower median cost,
  nearest-rank p90 duration, expensive outliers (cost > 2*mean), and mode counts.

## Error codes
`ERR SYNTAX`, `ERR UNKNOWN_CMD`, `ERR BAD_ARG`, `ERR BAD_FIELD`,
`ERR DUP_ID`, `ERR NOT_FOUND`, `ERR NO_PLAN`, `ERR BAD_ROLLBACK`.
