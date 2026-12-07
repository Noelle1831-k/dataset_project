# QuickLearn line protocol

QuickLearn is a headless catalogue of concise educational summaries. The engine
reads one command per line from standard input, writes one or more result lines,
and exits with status 0 at EOF, `EXIT`, or `QUIT`. Blank lines are ignored.

## Commands

- `REGISTER id=... title=... category=... level=N minutes=N rating=N format=F`
  Adds a summary. Required fields are shown. `rating` is an integer in basis
  points (`0..10000`). `format` is `summary`, `guide`, or `flashcards`.
- `UPDATE id=... [title=...] [category=...] [level=...] [minutes=...] [rating=...] [format=...]`
  Changes one or more mutable fields and journals the previous snapshot.
- `REMOVE id=...` Deletes an entry and journals its snapshot.
- `ROLLBACK [steps=N]` Reverts the latest `N` mutations (default 1, range 1..100).
- `FILTER [id=...] [category=...] [level=...] [max_minutes=N] [min_rating=N] [format=F]`
  Returns matching entries in ranked order. Bounds are inclusive.
- `LEADERBOARD [top=N] [category=...]` Returns up to `top` ranked entries
  (default 5, range 1..50).
- `REPORT` Prints aggregate statistics for the current catalogue.

`id` is 1..24 characters from `[A-Za-z0-9_-]`; `title` is 1..40 and `category`
is 1..20 characters from the same alphabet. Integer fields are unsigned decimal.
Fields may appear in any order, but a duplicate or unknown field is rejected.

## Ranking

Let `bonus(summary)=250`, `bonus(guide)=100`, `bonus(flashcards)=150`.

```
score = (rating * 3 + level * 1000 + (600 - minutes) * 10 + bonus(format)) // 2
```

Entries rank by `score` descending, `rating` descending, `minutes` ascending,
`level` descending, then `id` ascending. Sorting is deterministic.

## Output

Success lines start with `OK`. An entity line is:
`ITEM id=... score=... title=... category=... level=... minutes=... rating=... format=...`.
Leaderboard rows are `RANK rank=N id=... score=...`.
Failures are one of `ERR SYNTAX`, `ERR ARG`, `ERR CONFLICT`, `ERR NOT_FOUND`,
or `ERR EMPTY`; they never terminate the process.

`REPORT` prints `total`, distinct `categories`, floor mean rating, integer
median rating, nearest-rank 90th percentile rating, and floor mean score.
For an empty catalogue all numeric statistics are zero.
