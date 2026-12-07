# Science Analyzer — Model B contract

The program reads one command per stdin line and writes canonical lines to stdout.
Blank lines are ignored. `EOF`, `EXIT`, or `QUIT` terminates with status 0. All
invalid input produces an `ERR <CODE>` line and processing continues.

## Samples
A sample has a unique token `id` (1..32 chars: letters, digits, `_`, `-`), a
`group` (1..24 of the same characters), an integer `value` in [-1000000, 1000000]
and an integer `weight` in [1, 100] (default 1). Its deterministic score is
`value * weight` in signed 64-bit arithmetic.

## Commands
- `REGISTER id=<id> group=<g> value=<n> [weight=<w>]`
  -> `OK REGISTERED id=<id> score=<score>`
- `UPDATE id=<id> [value=<n>] [weight=<w>]` (at least one mutable field)
  -> `OK UPDATED id=<id> value=<v> weight=<w> score=<score>`
- `REMOVE id=<id>` -> `OK REMOVED id=<id>`
- `ROLLBACK n=<positive>` undo the last n successful mutations
  -> `OK ROLLBACK undone=<n> count=<registry-size>`
- `FILTER [group=<g>] [min=<n>] [max=<n>] [order=<value_asc|value_desc|score_asc|score_desc|id_asc>] [limit=<0..1000>]`
  inclusive range, default order `id_asc`, default limit 1000
  -> `OK FILTER count=<k>` followed by `ROW id=... group=... value=... weight=... score=...`
- `REPORT [group=<g>]` -> one `OK REPORT` line with count, sum, min, max, mean,
  median, p25, p75, iqr and outlier count. Percentile index is
  `((n - 1) * p) // 100`. Mean truncates toward zero. Outliers use the strict
  1.5*IQR fences with exact cross-multiplication.
- `LEADERBOARD top=<1..1000> [group=<g>] [metric=<score|value|weight>]`
  -> `OK LEADERBOARD count=<k>` followed by `RANK pos=<i> id=<id> score=<score>`
  sorted descending by the metric, then ascending id.

## Errors
`ERR SYNTAX` for malformed lines/tokens, `ERR ARG` for bad fields/ranges,
`ERR DUPLICATE` for repeated ids, `ERR NOT_FOUND` for missing ids,
`ERR EMPTY` for empty selections/history, `ERR ROLLBACK` when n exceeds history.
REPORT/LEADERBOARD on an empty selection return `ERR EMPTY`. Successful
commands always exit 0; no wall-clock, randomness, or external storage is used.
