# p437_transportation_planner — CLI Specification

A deterministic stdin/stdout line-protocol engine for planning multi-modal transit
itineraries. All money values are integer cents; all durations are integer minutes.
No floating point is used anywhere, so results are identical in every language.

## Entity: route

`id, mode in {BUS, TRAIN, CAR, WALK}, src, dst, dist (km), dur (min), cost (cents)`

Validation ranges: `1 <= dist <= 100000`, `1 <= dur <= 100000`,
`0 <= cost <= 1000000`. Node codes and ids are ASCII alphanumeric strings of
length 1..12 (ids 1..16). `src != dst`.

## Commands

| Command | Syntax | Success output |
|---|---|---|
| ADD | `ADD id mode src dst dist dur cost` | `OK ADD id` |
| UPD | `UPD id dist dur cost` | `OK UPD id dist dur cost` |
| DEL | `DEL id` | `OK DEL id` |
| PLAN | `PLAN src dst max_min budget` | `OK PLAN hops cost dur path` |
| RANK | `RANK mode k` | `OK RANK n id:score,...` |
| STATS | `STATS mode` | `OK STATS mode count tdist tdur tcost mean median outliers` |
| UNDO | `UNDO` | `OK UNDO kind id` |
| HIST | `HIST` | `OK HIST n kind:id,...` (most recent first) |

`mode` for RANK/STATS accepts `ALL` or one of the four modes.

## Error codes (printed on stdout, exit code stays 0)

`ERR ARG`, `ERR MODE`, `ERR RANGE`, `ERR DUP`, `ERR NOENT`, `ERR EMPTY`,
`ERR NO_ROUTE`, `ERR CMD`.

## Semantics

- **PLAN** performs a bounded depth-first label search over directed route edges
  `src -> dst`, up to 8 hops, pruning partial itineraries whose accumulated
  duration exceeds `max_min` or whose accumulated cost exceeds `budget`.
  Among all feasible simple paths it keeps the lexicographic minimum of
  `(cost, duration, hops, path_string)`. `src == dst` yields `OK PLAN 0 0 0 -`.
- **RANK** score is `(dist * 1000) // dur` (integer metres per minute). Ordering:
  higher score first, then lower cost, then ascending id. Only the first `k`
  entries are printed.
- **STATS** computes `count, total_dist, total_dur, total_cost`, integer floor
  mean `total_cost // count`, lower median of sorted costs `costs[(count-1)//2]`,
  and outliers where `cost * count > 2 * total_cost` (strict).
- **UNDO** rolls back the most recent successful ADD/UPD/DEL. ADD is undone by
  removal, UPD by restoring the previous numeric triple, DEL by re-inserting the
  full saved route. The history stack holds at most 32 entries (oldest dropped).
- Blank lines are ignored. `QUIT` or EOF terminates with exit code 0.
