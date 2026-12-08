# p344_trip_planner — Model B

Line-oriented route planning engine. Commands are case-insensitive; blank lines are ignored;
`EXIT`, `QUIT`, or EOF terminates with status 0. Tokens are 1..32 ASCII alphanumerics,
underscore, or hyphen. Integers are decimal and range checked. All errors print one `ERR <CODE>`
line and processing continues.

## Commands

- `REGISTER id origin destination distance_km duration_min cost_cents mode transfers`
  Adds a route. Modes: `CAR BUS TRAIN BIKE WALK FERRY`. Bounds: distance/duration 1..100000,
  cost 0..10000000, transfers 0..20. Output `OK REGISTER <id>`.
- `UPDATE id key=value ...` Updates one or more of `distance,duration,cost,mode,transfers`.
  Parsing is atomic. Output `OK UPDATE <id>`.
- `REMOVE id` Deletes a route and journals the prior value. Output `OK REMOVE <id>`.
- `FILTER [key=value ...]` Keys: `origin destination mode max_cost max_time min_distance
  sort limit`. Sort is `score|time|cost|distance|id` (score descending, others ascending,
  id ascending tie-break). Limit defaults 5, range 1..50. Emits `ROUTE id=.. from=.. to=..
  km=.. min=.. cost=.. mode=.. xfers=.. score=..` or `NONE`.
- `PLAN origin destination budget_cents max_minutes [limit]` Ranks feasible routes by score
  descending, duration/cost/id ascending; limit defaults 3, range 1..10. Emits
  `PLAN rank id=.. score=.. min=.. cost=.. mode=..` or `NONE`.
- `ROLLBACK steps` Replays the last successful mutations in reverse. Output
  `OK ROLLBACK <steps>`; `ERR EMPTY` when history is exhausted.
- `REPORT` Emits `REPORT count=.. avg_cost=.. avg_min=.. median_min=.. max_km=.. best=..`
  using non-negative floor division; `best=NONE` when empty.

Score: `10000 - 4*duration - cost//50 - 180*transfers - mode_penalty`, clamped to 0..10000.
Penalties: CAR 500, BUS 200, TRAIN 100, BIKE 0, WALK 50, FERRY 300.
