# Data Frequency Analyzer

Line protocol engine over stdin/stdout. Blank lines are ignored. `QUIT` or `EOF` ends the
session with exit code 0. Every malformed request prints one `ERR <CODE>` line and keeps the
session alive.

## Commands

- `NEW <name> <cap>` creates a dataset with capacity 1..5000. Names match
  `[A-Za-z][A-Za-z0-9_]{0,23}`. Duplicate names are rejected.
- `ADD <name> <value>` appends one observation (value in -1000000..1000000).
- `DEL <name> <value>` removes the first occurrence of the value.
- `SET <name> <index> <value>` replaces the 0-based occurrence at index.
- `FREQ <name>` or `FREQ <name> <lo> <hi>` prints a histogram over an inclusive range,
  sorted by value ascending. Header: `FREQ <name> <distinct> <matched>` then `v <x> c <n>`.
- `TOP <name> <k>` ranks values by count descending, then value ascending. Header:
  `TOP <name> <returned>` then `r <rank> v <x> c <n>`.
- `STATS <name>` prints one aggregate line with integer count/sum/min/max, fixed two-decimal
  mean and median, and deterministic mode (highest count, smallest value on ties):
  `STATS <name> n=<n> distinct=<d> min=<a> max=<b> sum=<s> mean=<m> median=<md> mode=<x> mode_count=<c>`.
- `UNDO [k]` reverts up to `k` (default 1) recorded transitions in LIFO order; it fails
  atomically when fewer actions exist. Output: `OK UNDO <applied> <remaining>`.

## Errors

`ERR CMD`, `ERR SYNTAX`, `ERR ARG`, `ERR RANGE`, `ERR NOENT`, `ERR EXISTS`, `ERR LIMIT`,
`ERR CAP`, `ERR NOVAL`, `ERR IDX`, `ERR EMPTY`, `ERR UNDO`.

## Arithmetic

All values are integers. Sums, means and medians are computed exactly and rendered using
integer cents only (floor of the magnitude, sign restored), never floating-point rounding.
