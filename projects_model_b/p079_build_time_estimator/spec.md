# Build Time Estimator (Model-B)

## Purpose
Maintain build projects and estimate deterministic build minutes from modules,
lines of code, complexity points, and team size.

## Command protocol
Input is read from stdin, one command per line. Blank lines are ignored.
Commands are case-insensitive; identifiers and values are case-sensitive.
`EXIT` and `QUIT` terminate with exit status 0.

```
REGISTER <id> modules=<n> loc=<n> complexity=<n> team=<n>
UPDATE <id> <field>=<n> [<field>=<n> ...]
REMOVE <id>
ROLLBACK [steps]
FILTER [status=<FAST|NORMAL|SLOW>] [min_total=<n>] [max_total=<n>] [min_team=<n>] [max_team=<n>]
LEADERBOARD [k]
REPORT
EXIT
```

Identifiers match `[A-Za-z][A-Za-z0-9_-]{0,31}`. Fields are `modules`,
`loc`, `complexity`, and `team`; bounds are `modules 1..100000`,
`loc 0..10000000`, `complexity 1..1000`, `team 1..100000`.

## Estimation (exact non-negative integer arithmetic)
```
compile = ceil(loc * complexity / 1000)
link = modules * 3
coordination = ceil(modules * 8 / team)
total = 5 + compile + link + coordination
```
Status is `FAST` for total <= 60, `NORMAL` for total <= 180, otherwise
`SLOW`.

## State and history
Every successful REGISTER, UPDATE, or REMOVE records a full pre-operation
snapshot. `ROLLBACK n` (default 1) restores the snapshot from n mutations ago
and discards those n journal entries. A successful UPDATE with unchanged values
still counts as a mutation.

## Outputs
```
OK REGISTER id=<id> total=<n> status=<STATUS>
OK UPDATE id=<id> total=<n> status=<STATUS>
OK REMOVE id=<id> count=<n>
OK ROLLBACK reverted=<n> count=<n>
OK FILTER count=<n>
ITEM id=<id> total=<n> status=<STATUS>
OK LEADERBOARD count=<n>
RANK <rank> id=<id> total=<n>
OK REPORT count=<n> total=<n> mean=<n> median=<n> p90=<n> slow=<n>
```
FILTER results are ordered by identifier ascending. LEADERBOARD is ordered by
total descending, then identifier ascending. REPORT mean uses floor division;
median is the lower median; p90 is the nearest-rank 90th percentile; slow counts
projects with status SLOW. Empty FILTER and LEADERBOARD print only the OK line.

## Errors
Errors print exactly `ERR <CODE>` and never change state:
`BAD_SYNTAX`, `UNKNOWN_CMD`, `INVALID_ID`, `BAD_FIELD`, `DUP_FIELD`,
`MISSING_FIELD`, `BAD_VALUE`, `EXISTS`, `NOT_FOUND`, `BAD_ARG`,
`NO_HISTORY`, `UNDERFLOW`, `FULL`.
