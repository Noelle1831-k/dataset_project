# Profiler Assistant (Model-B)

A deterministic stdin/stdout profiler-session registry. Blank lines are ignored.
Every malformed request replies `ERR <CODE>` and leaves the process running.
`EXIT` or `QUIT` terminates with code 0; EOF also terminates with code 0.

## Record
A profile has `id` (1..16 ASCII alphanumerics, `_` or `-`), plus integer
metrics `cpu` (0..1000000), `mem` (0..1000000), `io` (0..1000000) and
`calls` (1..100000). `total = cpu + mem + io`; `hotspot = 4*cpu + 2*mem + io + 3*calls`.

## Commands
- `REGISTER id=<id> cpu=<n> mem=<n> io=<n> calls=<n>`
  Insert a unique record. Reply `OK REGISTER id=<id>`.
- `UPDATE id=<id> field=<cpu|mem|io|calls> value=<n>`
  Replace one metric. Reply `OK UPDATE id=<id> <field>=<value>`; emit
  `ALERT id=<id> hotspot=<n>` when hotspot reaches 500000.
- `REMOVE id=<id>`
  Remove and journal the record. Reply `OK REMOVE id=<id>`.
- `ROLLBACK [steps=<n>]`
  Undo the latest n mutations (default 1, range 1..1000).
  Reply `OK ROLLBACK undone=<n> remaining=<n>`.
- `FILTER field=<field> min=<n> max=<n> [sort=<id|field>] [top=<n>]`
  Inclusive range scan. Header `OK FILTER count=<matched> shown=<shown>`.
  Rows are `ROW id=<id> cpu=<n> mem=<n> io=<n> calls=<n>`.
- `LEADERBOARD metric=<cpu|mem|io|calls|total> top=<n>`
  Descending score, ascending id tie-break.
  Header `OK LEADERBOARD count=<all> shown=<shown>` then
  `RANK <1-based> id=<id> score=<n>`.
- `REPORT [id=<id>]`
  Aggregate: `OK REPORT count=<n>` plus `SUMMARY ...` with means, medians,
  p90 values, and CPU IQR outliers. Single record: `OK REPORT id=<id>`,
  `PROFILE ...`, `POSITION id=<id> rank=<n> of=<n>` by hotspot.

## Error codes
`SYNTAX` malformed tokens/arity/duplicates, `ARG` bad type/name, `RANGE`
numeric bounds, `UNKNOWN` command, `DUPLICATE` id, `NOT_FOUND` id.
All arithmetic is non-negative integer arithmetic; means round half up,
even medians floor the sum of the middle pair, and percentiles use nearest rank.
