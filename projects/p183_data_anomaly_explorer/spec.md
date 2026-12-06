# Data Anomaly Explorer (p183)

Headless stdin->stdout line protocol engine. All arithmetic is exact integer
arithmetic; no floating point is used anywhere. One command per line; blank
lines are ignored; `QUIT` or EOF terminates with exit code 0. Every failure is
reported as `ERR <CODE>` on stdout and never aborts the loop.

## Dataset

Each point has `id` (<=16 chars of `[A-Za-z0-9_-]`), `metric` (<=16 chars of
`[A-Za-z0-9_-]`), and an integer `value` in `[-1000000, 1000000]`. At most 256
points may exist at once. `*` as a metric selects every point.

## Commands

- `ADD <id> <metric> <value>` -> `OK ADDED <id>`
- `UPD <id> <value>` -> `OK UPDATED <id>`
- `DEL <id>` -> `OK DELETED <id>`
- `UNDO` -> `OK UNDONE <id>` (reverts the newest still-applied mutation)
- `RANGE <metric> <lo> <hi>` -> `LIST <n>` then `<n>` lines `ITEM <id> <value>`
  (inclusive bounds, sorted by value asc then id asc)
- `SCAN <metric> <bp> <k>` -> `ANOM <m>` then `min(m,k)` lines
  `ITEM <id> <value> <dev> <score>` where score is the deviation in basis
  points of the robust scale, ranked by score desc, dev desc, id asc
- `TOP <metric> <k>` -> `TOP <m>` then `min(m,k)` lines
  `RANK <r> <id> <value> <score>` ranked by score desc, dev desc, id asc
- `STATS <metric>` -> `STATS <n> <sum> <min> <max> <mean> <median> <mad> <span>`

## Robust anomaly model

`mean = trunc(sum / n)` (toward zero). `dev = |value - mean|`.
`mad = lower median of dev`. `scale = max(1, mad)`.
`score = trunc(dev * 10000 / scale)`. A point is anomalous when
`dev * 10000 >= bp * scale`, i.e. `score >= bp`. Empty metric yields all-zero
statistics.

## Error codes

`ERR CMD`, `ERR SYNTAX`, `ERR ARG`, `ERR ID`, `ERR DUP`, `ERR NOTFOUND`,
`ERR CAP`, `ERR UNDO`.
