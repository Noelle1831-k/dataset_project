# Profit Margin Analyzer (Model B)

Integer-first stdin/stdout engine for product-level revenue, cost, and margin analysis.
All money values are integer cents. Margins are basis points (1% = 100 bps), truncated
toward zero. Blank lines are ignored; EOF, `EXIT`, or `QUIT` ends with status 0.

## Commands

- `REGISTER id=<id> revenue=<cents> cost=<cents>` creates an entity; duplicate ids fail.
- `UPDATE id=<id> [revenue=<cents>] [cost=<cents>]` changes one or both amounts.
- `REMOVE id=<id>` deletes an entity.
- `ROLLBACK [steps=<n>]` undoes the last n mutations (default 1).
- `FILTER [min_bps=<n>] [max_bps=<n>] [sort=<margin|revenue|profit|id>] [order=<asc|desc>] [limit=<n>]`
- `LEADERBOARD [top=<n>] [metric=<margin|profit|revenue>] [order=<asc|desc>]`
- `REPORT [id=<id>]` reports one entity or an aggregate rollup.
- ids: 1..32 characters from `A-Z a-z 0-9 _ -`; amounts: 0..100000000 cents.

## Determinism and errors

Metric ties break by id ascending, including descending metric order. Invalid syntax,
arguments, types, bounds, duplicate/unknown ids, empty data, and impossible rollbacks
emit exactly one `ERR <CODE>` line and exit code 0. Successful mutations are journaled.
