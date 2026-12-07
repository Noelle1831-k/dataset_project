# Route Finder - Model B specification

A line-oriented directed road-network engine. Read commands from stdin, write one or more
result lines to stdout, ignore blank lines, and terminate on EOF or `EXIT` / `QUIT`.

Names (road ids and nodes) match `[A-Za-z][A-Za-z0-9_]{0,15}` and are case-sensitive.
Integers are unsigned decimal integers; invalid tokens or out-of-range values are errors.
Every failure prints exactly one `ERR <CODE>` line and leaves state unchanged; all errors
still exit with process status 0.

## Commands

- `ADD_ROAD <id> <from> <to> <distance> <traffic> <quality>`
  distance 1..100000, traffic 0..100, quality 0..100. Success `OK ADDED <id>`.
- `UPDATE_ROAD <id> <field>=<value> ...` fields distance/traffic/quality, one or more.
  Success `OK UPDATED <id> distance=<d> traffic=<t> quality=<q>`.
- `REMOVE_ROAD <id>` success `OK REMOVED <id>`.
- `INSPECT <id>` success `OK INSPECT <id> from=<f> to=<t> distance=<d> traffic=<t> quality=<q>`.
- `ROUTE <from> <to> <mode>` where mode is `distance`, `time`, or `quality`.
  Edge weights: distance=d; time=d*(100+traffic); quality=d*(101-quality).
  Minimise total weight, then hop count, then lexicographic road-id sequence.
  Success `OK ROUTE <from> <to> <mode> cost=<c> distance=<sumd> hops=<h> path=A>B>C`.
- `FILTER [from=<node>] [to=<node>] [min_quality=<n>] [max_traffic=<n>] [limit=<n>]`
  defaults 0, 100, 5. Inclusive bounds; limit 1..50. Sort quality desc, traffic asc,
  distance asc, id asc. Emit `OK FILTER count=<n>` then `ROAD id from to distance traffic quality`.
- `LEADERBOARD <mode> <limit>` mode `quality|speed|efficiency`, limit 1..50.
  Scores: quality=q; speed=100-traffic; efficiency=1000000/(distance*(100+traffic))
  using non-negative integer floor division. Sort score desc, quality desc, traffic asc,
  distance asc, id asc. Emit `OK LEADERBOARD <mode> count=<n>` then
  `RANK <pos> <id> score=<s> quality=<q> traffic=<t>`.
- `ROLLBACK <n>` n 1..1000. Undo the last n successful mutations. n greater than history
  yields `ERR ROLLBACK_RANGE`; empty history yields `ERR EMPTY_JOURNAL`.
  Success `OK ROLLBACK <n> roads=<count>`.
- `REPORT` emits
  `OK REPORT roads=<n> nodes=<n> distance=<sum> avg_quality=<avg> median_traffic=<m> p90_traffic=<p> top=<id>`
  avg quality is floor mean; median traffic is the lower median; p90 uses nearest-rank;
  top quality road breaks ties by id, or `-` when empty.
- `EXIT` / `QUIT` stop without output.

## Error codes

`BAD_ARG`, `BAD_ID`, `BAD_FIELD`, `BAD_MODE`, `DUP_ID`, `NOT_FOUND`, `NO_ROUTE`,
`ROLLBACK_RANGE`, `EMPTY_JOURNAL`, `UNKNOWN_CMD`.
