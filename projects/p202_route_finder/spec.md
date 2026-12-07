# Route Finder Specification

Input is a whitespace-token line protocol. Blank lines are ignored; `QUIT` or EOF exits 0.
Unknown or invalid commands print `ERR <CODE>` and processing continues.

## Commands
- `ADD_ROAD <id> <a> <b> <distance> <traffic> <quality>`: add an undirected road.
- `UPDATE_ROAD <id> <distance> <traffic> <quality>`: replace road metrics.
- `DELETE_ROAD <id>`: remove a road.
- `ROUTE <a> <b>`: least-cost path using cost = distance*(10000+(traffic-1)*600+(10-quality)*400)/10000, floor division.
- `RANK <k> <min_quality> <max_traffic>`: top roads satisfying filters.
- `STATS`: aggregate network statistics.
- `UNDO`: restore the state before the latest successful mutation.

IDs match `[A-Za-z0-9_]{1,16}`. Nodes are integers 1..9999; distance 1..1000000;
traffic and quality 1..10; at most 2000 roads. Ties in routing use total cost, then
hop count, then lexicographically smallest node sequence. Rank score is
`quality*100 + (10-traffic)*50`; ties use shorter distance then ascending id.

## Outputs
`OK ADD|UPDATE|DELETE <id>`; `UNDO <OP> <id>`; `ROUTE <cost> <hops> <nodes...>`;
`RANK <count>` followed by `<pos> <id> <score> <distance> <traffic> <quality>`;
`STATS roads=<n> nodes=<n> total_distance=<n> avg_distance=<n> min_distance=<n> max_distance=<n> incidents=<n> components=<n>`.
Errors: `BAD_ARGS`, `UNKNOWN`, `DOMAIN`, `DUPLICATE`, `NOT_FOUND`, `NO_ROUTE`, `LIMIT`, `EMPTY`.
