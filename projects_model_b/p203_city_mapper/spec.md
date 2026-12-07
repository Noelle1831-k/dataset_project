# City Mapper Model-B Specification

City Mapper is a headless transportation network engine. It reads one command per
line from stdin and writes canonical result lines to stdout. Blank lines are
ignored. Commands use positional verbs followed by `key=value` fields. Every
invalid input produces `ERR <CODE>` and the process continues with exit status 0.

## Entities

Stations: `id` (short canonical identifier), `zone` (1..10), `hub` (0 or 1).
Routes: `id`, `from` and `to` station ids, `mode` in `walk|cycle|bus|rail`,
`minutes` (1..1440), `distance` (1..100000), `fare` (0..100000),
`emission` (0..100000), `traffic` basis points (0..5000), `status` in
`open|closed` (default `open`).

A route requires both endpoint stations to exist. Removing a station also
cascades removal of incident routes. Traffic surcharges are exact integer
ceilings: `effective = ceil(minutes * (10000 + traffic) / 10000)`.

## Commands

- `REGISTER entity=station id=.. zone=.. hub=..`
- `REGISTER entity=route id=.. from=.. to=.. mode=.. minutes=.. distance=.. fare=.. emission=.. [traffic=..]`
- `UPDATE id=.. [minutes=..] [traffic=..] [status=..] [fare=..] [distance=..] [emission=..]`
- `REMOVE id=..`
- `PLAN from=.. to=.. preference=fast|cheap|green`
- `FILTER [id=..] [mode=..] [from=..] [to=..] [status=..] [min_minutes=..] [max_minutes=..] [min_fare=..] [max_fare=..] [sort=minutes|fare|distance|id] [order=asc|desc] [limit=..]`
- `REPORT [scope=network] [mode=..] [from=..] [status=..] [min_minutes=..] [max_minutes=..] [sort=..] [limit=..]`
- `ROLLBACK steps=..`
- `EXIT` or `QUIT`

`PLAN` finds a minimum-cost path over open routes using Dijkstra's algorithm.
The preference cost is effective minutes (`fast`), fare (`cheap`), or emission
(`green`). Ties break on effective minutes, fare, hops, route-id path string,
and station path string, all in ascending order. Output:

`OK PLAN mode=<pref> cost=<cost> minutes=<total> fare=<total> hops=<n> path=S1|R1|S2|...`

`FILTER` prints a `FILTER count=N` header followed by canonical station/route
rows. `REPORT` prints route/station counts and integer aggregates: floor mean,
lower median, nearest-rank p90, and summed fare, distance, and emission.

Journal snapshots are taken after every successful mutation. `ROLLBACK steps=N`
restores the registry to N snapshots back and discards the rolled-back suffix.

## Errors

`ERR SYNTAX` malformed line/token, `ERR ARG` missing or out-of-range field,
`ERR UNKNOWN_CMD` unrecognized verb, `ERR DUPLICATE` duplicate id,
`ERR NOT_FOUND` missing entity or endpoint, `ERR EMPTY` impossible rollback,
`ERR NO_ROUTE` no connected open path.
