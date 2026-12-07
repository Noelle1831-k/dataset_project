# Office Document Generator — Model-B CLI contract

Line protocol on stdin/stdout. Every line is either a bare command or
`COMMAND key=value key=value ...`. Blank lines are ignored. `EXIT`, `QUIT`
and EOF terminate with status 0. Every operational error prints a single
`ERR <CODE>` line and keeps the process alive (exit code 0).

## Document model

| field  | range / values |
|--------|----------------|
| id     | 1..24 chars `[A-Za-z0-9_]` |
| kind   | `LETTER`, `MEMO`, `REPORT`, `SLIDES` |
| style  | `BASIC`, `PRO`, `POLISHED` |
| words  | 0..100000 |
| tables | 0..1000 |
| images | 0..1000 |

`score = words*3 + tables*150 + images*120 + style_bonus`
with `BASIC=0`, `PRO=250`, `POLISHED=500`. A document whose score is at
least 2000 triggers the deterministic alert tag `ALERT high_complexity`.

## Commands

- `CREATE id=<id> kind=<K> style=<S> words=<n> tables=<n> images=<n>`
  Registers a document. Duplicate id -> `ERR EXISTS`. Success:
  `OK created id=<id> score=<n>` plus `ALERT high_complexity` when triggered.
- `UPDATE id=<id> field=<words|tables|images|style> value=<v>`
  Replaces one field after validation. Missing id -> `ERR NOT_FOUND`.
  Success: `OK updated id=<id> <field>=<v> score=<n>` (+ alert line).
- `REMOVE id=<id>` — deletes the document; success `OK removed id=<id>`.
- `ROLLBACK steps=<n>` — restores up to `n` prior snapshots (1..100).
  No history -> `ERR EMPTY`. Success `OK rollback applied=<n> version=<v>`.
- `FILTER [kind=<K>] [style=<S>] [minwords=<n>]` — documents matching every
  supplied predicate, sorted by id ascending. Output starts with
  `OK filter count=<n>` followed by `DOC id=... score=...` lines.
- `RANK [k=<n>]` — top `k` documents (default 5, 1..100) ordered by score
  descending then id ascending: `RANK <pos> id=<id> score=<n>` lines then
  `OK rank count=<n>`.
- `REPORT` — empty or populated aggregates:
  `OK report count=<n>` and
  `STAT total_words=<n> mean_words=<n> median_words=<n> p90_words=<n> outliers=<n> total_score=<n> mean_score=<n>`.
- `INSPECT id=<id>` — detail line with all fields and audit versions.
- `EXIT` / `QUIT` — stop.

All arithmetic is integer-only: mean is floor division, median of an even
count is the floor of the two middle values, p90 is nearest-rank
`ceil(0.9*n)` and an outlier is a word count strictly greater than twice
the floor mean.
