# Traffic Optimizer (Model B)

Deterministic stdin/stdout line protocol. Blank lines ignored. `EXIT`, `QUIT`, or EOF exits 0.
Invalid input prints `ERR <CODE>` and keeps running.

## Commands
- `REGISTER id=<id> from=<node> to=<node> distance=<m> base=<minutes> lanes=<n>`
  Adds a directed road. Integers are positive; ids match `[A-Za-z0-9_-]{1,16}`.
- `UPDATE id=<id> flow=<vph> accidents=<n> closed=<0|1>`
  Updates traffic. Congestion uses basis points: `flow*10000/(lanes*1800)` capped at 20000.
  Effective minutes = base + floor(base*bps/10000) + accidents*8. Closed roads are not routable.
- `REMOVE id=<id>`
- `ROUTE from=<node> to=<node> mode=<fastest|shortest|balanced>`
  Dijkstra over open directed roads. Path ties compare (cost,distance,minutes,road-id path).
- `FILTER status=<open|closed|all> [min_flow=<n>]`
  Lists matching roads sorted by id.
- `REPORT`
  Integer road statistics plus the three most congested open roads.
- `ROLLBACK steps=<n>`
  Restores the snapshot preceding each of the last n successful mutations.

## Canonical output
`OK ...` lines use stable key=value fields, comma-free ids, and `-` for an absent path.
Errors: `ERR SYNTAX`, `ERR ARG`, `ERR EXISTS`, `ERR NOT_FOUND`, `ERR NO_ROUTE`, `ERR NO_HISTORY`.
