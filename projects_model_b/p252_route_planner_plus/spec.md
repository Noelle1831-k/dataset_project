# Route Planner Plus (Model B)

Line protocol over stdin/stdout. All numeric values are non-negative integers.
Routes have `mode` (WALK, BUS, CAR), `distance` in metres, `traffic` 0..100,
`cost` in cents. Travel minutes use integer floor arithmetic:
`minutes = (distance * (10000 + traffic * 50)) // (speed * 10000)`,
where speed is WALK=80, BUS=500, CAR=750 metres/minute. Score is
`minutes * 1000 + cost // 50` (lower is better).

Commands:
- `REGISTER id mode=X distance=N traffic=N cost=N`
- `UPDATE id mode=X distance=N traffic=N cost=N` (one or more fields)
- `REMOVE id`
- `INSPECT id`
- `PLAN budget=N [mode=X] [maxdistance=N] [maxtraffic=N] [limit=N]`
- `ROLLBACK n`
- `REPORT`
- `EXIT` or `QUIT` (also EOF)

Success responses begin with `OK`, reads with `ROUTE`/`PLAN`/`REPORT`, and all
bad input returns one `ERR <CODE>` line while the process still exits 0.
