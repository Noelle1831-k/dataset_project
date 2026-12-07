# Data Anomaly Explorer (Model B)

Deterministic stdin-to-stdout explorer for non-negative integer metric series.
Every score is an integer in basis points (0..10000). No floating point is used.

## Commands

- `REGISTER id=<id> name=<word> values=<v1,v2,...> [sensitivity=1..100]`
  Creates a series. Default sensitivity is 50. A series holds 1..32 values in
  0..1000000. Duplicate ids are rejected.
- `UPDATE id=<id> add=<value>` Appends one value to an existing series (max 32).
- `REMOVE id=<id>` Deletes a series.
- `ROLLBACK steps=<n>` Reverses the last n successful mutations (atomic).
- `FILTER min_score=<0..10000> [max_score=<0..10000>] [limit=1..64]`
  Lists series whose maximum anomaly score is in the inclusive range; ordered by
  score descending, then id ascending.
- `RANK [k=1..64] [by=max|rate|anomalies]` Top-K ranking by a chosen aggregate.
- `REPORT id=<id>` Emits mean, median, MAD, thresholds, anomaly count, rate and
  per-point anomaly flags.
- `EXIT`/`QUIT` or EOF ends the process with status 0.

## Anomaly rule

Median and MAD are integer medians. For point `v`, `dev = abs(v - median)` and
`score = min(10000, dev * 10000 // (mad + 1))`. The anomaly threshold is
`10000 // sensitivity`. A point is anomalous when `score >= threshold`.

Anomaly rate is `anomalies * 10000 // n` (floor). All output is canonical text.
Errors are one line beginning with `ERR` and never change state or exit status.
