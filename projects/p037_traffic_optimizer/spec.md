# Traffic Optimizer — line protocol specification

All input is ASCII lines on stdin. Blank lines are ignored. The process exits 0 on
end-of-file or a bare `QUIT` line. Any bad request is answered by one `ERR <CODE>`
line and processing continues. Every numeric value, including route costs, is a
non-negative integer. Roads are directed; parallel roads are allowed.

## Commands

- `ADD <road_id> <from> <to> <distance_m> <speed_kph> <congestion> <accidents>`
  Creates a directed road. IDs are unique among active roads. Ranges: id 1..100000,
  nodes 1..1000, distance 1..1000000, speed 1..1000, congestion 0..10, accidents
  0..20. Success: `OK ADD <road_id>`.
- `UPDATE <road_id> <congestion> <accidents>`
  Changes live traffic data. Ranges as above. Success: `OK UPDATE <road_id>`.
- `DEL <road_id>` Deletes an active road. Success: `OK DEL <road_id>`.
- `UNDO` Reverts the most recent ADD/UPDATE/DEL. Success: `OK UNDO <ACTION>`.
- `ROUTE <from> <to> <fastest|shortest|balanced>`
  Prints `ROUTE <cost> <distance_m> <time_s> <path>` where path nodes are joined by
  `>` (for example `1>4>9`). A same-node route is `ROUTE 0 0 0 <node>`.
- `ALT <from> <to> <mode>` Prints `ALT <count>` followed by zero to two route
  records, each formatted ` <cost> <distance_m> <time_s> <path>`. Alternatives are
  obtained by temporarily removing each road of the best path, rerunning the
  search, deduplicating node paths, then ranking by cost, edge count, path.
- `LIST <from> <max_congestion>` Prints `LIST <count>` then one
  `ROAD <id> <to> <distance_m> <speed_kph> <congestion> <accidents>` line per
  outgoing active road. Rows are sorted by congestion, accidents, distance, id.
- `STATS` Prints
  `STATS <roads> <total_distance> <avg_congestion_bp> <max_congestion> <accident_roads> <total_accidents>`
  where `avg_congestion_bp = total_congestion * 10000 // roads` (0 when empty).

## Cost model

For a road with distance `d`, speed `s`, congestion `c`, and accidents `a`:

```
effective_speed = max(1, s * (10 - c) // 10)
time_s = (d * 3600 + effective_speed - 1) // effective_speed + 300 * a
cost_fastest = time_s
cost_shortest = d
cost_balanced = 100 * d + time_s
```

Dijkstra tie-breaking is deterministic: lower cost, then fewer roads, then the
lexicographically smaller node path. All arithmetic is integer.

## Error codes

`ERR ARGS` (wrong token count or non-integer), `ERR RANGE` (out-of-domain integer),
`ERR DUP` (active road id already exists), `ERR NOTFOUND` (missing road),
`ERR MODE` (unknown preference), `ERR NOPATH` (unreachable destination),
`ERR EMPTY` (nothing to undo), `ERR LIMIT` (road capacity), `ERR CMD` (unknown
command).
