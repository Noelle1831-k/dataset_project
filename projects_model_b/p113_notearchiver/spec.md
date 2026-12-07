# NoteArchiver — line protocol specification

Deterministic `stdin -> stdout` engine. One command per line, tokens are
`key=value`, blank lines are ignored, `EXIT`/`QUIT`/EOF terminate with code 0.
Every failure prints exactly one `ERR <CODE>` line and keeps exit code 0.

## Domain

A **note** belongs to one notebook (`book`), carries a short `title`, a
non-negative integer `words` count (`0..1000000`), up to 8 unique `tags`
(each `<= 16` chars, `[a-z0-9_-]`), a `status` of `ACTIVE` or `ARCHIVED`, and
a revision counter starting at `1` that increments on every successful mutation.

## Commands

| command | keys | behaviour |
|---|---|---|
| `REGISTER` | `id book title words [tags]` | create an `ACTIVE` note at `rev=1`; duplicate id -> `ERR DUP` |
| `UPDATE` | `id` + at least one of `book title words tags tag` | `tags=` replaces the tag set, `tag=` appends one tag; bumps `rev` |
| `ARCHIVE` | `id` | `ACTIVE -> ARCHIVED`, `ERR STATE` when already archived |
| `RESTORE` | `id` | `ARCHIVED -> ACTIVE`, `ERR STATE` when already active |
| `ROLLBACK` | `n` | undo the last `n` mutations via snapshot replay (clamped to history) |
| `FILTER` | `[book] [status] [tag] [min] [max] [sort] [order] [limit]` | predicate scan + deterministic multi-key sort |
| `LEADERBOARD` | `k [book] [status]` | top-`k` by `words` descending, ties by id ascending |

`FILTER` accepts `tag=a,b` meaning **all** listed tags must be present. `sort`
is one of `id words title rev`, `order` is `asc` or `desc`; the secondary sort
key is always `id` ascending. `limit` defaults to 50, `min`/`max` bound
`words` inclusively.

## Exact integer metrics

For a matched set of size `n`: `mean = sum(words) // n`,
`median = middle` for odd `n` and `(a[n/2-1] + a[n/2]) // 2` for even `n`,
and `p90 = sorted[(n-1) * 90 // 100]`. All divisions are floor divisions over
non-negative values, identical in all four languages. Empty sets report zeros.

## Output shapes

```
OK REGISTER id=n1 rev=1
OK UPDATE id=n1 rev=2
OK ARCHIVE id=n1 status=ARCHIVED rev=3
OK RESTORE id=n1 status=ACTIVE rev=4
OK ROLLBACK undone=1 restored=n1
FILTER count=2 shown=2 mean=250 median=200 p90=460
NOTE id=n1 book=work title=plan words=120 status=ARCHIVED tags=alpha,beta rev=3
LEADERBOARD count=2 scanned=4 mean=200 median=180 p90=400
RANK 1 id=n2 words=480 tags=alpha
```

Error codes: `ERR CMD`, `ERR ARG`, `ERR KEY`, `ERR DUP`, `ERR NOT_FOUND`,
`ERR STATE`, `ERR EMPTY`, `ERR RANGE`.
