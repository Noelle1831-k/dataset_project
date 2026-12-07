# ThreatInspector Line Protocol

One command per input line. Blank lines are ignored. Tokens are whitespace-separated;
the first token is the command and each remaining token is exactly `key=value`.
All scores are integer basis points in `0..10000`. All output is deterministic.

## Commands

- `REGISTER id=<id> name=<name> kind=<FILE|APP|PROCESS> score=<0..10000> [verdict=<CLEAN|SUSPECT|MALWARE|RANSOMWARE>]`
  Adds a threat record. Verdict defaults to `CLEAN`.
- `UPDATE id=<id> [score=<0..10000>] [verdict=<...>]`
  Mutates one existing record; at least one mutable field is required.
- `REMOVE id=<id>` Deletes one existing record.
- `ROLLBACK [n=<1..100>]` Undoes the last `n` successful mutations (default `1`).
- `FILTER [kind=...] [verdict=...] [min=<score>] [max=<score>] [sort=score|id|name] [order=asc|desc] [limit=<1..100>]`
- `LEADERBOARD [k=<1..20>] [kind=...]` Highest scores first, id ascending on ties.
- `REPORT` Aggregate totals, integer statistics, verdict/kind counts, and alerts.
- `EXIT` / `QUIT` Stop successfully. EOF also stops successfully.

## Bands and Actions

Score bands: `LOW` 0-1999, `GUARDED` 2000-4999, `HIGH` 5000-7999, `CRITICAL` 8000-10000.
Actions: `CLEAN=ALLOW`, `SUSPECT=REVIEW`, `MALWARE=QUARANTINE`,
`RANSOMWARE=BLOCK`. A record is an alert when its verdict is MALWARE or
RANSOMWARE, or its score is at least 8000.

## Validation and Errors

Unknown commands emit `ERR UNKNOWN`. Bad token syntax, unknown keys, duplicate keys,
or malformed arguments emit `ERR SYNTAX`. Missing requirements emit `ERR ARGS`.
Domain errors use `ERR ID`, `ERR NAME`, `ERR KIND`, `ERR SCORE`, `ERR VERDICT`,
`ERR DUPLICATE`, `ERR NOT_FOUND`, `ERR RANGE`, or `ERR CAPACITY`.
Every error leaves state unchanged and the process still exits `0`.
