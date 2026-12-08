# Data Predictor (Model B) — line protocol

Pure stdin -> stdout engine. One command per line, tokens separated by whitespace,
arguments are `key=value` pairs (order-insensitive). Blank lines ignored.
`EOF`, `EXIT` and `QUIT` terminate with exit code 0. Every malformed or rejected
request prints exactly one `ERR <CODE>` line and the engine keeps running.

## Domain

A dataset holds labelled rows (`label` plus 1..8 integer features, each in
[-1000,1000]; label in [-1000,1000]). Training freezes nothing but marks the
dataset ready; `PREDICT` uses an integer k-nearest-neighbour regressor where
distance is the Manhattan distance over all features. Neighbours are ordered by
`(distance, label, insertion_index)`. The prediction is the mean of the `k`
nearest labels rounded half away from zero, using pure integer arithmetic.
`EVAL` performs leave-one-out prediction for every row and reports the mean
absolute error in basis points (`mae_bp`) plus the count of exact hits.
`UNDO` pops the newest snapshot for the dataset (snapshots are taken by `ADD`
and `TRAIN`).

## Codes

`ERR SYNTAX` — broken token / unknown command / wrong key set.
`ERR BAD_ARG` — value outside allowed range or inconsistent feature width.
`ERR NOT_FOUND` — unknown dataset id.
`ERR EXISTS` — dataset id already registered.
`ERR EMPTY` — no rows, too few rows to train, or no undo snapshot.
`ERR LIMIT` — dataset or row capacity exceeded.
`ERR STATE` — model not trained or feature width mismatch at predict time.

## Grammar & outputs

| command | arguments | success output |
|---|---|---|
| `DATASET` | `id=<id> target=<name> k=<1..15>` | `OK DATASET id=<id> rows=0 k=<k> target=<name>` |
| `ADD` | `id=<id> row=<x,x,...> label=<n>` | `OK ADD id=<id> rows=<n> nf=<nf>` |
| `TRAIN` | `id=<id>` | `OK TRAIN id=<id> rows=<n> k=<k> target=<t>` |
| `PREDICT` | `id=<id> row=<x,...>` | `OK PREDICT id=<id> value=<v> used=<u> dist=<d>` |
| `EVAL` | `id=<id>` | `OK EVAL id=<id> mae_bp=<m> exact=<e> samples=<n>` |
| `UNDO` | `id=<id>` | `OK UNDO id=<id> action=<ADD|TRAIN> rows=<n>` |
| `REPORT` | — | `RANK <p> id=<id> mae_bp=<m> exact=<e> samples=<n>` per evaluated dataset sorted by `(mae_bp, id)`, then `REPORT datasets=<n> evaluated=<n>` |
| `EXIT` / `QUIT` | — | (none, exit 0) |

Limits: id is 1..16 chars (`[A-Za-z0-9_-]`, first char alphanumeric), target is
1..12 chars of the same alphabet, at most 32 datasets, 300 rows per dataset,
k in 1..15. `ADD`/`TRAIN` invalidate the previous evaluation.
