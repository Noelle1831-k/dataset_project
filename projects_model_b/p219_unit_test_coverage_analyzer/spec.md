# Unit Test Coverage Analyzer (Model B)

Integer-only stdin/stdout line protocol. Blank lines are ignored. Every failed
operation prints one `ERR <CODE>` line and keeps the process alive with exit 0.
EOF, `EXIT`, or `QUIT` ends the session with exit 0.

## Domain

A coverage unit has an identifier, a source path, total executable lines,
covered lines, and a minimum threshold in basis points (1 bps = 0.01%).
Coverage is always `floor(covered * 10000 / total)`. Status is:

- `PASS` when coverage >= threshold
- `WARN` when coverage >= threshold - 1000, but below threshold
- `GAP` otherwise

## Commands

```
REGISTER <id> <path> <total> <covered> <threshold_bps>
UPDATE <id> <total> <covered> [threshold_bps]
REMOVE <id>
INSPECT <id>
FILTER [min=<bps>] [max=<bps>] [status=PASS|WARN|GAP]
LEADERBOARD [k]
REPORT
ROLLBACK <steps>
EXIT
```

`REGISTER` emits `OK REGISTERED <id> <bps>`. `UPDATE` emits
`OK UPDATED <id> <bps>`. `REMOVE` emits `OK REMOVED <id>`.

`INSPECT` emits:

```
UNIT id=<id> path=<path> total=<n> covered=<n> bps=<n> threshold=<n> status=<s>
```

`FILTER` lists matching units by ascending id, one `UNIT ...` line each, or
`EMPTY`. `LEADERBOARD` defaults to 5 rows and emits `RANK <n> <id> <bps>` from
highest bps to lowest, breaking ties by ascending id; no units yields `EMPTY`.

`REPORT` emits aggregate lines:

```
REPORT count=<n> gaps=<n>
TOTAL lines=<n> covered=<n> bps=<n>
MEAN bps=<n> MEDIAN bps=<n> P90 bps=<n>
BEST id=<id> bps=<n>
WORST id=<id> bps=<n>
```

An empty registry emits `REPORT count=0 gaps=0` followed by `EMPTY`.

Each successful `REGISTER`, `UPDATE`, or `REMOVE` first records a complete
snapshot. `ROLLBACK <steps>` restores the state preceding the last `steps`
mutations and emits `OK ROLLBACK <steps> <remaining_snapshots>`.

## Errors

`ERR SYNTAX`, `ERR BAD_NUMBER`, `ERR RANGE`, `ERR BAD_ID`, `ERR BAD_STATUS`,
`ERR DUP_ID`, `ERR NOT_FOUND`, `ERR NO_HISTORY`, `ERR UNKNOWN_COMMAND`.
All errors are non-fatal and never produce a non-zero exit status.
