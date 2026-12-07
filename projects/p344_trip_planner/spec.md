# Trip Planner Line Protocol

Input is UTF-8 stdin, one command per line. Blank lines are ignored. `QUIT` or EOF exits 0.
All money values are integer cents, times are integer minutes, distances are integer kilometres.

## Commands

- `ADD id from to distance minutes cost traffic`
  Creates a directed route. `id` 1..999999, city tokens are non-empty ASCII alphanumerics (max 12), distance 1..10000, minutes 1..100000, cost 0..10000000, traffic 0..100.
  Replies `OK ADD id`.
- `UPDATE id field value`
  Fields: `distance`, `minutes`, `cost`, `traffic`. Same ranges. Replies `OK UPDATE id`.
- `DEL id` removes an existing route and replies `OK DEL id`.
- `UNDO` reverses the most recent successful ADD/UPDATE/DEL. Replies `OK UNDO OP id`; empty history replies `ERR EMPTY_HISTORY`.
- `LIST from to` prints `LIST n` then zero or more `R id from to distance minutes cost traffic` lines sorted by id.
- `PLAN from to mode` finds a shortest directed path. Modes and integer edge weights are:
  `short = minutes * (100 + traffic)`, `cheap = cost * 100 + minutes`, `calm = traffic * 100 + minutes`.
  Ties resolve by fewer hops, then lexicographically smaller route-id sequence.
  Reply `PLAN weight minutes cost hops id,id,...` or `ERR NO_PATH`/`ERR SAME_CITY`.
- `RANK k mode` prints `RANK n` and up to k `S position id score` lines. Modes use the per-route edge score above; ascending score then ascending id.
- `STATS` prints `STATS routes total_distance floor_mean_minutes median_minutes total_cost max_traffic`.
  Median of zero routes is 0; for an even count the lower-middle value is used.

Invalid syntax replies `ERR ARG`, bad ranges `ERR RANGE`, duplicate ids `ERR DUP_ID`,
unknown ids `ERR NOT_FOUND`, bad update fields `ERR FIELD`, unknown commands `ERR UNKNOWN`.
Every error keeps the process alive and exits 0 at end of input.
