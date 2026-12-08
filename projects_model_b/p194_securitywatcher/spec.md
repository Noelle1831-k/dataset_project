# SecurityWatcher CLI Specification

SecurityWatcher consumes a whitespace-separated line protocol from standard input.
Blank lines are ignored. `EOF`, `EXIT`, and `QUIT` terminate with status 0. Malformed
input prints one `ERR <CODE>` line and processing continues.

## Commands

- `REGISTER id=<id> name=<name> kind=<process|file|log> risk=<0..100>`
  Adds a monitored artifact. IDs are unique. New records are `active`.
- `UPDATE id=<id> [risk=<0..100>] [status=<active|quarantined|removed>] [name=<name>]`
  Applies one or more field changes and records the prior entity snapshot.
- `QUARANTINE id=<id>`
  Sets an existing non-removed entity to `quarantined`; repeated quarantine is an error.
- `ROLLBACK count=<1..1000>`
  Replays the latest state-changing records backwards. Registers are deleted and
  updates are restored. There must be at least `count` journal records.
- `FILTER [status=] [kind=] [min_risk=] [max_risk=] [sort=risk|id|name] [order=asc|desc] [limit=]`
  Defaults: sort=risk, order=desc, no limit, inclusive risk bounds. Output has one
  `ROW ...` line per match followed by `TOTAL n=<count>`. Risk/name ties use id
  ascending; explicit id ordering is applied directly.
- `REPORT`
  Emits aggregate risk metrics in basis points, alert count, and health score.
- `EXIT` and `QUIT` stop successfully.

## Output

Successful mutations return a single `OK <CMD> ...` line. Errors never terminate the
process. The `FILTER` row format is
`ROW id=<id> name=<name> kind=<kind> risk=<risk> status=<status>`.
`REPORT` uses:
`REPORT total=.. active=.. quarantined=.. removed=.. alerts=.. avg_bp=.. median_bp=.. p90=.. health=..`.

Metrics are integer-only. `avg_bp` is floor(sum(risk*100)/n); the even median is the
mean of the two central risks in basis points; `p90` is the nearest-rank 90th
percentile. `health = max(0, 10000 - avg_bp - 250 * active_alerts)` where an alert is
an active record with risk at least 75.
