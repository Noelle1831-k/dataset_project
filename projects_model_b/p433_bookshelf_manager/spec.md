# Bookshelf Manager Protocol

A line-oriented stdin/stdout engine for managing a personal book collection.
Blank lines are ignored. `EXIT` and `QUIT` stop with status 0. Unknown or malformed
commands print one `ERR <CODE>` line and processing continues.

## Grammar

Tokens are whitespace separated `key=value` fields. Values contain no whitespace.
`id`, `shelf`, and `note` are ASCII tokens (`[A-Za-z0-9._-]`); `title` and `author`
are ASCII word tokens of at most 40 characters. Integers are signed decimal and
are bounds-checked before use.

- `REGISTER id=<id> title=<t> author=<a> year=<1000..2100> shelf=<s> rating=<0..5> [note=<n>]`
- `UPDATE id=<id> [rating=<0..5>] [shelf=<s>] [note=<n>]` (at least one field)
- `REMOVE id=<id>`
- `FILTER [shelf=<s>] [rating_min=<0..5>] [year_min=<int>] [year_max=<int>] [sort=rating|year|title|id] [order=asc|desc] [limit=<1..100>]`
- `LEADERBOARD [k=<1..50>] [shelf=<s>]`
- `REPORT`
- `ROLLBACK steps=<1..100>`

## Output

- `OK REGISTERED <id>` / `OK UPDATED <id>` / `OK REMOVED <id>`
- `OK ROLLBACK <applied-steps>`
- `FILTER <matches>` followed by canonical `BOOK ...` rows
- `LEADERBOARD <rows>` followed by `RANK ...` rows
- `REPORT` emits fixed aggregate lines, including integer-scaled averages and medians
  (`avg_rating_x100`, `median_rating_x100`, `p90_rating_x100`) and a sorted shelf table.
- Canonical book row: `BOOK id=.. title=.. author=.. year=.. shelf=.. rating=.. note=..`

## Determinism and errors

Sorting is stable: primary key ascending or descending, then `id` ascending.
Empty collections are valid and report zero values. Book IDs are unique. All error
paths print `ERR SYNTAX`, `ERR ARG`, `ERR RANGE`, `ERR DUP_ID`, `ERR NOT_FOUND`,
`ERR EMPTY`, or `ERR NO_HISTORY`, retain prior state, and exit 0.
`ROLLBACK` replays the last N mutations, restoring pre-mutation snapshots; if the
history is shorter, the available entries are applied.
