# Code Complexity Analyzer CLI

Input is a whitespace-separated line protocol. Blank lines are ignored and commands are case-sensitive.
Each argument has the form `key=value`; every response is one or more stdout lines. EOF or `EXIT` exits 0.

Commands:
- `REGISTER id=<name> cyclomatic=<1..1000> nesting=<0..50> duplication=<0..10000> loc=<1..100000>`
- `UPDATE id=<name> [cyclomatic=..] [nesting=..] [duplication=..] [loc=..]` (at least one metric)
- `REMOVE id=<name>`
- `ROLLBACK [steps=<1..100>]` (default 1, cannot exceed journal depth)
- `INSPECT id=<name>`
- `LEADERBOARD [top=<1..100>] [risk=LOW|MEDIUM|HIGH|CRITICAL] [min=<score>] [max=<score>]`
- `REPORT` (no arguments)

Score is `120*cyclomatic + 90*nesting + duplication/25 + loc/10` using non-negative integer floor division.
Risk levels: `CRITICAL` at score >= 4000, `HIGH` at >= 2500, `MEDIUM` at >= 1200, otherwise `LOW`.
Suggestions, in fixed order: `REDUCE_BRANCHING` when cyclomatic >= 15, `FLATTEN_NESTING` when nesting >= 5,
`EXTRACT_DUPLICATE` when duplication >= 2000, `SPLIT_FUNCTION` when loc >= 200; otherwise `NONE`.

Outputs:
`OK REGISTER id=<id> score=<n> risk=<risk>`
`OK UPDATE id=<id> score=<n> risk=<risk> revisions=<n>`
`OK REMOVE id=<id>`
`OK ROLLBACK steps=<n> applied=<n>`
`OK INSPECT id=<id> score=<n> risk=<risk> cyclomatic=<n> nesting=<n> duplication=<n> loc=<n> revisions=<n> suggestions=<a|b>`
`OK RANK rank=<n> id=<id> score=<n> risk=<risk>` for each selected record
`OK REPORT count=<n> mean=<n> median=<n> p90=<n> min=<n> max=<n> low=<n> medium=<n> high=<n> critical=<n>`

`LEADERBOARD` sorts by score descending then id ascending. Filters use inclusive `min`/`max`.
Failures are `ERR SYNTAX`, `ERR ARG`, `ERR RANGE`, `ERR UNKNOWN`, `ERR DUPLICATE`,
`ERR NOT_FOUND`, or `ERR EMPTY`, always followed by exit code 0 for the process.
