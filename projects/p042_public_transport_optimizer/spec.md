# Public Transport Optimizer (p042)

Headless stdin -> stdout line protocol engine. Blank lines and `#` comment lines are
ignored. `QUIT` or EOF exit with code 0. Every invalid request prints one `ERR <CODE>`
line and the session continues.

## State

- Stops: unique uppercase id (A-Z, 0-9, `_`, length 1..16), zone 1..99.
- Routes: directed edge with unique id, from-stop, to-stop, integer minutes, fare
  cents, distance units. Capacity: 128 stops, 512 routes, 512 history entries.
- History: inverse-op log used by `UNDO`.

## Commands

| Command | Meaning | Success output |
|---|---|---|
| `STOP_ADD <id> <zone>` | create stop | `OK STOP <id> <zone>` |
| `ROUTE_ADD <id> <from> <to> <min> <fare> <dist>` | create directed route | `OK ROUTE <id>` |
| `ROUTE_UPD <id> <min> <fare> <dist>` | update numeric fields | `OK UPD <id>` |
| `ROUTE_DEL <id>` | delete route | `OK DEL <id>` |
| `PLAN <from> <to> <TIME\|FARE\|DIST> <max_hops>` | optimal journey (0..12 edges) | `PATH <min> <fare> <dist> <hops> <ids joined by +>` (`-` for empty) |
| `QUERY <stop> <max_minutes>` | outgoing departures within bound | `ROUTE <id> <to> <min> <fare> <dist>` per line or `NONE` |
| `RANK <k> <OUT\|IN\|REACH>` | top-k stops, metric desc then id asc | `RANK <id> <value>` per line or `NONE` |
| `UNDO` | revert last successful mutation | `OK UNDO <KIND>` |
| `STATS` | aggregate report | `STATS stops=.. routes=.. zones=.. minutes=.. fare=.. dist=.. avg_fare=.. busiest=.. isolated=..` |

## Planning semantics

Costs are additive integer vectors ordered by the criterion:

- `TIME`: `(minutes, fare, dist, hops)`
- `FARE`: `(fare, minutes, dist, hops)`
- `DIST`: `(dist, minutes, fare, hops)`

An exact-hop layered relaxation finds the lexicographically minimal vector using at
most `max_hops` edges; equal vectors compare the route-id sequence element-wise,
then shorter path first. Unreachable journeys print `ERR NO_PATH`. A journey from a
stop to itself is `PATH 0 0 0 0 -`.

## Error codes

`ARG_COUNT`, `BAD_ID`, `BAD_INT`, `RANGE`, `DUP_STOP`, `DUP_ROUTE`, `NO_STOP`,
`NO_ROUTE`, `SELF_LOOP`, `CAPACITY`, `BAD_METRIC`, `NO_PATH`, `NO_HISTORY`,
`UNKNOWN`.

All arithmetic is integer; averages use floor division of non-negative totals.
