# Security Monitor (Model-B cohort)

Headless line-protocol engine. Reads stdin, writes stdout, ignores blank lines,
exits `0` on `EXIT`, `QUIT` or EOF. All numeric state is exact integer arithmetic.

## Entities

A `FLOW` is `id, src, dst, proto, bytes, port, score, severity, alert`.
Ids are 1..16 chars of `[A-Za-z0-9_-]`. IPs are four dot-separated decimal
octets `0..255`. Proto is one of `icmp`, `tcp`, `udp`. `bytes` is `0..1000000000`,
`port` is `1..65535`.

## Threat score

    volume  = min(4000, (bytes // 1024) * 3)
    portpts = 30 if port < 1024 else (10 if port >= 49152 else 0)
    svcpts  = 150 if port in (22, 23, 445, 3389) else 0
    score   = min(10000, base[proto] + volume + portpts + svcpts)

`base` = tcp 20, udp 12, icmp 8. Severity bands: `>=3000 CRITICAL`,
`>=1500 HIGH`, `>=600 MEDIUM`, else `LOW`. `alert = 1` when `score >= 1500`.

## Commands (keys are lowercase, order-free, no duplicates)

- `REGISTER id=<id> src=<ip> dst=<ip> proto=<p> bytes=<n> port=<n>`
  -> `OK REGISTER id=<id> score=<n> severity=<SEV> alert=<0|1>`; duplicate id -> `ERR DUPLICATE`.
- `UPDATE id=<id> bytes=<n>` -> `OK UPDATE id=<id> bytes=<n> score=<n> severity=<SEV> alert=<0|1>`.
- `REMOVE id=<id>` -> `OK REMOVE id=<id> remaining=<n>`.
- `ROLLBACK` (no args) -> `OK ROLLBACK action=<cmd> id=<id> depth=<n>`, where `depth`
  is the number of snapshots still available. Empty -> `ERR EMPTY_JOURNAL`.
- `FILTER [proto=<p>] [min_score=<n>] [max_score=<n>] [sort=score|bytes|id]
  [order=asc|desc] [limit=<n>]` -> one `FLOW ...` line per shown match, then
  `TOTAL matched=<m> shown=<s>`. Primary key honours `order`; deterministic
  tie-break is always `id` ascending.
- `LEADERBOARD k=<n>` (1..100) -> `RANK pos=<i> id=<id> score=<n> severity=<SEV>`
  lines sorted score desc, bytes desc, id asc, then `TOTAL ranked=<n>`.
- `REPORT` -> `REPORT flows=.. alerts=.. bytes_total=.. bytes_mean=.. bytes_median=..
  bytes_p95=.. severity=CRITICAL:..,HIGH:..,MEDIUM:..,LOW:.. protos=icmp:..,tcp:..,udp:..`
- `EXIT` / `QUIT` -> no output, exit `0`.

Mean is `bytes_total // flows`; median averages the two middle values with floor
division; p95 uses nearest-rank `rank = (95*n + 99) // 100`, index `rank-1`.

## Errors

`ERR SYNTAX` (missing keys, malformed token, unexpected positional token),
`ERR BAD_ARG` (bad value, unknown/extra key), `ERR UNKNOWN_CMD`,
`ERR DUPLICATE`, `ERR NOT_FOUND`, `ERR EMPTY_JOURNAL`. Errors never abort the
loop and always yield exit code `0`.

## Journal

Every successful `REGISTER`, `UPDATE` and `REMOVE` pushes a deep snapshot of the
flow table plus its action label before mutating. `ROLLBACK` pops the newest
snapshot and restores it; the rollback itself is not journaled.
