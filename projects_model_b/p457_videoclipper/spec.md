# VideoClipper Model-B CLI contract

The engine is a line-oriented stdin/stdout program. Blank lines are ignored.
`EOF`, `EXIT`, and `QUIT` terminate with status 0. Every invalid request prints
one `ERR <CODE>` line and keeps the process alive.

## Commands

- `REGISTER id source start_ms end_ms priority score`
- `UPDATE id start_ms end_ms priority score`
- `REMOVE id`
- `ROLLBACK revision`
- `FILTER source min_len max_len sort order limit`
- `REPORT`
- `INSPECT id`
- `EXIT` / `QUIT`

Identifiers and sources use 1..16 ASCII letters, digits, `_`, `.`, or `-`.
Integers use signed decimal notation without a leading plus. Start is at least
zero, end is greater than start, neither exceeds 86400000, and duration is at
most 3600000. Priority is 0..9 and score is a basis-point value in 0..10000.

The registry starts at revision 0. Each successful REGISTER, UPDATE, or REMOVE
creates the next revision. ROLLBACK restores an exact snapshot from 0..current,
discards later history, and makes the selected revision current.

## Canonical output

`OK REGISTER id=<id> rev=<rev> len=<len>` plus, when len > 300000,
`ALERT LONG_CLIP id=<id> len=<len>`.
`OK UPDATE id=<id> rev=<rev> len=<len>` with the same optional alert.
`OK REMOVE id=<id> rev=<rev>`.
`OK ROLLBACK rev=<rev> count=<n>`.
`OK FILTER total=<matches> shown=<shown>` followed by ordered `CLIP ...` rows.
`OK REPORT count=<n> total_len=<n> mean_len=<n> median_len=<n> p90_len=<n> min_len=<n> max_len=<n> avg_score=<n> long_clips=<n>`.
`OK INSPECT id=<id> source=<s> start=<n> end=<n> len=<n> priority=<n> score=<n> rev=<n>`.

FILTER source `*` means any source. Length bounds are inclusive. Sort keys are
`len`, `start`, `end`, `priority`, `score`, or `id`; order is `asc` or `desc`;
equal keys always break by id ascending. Limit is 1..100.

All report arithmetic is non-negative integer floor arithmetic. Median of an
even list is the floor of the two middle values' sum divided by two. P90 is the
zero-based element at `floor(9*(n-1)/10)`. A long clip has duration > 300000.

## Error codes

`SYNTAX` wrong token count; `ARG` bad word/integer/option; `RANGE` impossible
range or revision; `EXISTS` duplicate id; `NOT_FOUND` absent id; `UNKNOWN`
unsupported verb. The first token alone selects the verb.
