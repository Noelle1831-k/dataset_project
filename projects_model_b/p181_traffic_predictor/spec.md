# Traffic Predictor (Model B)

Integer-only, deterministic line protocol. Commands are case-insensitive; identifiers and
corridor names are case-sensitive byte strings. Blank lines are ignored. `EXIT` or `QUIT`
ends the loop with status 0. Every invalid request prints exactly one `ERR CODE` line and
does not mutate state.

## Commands

- `REGISTER <id> <corridor> <length_m> <freeflow_kph> <capacity_vph> <volume_vph>`
  validates id/corridor (1..24 alphanumeric/`_`/`-`), length 100..100000, freeflow 5..120,
  capacity 100..10000, volume 0..50000. Duplicate ids are rejected with `ERR DUPLICATE_ID`.
  Output: `OK REGISTER id=<id> corridor=<corridor>`.
- `UPDATE <id> <field> <value>` changes one field. Fields: `volume` (0..50000),
  `capacity` (100..10000), `freeflow` (5..120), `status` (`OPEN`/`CLOSED`). Output:
  `OK UPDATE id=<id> field=<field> value=<value>` using canonical uppercase status.
- `PREDICT <id> <hour>` forecasts at hour 0..23. Hour demand multipliers are fixed basis
  points. Output includes speed, integer travel seconds, delay seconds, demand and level.
- `FILTER <corridor> <hour> <max_delay_sec>` scans open segments in a corridor and reports
  ids with delay at or below the bound, sorted by id.
- `LEADERBOARD <hour> <k>` ranks open segments by delay descending then id ascending.
- `REPORT <hour>` reports open/closed counts, cumulative severe-prediction alerts, and
  integer delay statistics for all open segments at that hour.
- `ROLLBACK <steps>` restores the state before the most recent N mutations. Output counts
  the snapshots actually restored.

## Forecast model

`demand = volume * hour_factor // 100`. Congestion ratio is `demand * 10000 // capacity`.
Below capacity speed equals freeflow; otherwise `speed = max(5, freeflow * capacity // demand)`.
Travel and freeflow seconds are `length_m * 3600 // (kph * 1000)`, floored at 1. Delay is
the non-negative difference. Levels: FREE (<6000 bps), LIGHT (<9000), MODERATE (<11000),
HEAVY (<14000), SEVERE otherwise. A SEVERE prediction increments the rollback-aware alert
counter.

Errors: `ERR BAD_ARITY`, `ERR BAD_ID`, `ERR BAD_INT`, `ERR BAD_RANGE`, `ERR BAD_FIELD`,
`ERR BAD_STATUS`, `ERR DUPLICATE_ID`, `ERR NOT_FOUND`, `ERR SEGMENT_CLOSED`,
`ERR NO_HISTORY`, `ERR UNKNOWN_COMMAND`.
