# Test Case Generator — Model B CLI Spec

Line protocol, stdin to stdout. Blank lines ignored; `EXIT`/`QUIT`/EOF stop with exit 0.
Every input line is `<COMMAND> [key=value ...]`; duplicate/unknown keys are `ERR SYNTAX`.

## Entities
A suite has `id` (`[A-Za-z0-9_-]{1,16}`), `kind` in unit|integration|edge|stress,
`cases` (1..100000), `coverage` (basis points 0..10000).

## Commands
- `DEFINE suite=<id> kind=<kind> cases=<n> coverage=<bp>` -- all fields required; duplicate id is `ERR ARG`.
- `UPDATE suite=<id> [cases=<n>] [coverage=<bp>]` -- at least one mutable field; missing id `ERR NOT_FOUND`.
- `REMOVE suite=<id>` -- missing id `ERR NOT_FOUND`.
- `ROLLBACK steps=<n>` -- undo up to n successful mutations (1..64); empty journal `ERR EMPTY`.
- `FILTER [kind=<kind>] [min_cov=<bp>] [max_cases=<n>] [order=<id|cases|coverage|cases_desc|coverage_desc>] [limit=<1..100>]` -- defaults order=id, limit=20.
- `RANK [metric=<coverage|cases|deficit>] [limit=<1..100>]` -- score: coverage=bp, cases=n, deficit=((10000-bp)*n)/1000 floor; defaults coverage,5.
- `REPORT` -- count/cases totals, integer mean, lower median, p90 (index `floor(9*(n-1)/10)` in ascending values), outliers outside mean +/- 1500; sorted FLAG lines.

Successful mutations push a pre-state snapshot (journal retains newest 64). ROLLBACK pops snapshots and restores them.
Tie-break for FILTER and RANK is suite id ascending. All arithmetic is non-negative integer arithmetic.
Invalid input prints one `ERR <CODE>` line and execution continues with exit code 0. Codes: SYNTAX, ARG, NOT_FOUND, EMPTY, UNKNOWN.
