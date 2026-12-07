# CyberDefender line protocol

One command per stdin line; blank lines are ignored. Commands are case-insensitive;
identifiers and sources are ASCII tokens. Numeric values are decimal uint values.

- `REGISTER id=<id> severity=<1..5> confidence=<0..10000> source=<token>`
- `UPDATE <id> [status=OPEN|MITIGATED|IGNORED] [severity=<1..5>] [confidence=<0..10000>] [source=<token>]`
- `REMOVE <id>`
- `ROLLBACK [n]` (default 1)
- `FILTER [status=ANY|OPEN|MITIGATED|IGNORED] [min_severity=<1..5>] [min_confidence=<0..10000>] [source=<token>] [limit=<1..200>]`
- `LEADERBOARD [n]` (default 3)
- `REPORT`
- `EXIT` / `QUIT` / EOF

Risk is exactly `severity * 10000 + confidence`. Rankings are risk descending,
identifier ascending. A critical alert is emitted for an OPEN record with
severity >= 4 and confidence >= 8500. Status transitions are OPEN -> MITIGATED or
IGNORED, MITIGATED/IGNORED -> OPEN, and unchanged status. Every successful mutation
is journaled and one-step rollback restores the exact prior record.
Invalid input prints one `ERR <CODE>` line and processing continues; the process
always exits 0 at EOF/EXIT.

## Output contract

Successful mutations emit exactly one `OK` line:

- `OK REGISTERED id=<id> risk=<risk> status=OPEN`
- `OK UPDATED id=<id> risk=<risk> status=<st> revision=<n>`
- `OK UNCHANGED id=<id> risk=<risk> status=<st> revision=<n>` (no journal entry)
- `OK REMOVED id=<id>`
- `OK ROLLBACK applied=<n> remaining=<n>`

A qualifying OPEN record (severity >= 4 and confidence >= 8500) additionally emits
`ALERT CRITICAL id=<id> severity=<s> confidence=<c> risk=<risk>` on registration or
update. `FILTER` emits `OK FILTER count=<n>` followed by
`THREAT id=... severity=... confidence=... status=... source=... risk=... revision=...`
rows sorted by risk descending then id ascending. `LEADERBOARD` emits
`OK LEADERBOARD count=<n>` and `RANK <r> id=<id> risk=<r> severity=<s> confidence=<c>`
for OPEN records only. `REPORT` emits one line with total, status counts, critical
count, integer mean, lower-middle median for even counts, and maximum risk.

Stable error codes: `ERR SYNTAX`, `ERR ARG`, `ERR DUPLICATE`, `ERR EXISTS`,
`ERR NOTFOUND`, `ERR TRANSITION`, `ERR EMPTY`.
