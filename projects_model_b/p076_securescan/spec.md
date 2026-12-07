# SecureScan — Model-B CLI Contract

Line protocol on stdin/stdout. Blank lines are ignored. `EXIT` or `QUIT` or EOF
terminates with status 0. Invalid input prints one `ERR <CODE>` line and never
aborts the session.

## Commands (7 domain verbs)

- `REGISTER <id> <target> <risk> <category> <size_kb>`
  id is 1-16 chars from `A-Za-z0-9_-`; target is 1-24 chars from `A-Za-z0-9._/-`;
  risk 0..1000; size_kb 0..1048576; category in malware, ransomware, pup,
  integrity, suspicious. Duplicate ids yield `ERR DUP_ID`.
  Reply: `OK REGISTER <id> risk=<r> threat=<t> severity=<SEV>`
- `UPDATE <id> risk=<n>|status=<S> [...]`
  At least one key. Status in OPEN, QUARANTINED, IGNORED, CLEARED.
  `QUARANTINED` requires risk >= 600 (`ERR POLICY`); `CLEARED` is terminal.
  Reply: `OK UPDATE <id> risk=<r> status=<S> threat=<t>`
- `REMOVE <id>` -> `OK REMOVE <id> total=<n>`
- `FILTER [risk>=N|risk>N|risk<=N|risk<N|risk=N|category=<c>|status=<S>]`
  Sorted by risk desc then id asc. Each `REC <id> <target> <risk> <status>
  <threat> <severity>`, then `TOTAL <n>`.
- `REPORT` -> `STATS count=<n> open=<o> quarantined=<q> critical=<c>
  mean=<m> median=<md> p90=<p> top=<category|NONE>`
- `REPORT <id>` -> `REPORT <id> target=<t> risk=<r> threat=<t> severity=<SEV>
  status=<S> size=<n> pct=<0..999> autoq=<0|1>`
- `LEADERBOARD [k]` (default 10, k 1..50) -> `LEADERBOARD n=<shown>` then
  `RANK <pos> <id> <threat> <severity>` sorted threat desc, risk desc, id asc.
- `ROLLBACK [n]` (default 1) -> restores the last n mutations in LIFO order.
  `ERR RANGE` when n exceeds journal depth; state is untouched then.
  Reply: `ROLLBACK n=<n> restored=<m> remaining=<depth>`

## Arithmetic (exact integers only)

- weight: malware 4, ransomware 5, pup 2, integrity 3, suspicious 2
- threat = (risk * weight * 2) // 5, range 0..2000
- severity: >=800 CRITICAL, >=600 HIGH, >=400 MEDIUM, >=100 LOW, else CLEAN
- autoq = 1 iff category in {malware, ransomware} and risk >= 600
- mean = sum(risk) // count; median = middle or (a+b)//2 for even count
- p90 = ascending risk at index ((count*90 + 99)//100) - 1, clamped
- pct = 1000 * (#entities with smaller threat) // count

## Error codes

SYNTAX, BAD_ARG, BAD_ID, BAD_TARGET, BAD_RISK, BAD_CATEGORY, BAD_SIZE,
BAD_STATUS, BAD_FIELD, BAD_OP, BAD_K, DUP_ID, NO_ID, POLICY, RANGE, UNKNOWN.

## Modules

`lexer` tokenizes and validates scalars; `domain` holds entities/constants;
`registry` is the indexed store with counters; `ops` applies policy rules;
`journal` keeps snapshots and replays rollback; `search` filters and sorts;
`metrics` computes rollups and formats; `main` routes the command table.
