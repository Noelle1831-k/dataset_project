# Travel Navigator — line protocol specification

The engine reads one command per line from stdin and writes canonical result lines to
stdout. Blank lines are ignored. `EXIT` or end-of-file terminates with status 0. All
numbers are non-negative integers and all arithmetic is exact.

## Commands

- `ADD id=<id> from=<place> to=<place> mode=<MODE> minutes=<n> km=<n> cost=<n> safety=<0..100>`
  Adds a directed travel leg. IDs and place names are 1..20 alphanumeric, `_` or `-`.
  Modes are `WALK`, `BUS`, `METRO`, `TAXI`, `BIKE`. Bounds: minutes 1..1440,
  km 1..10000, cost 0..100000, safety 0..100.
  Success: `OK ADD id=<id> from=<from> to=<to> mode=<MODE> minutes=<n> km=<n> cost=<n> safety=<n>`.
  Errors: `ERR DUPLICATE`, `ERR ARG`, `ERR FIELD`, `ERR MODE`, `ERR BOUNDS`.
- `UPDATE id=<id> [minutes=<n>] [km=<n>] [cost=<n>] [safety=<n>] [mode=<MODE>]`
  Atomically updates one or more attributes. At least one attribute is required.
  Success: `OK UPDATE id=<id> minutes=<n> km=<n> cost=<n> safety=<n> mode=<MODE>`.
  Errors: `ERR NOT_FOUND`, `ERR ARG`, `ERR FIELD`, `ERR MODE`, `ERR BOUNDS`.
  A failed update never changes the route or the journal version.
- `REMOVE id=<id>`
  Removes an existing route. Success: `OK REMOVE id=<id>`. Errors: `ERR ARG`,
  `ERR NOT_FOUND`.
- `PLAN from=<place> to=<place> [mode=<MODE>]`
  Finds a minimum-minute directed path. Ties are broken by fewest legs, then
  lexicographically by the ordered sequence of route IDs. All legs must use the
  optional mode when supplied. Endpoints must differ.
  Success starts `OK PLAN from=<from> to=<to> minutes=<n> km=<n> cost=<n> hops=<n>`,
  followed by one `LEG n id=... from=... to=... mode=... minutes=... km=... cost=...
  safety=...` line per leg, then one `STATS ...` line.
  Errors: `ERR ARG`, `ERR MODE`, `ERR NO_ROUTE`.
- `FILTER [mode=<MODE>] [max_minutes=<n>] [min_safety=<0..100>] [sort=<id|minutes|km|cost|safety|mode>] [limit=<1..100>]`
  Selects matching routes and sorts ascending, with route ID as a final tie-break.
  Success starts `OK FILTER matched=<n> shown=<n>`, followed by `ROUTE ...` lines
  and one `STATS ...` line. Errors: `ERR ARG`, `ERR FIELD`, `ERR MODE`,
  `ERR BOUNDS`.
- `ROLLBACK version=<n>`
  Restores the route registry to the state after the first `n` successful mutations.
  Version 0 is the empty registry. Later mutations truncate history after the selected
  version. Success: `OK ROLLBACK version=<n> count=<n>`.
  Errors: `ERR ARG`, `ERR BOUNDS`, `ERR VERSION`.
- `EXIT` prints `OK EXIT` and terminates.

## Error and number policy

Unknown commands produce `ERR COMMAND`; malformed `key=value` input produces
`ERR SYNTAX`. Every rejected input produces exactly one `ERR` line and the process
continues. Duplicate keys, missing required keys, and unsupported keys are rejected.
EOF and `EXIT` always return process status 0.

## Formatting

`STATS count=<n> total_minutes=<n> total_km=<n> total_cost=<n> mean_minutes=<n>
median_minutes=<n> p90_minutes=<n> min_minutes=<n> max_minutes=<n>`.
Mean uses floor division, median averages the two middle values with floor division,
and p90 uses the nearest-rank rule `ceil(9*n/10)`.
