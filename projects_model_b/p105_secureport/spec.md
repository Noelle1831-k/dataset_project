# SecurePort Model-B CLI

Lines are whitespace-tokenized, case-insensitive for command names and enum tokens.
Records: `id port proto peer tier risk active`. Ports are 0..65535, protocols TCP/UDP,
tiers TRUSTED/GUEST/UNKNOWN, risk 0..1000. A record is blocked when risk >= 700.

- `REGISTER id port proto peer tier risk` creates a unique active record. Output `OK REGISTER id=<id>`.
- `UPDATE id field value` changes port, proto, peer, tier or risk. Output `OK UPDATE id=<id> <FIELD>=<value>`.
- `REMOVE id` marks an existing active record inactive. Output `OK REMOVE id=<id>`.
- `ROLLBACK [n]` restores the last n successful mutations (default 1). Output `OK ROLLBACK applied=<n>`.
- `FILTER field op value` uses PORT, PROTO, PEER, TIER, RISK, STATUS with =, >=, <=, > or <. It prints matching records sorted by id, then `FILTER count=<n>`.
- `LEADERBOARD [k]` ranks active records by risk descending, port ascending, id ascending, then `LEADERBOARD count=<n>`.
- `REPORT` prints active, blocked, integer mean, lower median, min, max and p90 risk, then exits only on EOF/EXIT/QUIT.

Blank input is ignored. Errors print one `ERR <CODE>` line and do not change state.
Codes: SYNTAX, BAD_ARG, DUPLICATE, NOT_FOUND, EMPTY, UNKNOWN_CMD.
