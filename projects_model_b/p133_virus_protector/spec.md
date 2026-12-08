# Virus Protector — line protocol

Each non-blank stdin line is one command. Tokens are whitespace separated and
commands are case-insensitive; identifiers and zones preserve their spelling.
Output is one or more stdout lines per command. Errors never change state and
print exactly `ERR <CODE>` (`SYNTAX`, `ARG`, `EXISTS`, `NOT_FOUND`, `STATE`,
`POLICY`, or `EMPTY`). `EXIT`/`QUIT` or EOF ends the process with status 0.

## Commands

- `REGISTER <id> <zone> <risk>` — create a monitored artifact. `id` is 1..20
  ASCII alphanumerics/underscore, `zone` is 1..12 uppercase letters, and
  `risk` is an integer 0..10000. Output:
  `OK REGISTER <id> zone=<zone> risk=<risk>`.
- `SCAN <id> <delta>` — apply exposure `delta` (1..5000). Risk is capped at
  10000, `scans` increments, threats increase by `delta // 500`, and risk at or
  above 8500 automatically quarantines an active artifact. Output:
  `OK SCAN <id> risk=<risk> threats=<threats> scans=<scans> status=<status> alert=<0|1>`
  where alert is 1 at risk >= 9000.
- `QUARANTINE <id> ON|OFF` — turn isolation on, or release it when risk <= 7000.
  Bad transitions yield `ERR STATE`; a high-risk release yields `ERR POLICY`.
  Output: `OK QUARANTINE <id> state=<ON|OFF> risk=<risk>`.
- `FILTER STATUS ACTIVE|QUARANTINED`, `FILTER ZONE <zone>`, or
  `FILTER RISK <min> <max>` — print matching rows by ascending id:
  `ROW <id> <zone> <risk> <threats> <status>`, then `COUNT <n>`.
- `LEADERBOARD <k>` — k is 1..20; rank by risk descending, threats descending,
  id ascending. Print `RANK <n> <id> <risk> <threats>` lines and `SHOWN <n>`.
- `ROLLBACK <n>` — restore the last min(n, depth) mutations, where n is 1..50.
  Output `OK ROLLBACK applied=<k> remaining=<depth>`; no history is `ERR EMPTY`.
- `REPORT` — print:
  `REPORT total=... active=... quarantined=...`
  `RISK avg=... median=... p90=... min=... max=...`
  `THREATS total=... high=... zones=...`
  Averages use non-negative integer floor division; even medians use
  `(lower + upper) // 2`; high risk means risk >= 8000.

Failures are atomic: no journal entry or entity change occurs unless the whole
command succeeds. Registrations and scans are reversible via snapshots.
