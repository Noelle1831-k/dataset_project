# Data Trend Analyzer Plus -- Model B Spec

## Protocol
One command per line. Spaces separate `key=value` fields. Blank lines are ignored.
All successful lines begin with `OK` or a named result record. All failures are exactly
`ERR <CODE>` and the process continues. `EXIT`, `QUIT`, or EOF terminates with status 0.

## Commands
- `REGISTER id=<id> label=<label>` creates a series. IDs are unique and limited to 64 series.
- `INGEST id=<id> value=<int>` appends an observation (maximum 48 per series).
- `REVISE id=<id> point=<1-based> value=<int>` replaces an observation.
- `FILTER min=<int> max=<int> [sort=id|mean|latest|trend] [top=<1..64>]` includes non-empty
  series whose truncated mean is in the inclusive range. Rows sort ascending with ID as the
  final tie-breaker.
- `FORECAST id=<id> horizon=<1..12>` requires at least two points. Slope is the truncated
  average of consecutive deltas; predictions extend from the latest value.
- `ROLLBACK steps=<n>` reverses the last `n` mutations in LIFO order.

## Numeric rules
Observations are in `[-1000000, 1000000]`. Division truncates toward zero even for negative
totals, giving identical results in C, C++, JavaScript, and Python. Mean, median halves,
and trend slopes therefore use explicit sign-safe integer division.

## Error codes
`SYNTAX`, `ARG`, `CMD`, `BAD_ID`, `DUP_ID`, `LIMIT`, `NOT_FOUND`, `EMPTY`, `RANGE`.
No command may crash or change exit status on invalid input.
