# Data Explorer (Model-B)

A deterministic `stdin` -> `stdout` line-protocol explorer for indexed integer
observations. Blank lines are ignored. `EXIT` and `QUIT` stop with exit code 0;
all errors print one `ERR` line and processing continues.

## Commands

- `REGISTER <dataset_id> <name>` creates an empty dataset. Identifier rules:
  1..16 chars from `A-Z a-z 0-9 _ -`; names use the same set up to 32 chars.
- `APPEND <dataset_id> <key> <value> <tag>` inserts a unique observation.
- `UPDATE <dataset_id> <key> <value> <tag>` changes a stored observation.
- `REMOVE <dataset_id> <key>` deletes an observation.
- `FILTER <dataset_id> <LT|LE|EQ|NE|GE|GT> <threshold> [tag]` reports matches.
- `REPORT <dataset_id>` reports exact integer statistics.
- `ROLLBACK <steps>` reverses the most recent state-changing operations globally.

Values are signed integers in `[-1000000000, 1000000000]`; `steps` is in
`[1,10000]`. A successful append/update with `abs(value) >= 500000000` also
emits `ALERT MAGNITUDE <dataset_id> <key>`.

## Output Shapes

```text
OK REGISTER <id> <dataset_count>
OK APPEND <id> <key> <row_count>
ALERT MAGNITUDE <id> <key>
OK UPDATE <id> <key> <row_count>
OK REMOVE <id> <key> <row_count>
FILTER <match_count> <sum>
<key> <value> <tag>              # sorted by (value, key), zero or more lines
REPORT <id> rows=<n> sum=<s> mean=<m> median=<md> p25=<q1> p75=<q3> min=<lo> max=<hi> outliers=<k>
OK ROLLBACK <applied_steps>
```

`mean` truncates toward zero. `median` is the middle element, or the
trunc-toward-zero average of the two middle elements. `p25`/`p75` use a
nearest-rank index of `(p*(n-1))//100`. `outliers` counts values farther than
twice the median absolute deviation from the median.

## Error Codes

`ERR CMD`, `ERR ARGS`, `ERR ID`, `ERR NAME`, `ERR KEY`, `ERR TAG`, `ERR NUMBER`,
`ERR OP`, `ERR NO_DATASET`, `ERR DUP_ID`, `ERR DUP_KEY`, `ERR NO_KEY`,
`ERR LIMIT`, `ERR RANGE`, and `ERR INTERNAL` (defensive only).
