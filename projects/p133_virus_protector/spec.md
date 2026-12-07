# Virus Protector CLI

Stateful threat registry. Reads one command per line from stdin; blank lines are ignored. `QUIT` or EOF exits successfully. Invalid commands print one `ERR <CODE>` line and execution continues.

## Commands

- `SCAN <id> <name> <severity> <size>` creates a DETECTED threat. Severity is 1..5; size is 0..1000000000. IDs are unique.
- `UPDATE <id> <severity> <size>` updates numeric metadata of a non-REMOVED threat.
- `ISOLATE <id>` moves a DETECTED threat to QUARANTINED.
- `PURGE <id>` moves a DETECTED or QUARANTINED threat to REMOVED.
- `UNDO [count]` rolls back the last count mutations (default 1); no partial rollback is performed.
- `AUDIT <status> [limit]` lists matching threats sorted by severity descending, size descending, then id ascending. Status is `ALL`, `DETECTED`, `QUARANTINED`, or `REMOVED`; limit is 0..100 and defaults to 20.
- `STATS` prints exact integer aggregates over non-removed threats.

## Outputs

Successful mutations print `OK ...`; audit prints `AUDIT <matching-count>` followed by `THREAT <rank> <id> <name> <severity> <size> <status>` rows. Stats prints one space-separated `STATS key=value` line.

## Error codes

`ERR SYNTAX`, `ERR ID`, `ERR NAME`, `ERR SEVERITY`, `ERR SIZE`, `ERR EXISTS`, `ERR NOT_FOUND`, `ERR STATUS`, `ERR TRANSITION`, `ERR LIMIT`, `ERR UNDO_RANGE`.
